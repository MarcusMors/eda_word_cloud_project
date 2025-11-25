import json
import os
import re
import string
import struct
import sys
from collections import Counter
from pathlib import Path

import nltk
from interface import run_interface
from nltk.corpus import stopwords
from nltk.stem import PorterStemmer
from nltk.tokenize import word_tokenize

# Download required NLTK data
nltk.download('punkt')
nltk.download('stopwords')
nltk.download('punkt_tab')
string_counter = Counter()

# ── GLOBAL VARIABLE ───────────────────────────────────────────────────────
DATA_DIR = "data/eda"  # Change this to your actual directory path
LAST_FILE_INDEX = 0  # Change this to your actual directory path
CUT_FILE = "data/cut.txt"
FD4_LOG_FILE = "fd4.log"  # Log file path

if os.path.exists(CUT_FILE):
    with open(CUT_FILE, "r", encoding="utf-8") as f:
        lehn_cut_words = {line.strip().lower() for line in f if line.strip()}
else:
    lehn_cut_words = set()
# ─────────────────────────────────────────────────────────────────────────

class DualPipeLogger:
    """
    A helper class to write to both a file descriptor (Pipe) and a Log file simultaneously.
    """
    def __init__(self, fd, log_path):
        # Open the pipe (fd) in text mode, line buffered
        self.pipe = os.fdopen(fd, "w") 
        # Open the log file in write mode
        self.log = open(log_path, "w", encoding="utf-8")
    
    def write(self, message):
        # 1. Write to the C++ Pipe
        self.pipe.write(message)
        self.pipe.flush() # Vital for pipes to prevent deadlock
        
        # 2. Write to the Log file
        self.log.write(message)
        self.log.flush()  # Vital to see logs in real-time
        
    def flush(self):
        self.pipe.flush()
        self.log.flush()

def has_repeated_characters(token, min_length=2):
    if len(token) < min_length:
        return False
  
    # Regex: ^(.)\1+$ means: start of string, capture one character, then that same character repeated 1+ times
    return re.match(r'^(.)\1+$', token) is not None

def filter_tokens(tokens_lower,stop_words=set(stopwords.words('english'))):
    filtered_tokens = []
    unwanted_patterns = {
        # Single characters and digits
        *set(string.punctuation),  # All punctuation marks
        *set(string.digits),       # All single digits
        # Specific problematic tokens
        '’', '“', '”', "'s", "''", '``', '—', '--', '–', "\"", "\'","<", ">", '‘', 
        '...', '&', '@', '*', '#', '{', '}', 'mr.', "Mr.","Mrs.","Ms.","Miss","Mx.","Dr.","Prof.","Rev.","Hon.","Sir","Dame","Fr.","Sr.","Br.","Capt.","Maj.","Col.","Gen.","Lt.","Sgt.","Esq.","Jr.","Sr."
    }
  
    for token in tokens_lower:
        under_maximum_num_size = len(token) < 2
        # Skip if token is in stop words
        if token in lehn_cut_words:
            continue
    
        if token in stop_words:
            continue
        
        # Skip if token is in unwanted patterns
        if token in unwanted_patterns:
            continue
        
        # Skip if token is a single character (after stopword removal)
        if len(token) <= 1:
            continue

        if token.isdigit() and under_maximum_num_size:
            continue
      
        # Skip if repeated characters (NEW FILTER)
        if len(token) >= 2 and all(char == token[0] for char in token):
            continue
        
        # Skip tokens that are mostly special characters
        if all(char in string.punctuation for char in token):
            continue
        
        filtered_tokens.append(token)
    return filtered_tokens


def process_text(text):
    """
    Process text through tokenization, standardization, stop word removal, and stemming
    """
      
    # Initialize stemmer
    stemmer = PorterStemmer()
  
    # Delete emails and urls
    text = re.sub(r'http\S+', '', text)
    text = re.sub(r'\S+@\S+', '', text)
  
    # Step 1: Tokenization
    tokens = word_tokenize(text)
  
    # Step 2: Standardization (convert to lowercase)
    tokens_lower = [token.lower() for token in tokens]
  
    # Step 3: Stop word removal
    stop_words = set(stopwords.words('english'))
    # filtered_tokens = [token for token in tokens_lower if token not in stop_words]
  
    filtered_tokens = filter_tokens(tokens_lower, stop_words)
    # filtered_tokens = filter_tokens_regex(tokens_lower, stop_words)

  
    # Step 4: Stemming
    stemmed_tokens = [stemmer.stem(token) for token in filtered_tokens]
    string_counter.update(stemmed_tokens)
    return string_counter



def read_all_texts(dataset):
    total_lines = 0
    print("counting lines....")
    with open(dataset, "r", encoding="utf-8") as f:
        total_lines = sum(1 for _ in f) 
  
    print("reading file....")
    with open(dataset, "r", encoding="utf-8") as f:
        # print("all ok1")
        i = 0
        for line in f:
            print(f"{i}/{total_lines}")
            i+=1
            # print("all ok2")
            data = json.loads(line)
            text = data.get("text", "")
            if(not text):
                print("text couldn't be fetched, error")
            # print("all ok2.5")
            process_text(text)

def read_file(file_path):
    try:
        with open(file_path, 'r', encoding='utf-8') as f:
            text = f.read()
            return process_text(text)
            # return
    except FileNotFoundError:
        print(f"Error: File '{file_path}' not found", file=sys.stderr)
        return None
    except Exception as e:
        print(f"Error reading file: {e}", file=sys.stderr)
        return None

def save_counter_binary(counter, filename):
    with open(filename, 'wb') as f:
        # Write number of entries
        f.write(struct.pack('Q', len(counter)))
    
        for string, count in counter.items():
            # Write string length + string bytes + count
            encoded = string.encode('utf-8')
            f.write(struct.pack('I', len(encoded)))  # string length
            f.write(encoded)                         # string bytes
            f.write(struct.pack('I', count))         # count


# ── INITIALIZE FD4 WRAPPER ───────────────────────────────────────────────
fd4 = None
try:
    # Check if fd4 is a valid file descriptor
    os.fstat(4)
    # Wrap it with our DualPipeLogger
    fd4 = DualPipeLogger(4, FD4_LOG_FILE)
    print(f"[main] fd4 initialized. Logging to {FD4_LOG_FILE}", file=sys.stderr)
except OSError:
    print("[main] ERROR: fd4 not available.", file=sys.stderr)
    # For testing without a pipe, you might want to uncomment the next line:
    # fd4 = open(FD4_LOG_FILE, "w", encoding="utf-8") 
# ─────────────────────────────────────────────────────────────────────────


def insert_documents(n):
    if fd4:
        fd4.write(f"I {n}\n")
        process_next_batch(n)
    else:
        print("Error: fd4 is not open.", file=sys.stderr)

def extract_top_k(k):
    if fd4:
        fd4.write(f"K {k}\n")
        fd4.flush()

def send_to_data_structure(string_counter):
    if fd4:
        fd4.write(f"{len(string_counter)}\n")
        for string, count in string_counter.most_common():
            fd4.write(f"{count} {string}\n")

def send_new_t(T):
    if fd4:
        fd4.write(f"T {T}\n")
        fd4.flush()

def process_next_batch(batch_size: int) -> bool:
    """
    Process the next batch of files, starting from where we left off.
  
    Returns:
        bool: True if files were processed, False if all files are done
    """
    global LAST_FILE_INDEX
  
    # 1. Get sorted list of files
    all_files = sorted(
        [p for p in Path(DATA_DIR).iterdir() if p.is_file()],
        key=lambda p: p.name
    )
  
    # 2. Check if we're already at the end
    if LAST_FILE_INDEX >= len(all_files):
        return False

    # 3. Get the next batch
    batch = all_files[LAST_FILE_INDEX:LAST_FILE_INDEX + batch_size]
  
    # start = 0
    # 4. Process each file
    for file_path in batch:
        # fd4.write(f"{start}\n")
        string_counter = read_file(file_path)
        send_to_data_structure(string_counter)
        # start += 1

    # 5. Update the global index
    LAST_FILE_INDEX += len(batch)
  
    return True


def testing():
    test_tokens = [
        "hello",       # Should keep
        "++++",        # Should remove
        "iiiiii",      # Should remove  
        "good",        # Should keep
        "!!!",         # Should remove
        "abc",         # Should keep
        "aaaa",        # Should remove
        "book",        # Should keep
        "---",         # Should remove
    ]

    keep = filter_tokens(test_tokens)
    for token in test_tokens:
        if(token in keep):
            print(f"'{token}': KEEP")
        else:
            print(f"'{token}': REMOVE")



def main():
    run_interface(insert_documents, extract_top_k, send_new_t) 
  
    # dataset = "./dataset_2/ftrain_fixed.jsonl"
    


if __name__ == "__main__":
    # testing()
    main()