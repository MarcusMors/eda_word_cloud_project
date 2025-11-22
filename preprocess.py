import json
import re
import string
import struct
from collections import Counter

import nltk
from nltk.corpus import stopwords
from nltk.stem import PorterStemmer
from nltk.tokenize import word_tokenize

# Download required NLTK data
nltk.download('punkt')
nltk.download('stopwords')
nltk.download('punkt_tab')
string_counter = Counter()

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

# # Numbers mixed with punctuation (like "2.")
# if re.match(r'^\d+\.$', token_lower):
#     return False

def filter_tokens_regex(tokens_lower,stop_words=set(stopwords.words('english'))):
  filtered_tokens = []
  for token in tokens_lower:
      token_lower = token.lower()
      
      # Skip stopwords
      if token_lower in stop_words:
          continue
          
      # Skip if it's purely punctuation/special characters
      if re.match(r'^[\W_\d]+$', token_lower):  # Only non-word characters and digits
          continue
          
      # Skip single characters and digits
      if len(token_lower) <= 1:
          continue
          
      # Skip tokens that are single digits
      if token_lower.isdigit() and len(token_lower) == 1:
          continue
          
      # Skip specific unwanted tokens (your list)
      unwanted_tokens = {
          'mr.', '’', '“', '”', "'s", "''", '``', '—', '--', '–', 
          '...', '‘', '&', '[', ']', '@', '{', '}', '|'
      }
      if token_lower in unwanted_tokens:
          continue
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


def main():
  read_all = "all"
  read_next = "next"
  
  dataset = "./dataset_2/ftrain_fixed.jsonl"
  

  while True:
    command = input("Enter command (all/next/exit): ").strip().lower()
    
    if command == read_all:
      print("Reading all data...")
      read_all_texts(dataset)
      save_counter_binary(string_counter, "string_counter.bin")
      print("String counter saved to 'string_counter.bin'")
      
    elif command == read_next:
      print("Reading next data chunk...")
      # read_all_texts(dataset)
      # Add logic to read next data chunk
    elif command == "exit":
      print("Exiting program.")
      break
    else:
      print("Invalid command. Please enter 'all', 'next', or 'exit'.")
    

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

if __name__ == "__main__":
  # testing()
  main()


