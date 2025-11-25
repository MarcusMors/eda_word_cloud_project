import os
import sys
import threading
import time

from flask import Flask, render_template_string

from wordcloud import WordCloud

IMAGE_FOLDER = 'static'
IMAGE_NAME = 'current_cloud.png'
IMAGE_PATH = os.path.join(IMAGE_FOLDER, IMAGE_NAME)
PORT = 5000

# Create the static folder if it doesn't exist
if not os.path.exists(IMAGE_FOLDER):
    os.makedirs(IMAGE_FOLDER)

app = Flask(__name__)

HTML_TEMPLATE = """
<!DOCTYPE html>
<html>
<head>
    <title>Live Word Cloud</title>
    <style>
        body { font-family: sans-serif; text-align: center; background: #f4f4f4; }
        h1 { color: #333; }
        .container { margin-top: 50px; }
        img { border: 5px solid #fff; box-shadow: 0 0 10px rgba(0,0,0,0.1); max-width: 90%; }
    </style>
    <script>
        // Reload the image every second to show the latest word cloud
        setInterval(function() {
            var img = document.getElementById('cloudImage');
            // Appending a timestamp forces the browser to fetch the new image, 
            // bypassing the cache.
            img.src = "/static/current_cloud.png?t=" + new Date().getTime();
        }, 1000);
    </script>
</head>
<body>
    <div class="container">
        <h1>Live Input Word Cloud</h1>
        <img id="cloudImage" src="/static/current_cloud.png" alt="Waiting for data...">
    </div>
</body>
</html>
"""

def generate_wordcloud(frequencies):
    """Generates the word cloud and saves it as a file."""
    if not frequencies:
        return

    try:
        # Use a higher resolution for better image quality
        wc = WordCloud(width=1000, height=500, background_color='white')
        wc.generate_from_frequencies(frequencies)
        wc.to_file(IMAGE_PATH)
        # Use sys.stderr for non-data output to keep it separate from stdin/stdout
        print(f" >> New WordCloud generated with {len(frequencies)} unique words.", file=sys.stderr)
    except Exception as e:
        print(f"Error generating cloud: {e}", file=sys.stderr)

def input_listener():
    """Reads batches of word-frequency data from standard input."""
    print(" >> Input listener started. Waiting for data...", file=sys.stderr)
    
    while True:
        try:
            # 1. Read the number of items (N) in the batch
            line = sys.stdin.readline()
            if not line:
                print(" >> End of input stream reached.", file=sys.stderr)
                break
            
            line = line.strip()
            if not line:
                continue

            try:
                num_items = int(line)
                if num_items <= 0:
                    print(f"Warning: Count of items is zero or negative: {num_items}", file=sys.stderr)
                    continue
            except ValueError:
                print(f"Error: Expected an integer size for N, got '{line}'", file=sys.stderr)
                continue

            # 2. Read the next N lines, each containing "count word"
            current_data = {}
            valid_items_read = 0
            
            for i in range(num_items):
                data_line = sys.stdin.readline().strip()
                if not data_line:
                    # Break if the stream ends unexpectedly before all N items are read
                    print(f"Warning: Reached end of stream before reading {num_items} items. Read {valid_items_read} items.", file=sys.stderr)
                    break

                # Split only on the first space: e.g., "6" and "isra"
                parts = data_line.split(maxsplit=1) 
                
                if len(parts) == 2:
                    try:
                        count = int(parts[0])
                        word = parts[1]
                        
                        # Accumulate frequencies for identical words (like 'isra' and 'dimarco' in your example)
                        current_data[word] = current_data.get(word, 0) + count
                        valid_items_read += 1
                    except ValueError:
                        print(f"Warning: Skipping line '{data_line}'. Frequency is not an integer.", file=sys.stderr)
                        continue
                else:
                    print(f"Warning: Skipping line '{data_line}'. Format is not 'count word'.", file=sys.stderr)
                    continue
            
            # 3. Generate WordCloud with the collected data
            if valid_items_read > 0:
                generate_wordcloud(current_data)
            else:
                print(" >> No valid data read for this batch. Skipping WordCloud generation.", file=sys.stderr)

        except Exception as e:
            print(f"Fatal Input error: {e}", file=sys.stderr)
            break

@app.route('/')
def index():
    """Renders the HTML page with the live-reloading image."""
    return render_template_string(HTML_TEMPLATE)

if __name__ == "__main__":
    # Start the input listener thread
    t = threading.Thread(target=input_listener, daemon=True)
    t.start()

    print(f" >> Server running at http://0.0.0.0:{PORT}", file=sys.stderr)
    # Start the Flask web server
    app.run(host='0.0.0.0', port=PORT, debug=False, use_reloader=False)