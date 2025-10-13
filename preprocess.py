import json

import nltk
from nltk.corpus import stopwords
from nltk.stem import PorterStemmer
from nltk.tokenize import word_tokenize

# Download required NLTK data
nltk.download('punkt')
nltk.download('stopwords')
nltk.download('punkt_tab')

def process_text(text):
  """
  Process text through tokenization, standardization, stop word removal, and stemming
  """
  # Initialize stemmer
  stemmer = PorterStemmer()
  
  # Step 1: Tokenization
  tokens = word_tokenize(text)
  print(f"Original tokens: {tokens}")
  
  # Step 2: Standardization (convert to lowercase)
  tokens_lower = [token.lower() for token in tokens]
  print(f"After lowercase: {tokens_lower}")
  
  # Step 3: Stop word removal
  stop_words = set(stopwords.words('english'))
  filtered_tokens = [token for token in tokens_lower if token not in stop_words]
  print(f"After stop word removal: {filtered_tokens}")
  
  # Step 4: Stemming
  stemmed_tokens = [stemmer.stem(token) for token in filtered_tokens]
  print(f"After stemming: {stemmed_tokens}")
  
  return stemmed_tokens
# Example usage

# def read_all_texts(dataset):
#     encoding = 'utf-8'
#     print(f"Trying encoding: {encoding}")
#     with open(dataset, "r", encoding=encoding) as f:
#       for line_num, line in enumerate(f, 1):
#         line = line.strip()
#         # print(line)
#         # input()
#         if not line:
#           continue
          
#         try:
#           data = json.loads(line)
#           text = data.get("text", "")
#           if text:
#             print(f"\n--- Processing document {line_num} ---")
#             process_text(text)
#         except json.JSONDecodeError:
#           continue
              
#     print(f"Successfully read with {encoding}")
  
def read_all_texts(dataset):
  with open(dataset, "r", encoding="utf-8") as f:
    # print("all ok1")
    for line in f:
      # print("all ok2")
      data = json.loads(line)
      text = data.get("text", "")
      if(not text):
        print("text couldn't be fetched, error")
      # print("all ok2.5")
      process_text(text)
      
def main():
  read_all = "all"
  read_next = "next"
  
  dataset = "./dataset_2/ftrain_fixed.jsonl"
  

  while True:
    command = input("Enter command (all/next/exit): ").strip().lower()
    
    if command == read_all:
      print("Reading all data...")
      read_all_texts(dataset)
    elif command == read_next:
      print("Reading next data chunk...")
      # read_all_texts(dataset)
      # Add logic to read next data chunk
    elif command == "exit":
      print("Exiting program.")
      break
    else:
      print("Invalid command. Please enter 'all', 'next', or 'exit'.")
  
if __name__ == "__main__":
  main()