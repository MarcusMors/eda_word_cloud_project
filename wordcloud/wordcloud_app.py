import logging
import os
import sys
import threading
import time

from flask import Flask, render_template_string, send_file

from wordcloud import WordCloud

# --- 1. SETUP PATHS & LOGGING ---
# We use relative paths so this works regardless of where you call it from
BASE_DIR = os.path.dirname(os.path.abspath(__file__))
STATIC_DIR = os.path.join(BASE_DIR, 'static')
IMAGE_PATH = os.path.join(STATIC_DIR, 'current_cloud.png')

# The log file requested
LOG_FILE = os.path.join(BASE_DIR, 'input_stream.log')

# Ensure static folder exists
os.makedirs(STATIC_DIR, exist_ok=True)

# Clean up Flask internal logging to keep the console clean
log = logging.getLogger('werkzeug')
log.setLevel(logging.ERROR)

app = Flask(__name__)

# --- 2. THE FLASK WEB SERVER (Consumer) ---
# This serves the HTML and the Image to the browser

HTML_TEMPLATE = """
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Live WordCloud</title>
    <style>
        body { font-family: sans-serif; display: flex; flex-direction: column; align-items: center; background-color: #f4f4f4; padding-top: 50px; }
        .card { background: white; padding: 20px; box-shadow: 0 4px 8px rgba(0,0,0,0.1); border-radius: 8px; text-align: center; }
        img { max-width: 90vw; height: auto; border: 1px solid #ccc; margin-top: 15px; }
        .status { color: #666; font-size: 0.9rem; margin-top: 10px; }
    </style>
</head>
<body>
    <div class="card">
        <h2>Live Data Stream</h2>
        <img id="wc_image" src="/current_cloud.png" alt="Waiting for data stream..." />
        <div class="status">Refreshes automatically when data arrives</div>
    </div>
    <script>
        // Poll for a new image every 1 second
        setInterval(() => {
            const img = document.getElementById('wc_image');
            img.src = "/current_cloud.png?t=" + new Date().getTime();
        }, 1000);
    </script>
</body>
</html>
"""

@app.route('/')
def index():
    return render_template_string(HTML_TEMPLATE)

@app.route('/current_cloud.png')
def serve_image():
    if os.path.exists(IMAGE_PATH):
        return send_file(IMAGE_PATH, mimetype='image/png')
    else:
        # Return a blank pixel or 404 if no data yet
        return "", 404

# --- 3. THE WORDCLOUD GENERATOR ---

def update_wordcloud(freq_dict):
    """Generates the image and saves it to disk."""
    if not freq_dict:
        return

    try:
        wc = WordCloud(
            width=800, 
            height=400, 
            background_color="white",
            max_words=100,
            colormap="magma"
        )
        wc.generate_from_frequencies(freq_dict)
        wc.to_file(IMAGE_PATH)
        print(f" > [WordCloud] Image updated: {len(freq_dict)} words.")
    except Exception as e:
        print(f" > [Error] generating image: {e}")

# --- 4. THE INPUT PROCESSOR (Producer) ---
# This runs in a separate thread to listen to the pipe continuously

def stdin_listener():
    """
    Reads STDIN line-by-line.
    Logs inputs to 'wordcloud/input_stream.log'.
    Parses the protocol:
      Line 1: N (number of items)
      Line 2..N+1: "Frequency Word"
    """
    
    # Open the log file for appending
    log_f = open(LOG_FILE, 'a')
    
    print(" > [System] Listening to STDIN...")
    
    current_batch_size = 0
    items_read = 0
    current_freq_map = {}
    
    # State: 0 = Waiting for N, 1 = Reading items
    state = 0 

    while True:
        try:
            # sys.stdin.readline() blocks until data arrives.
            # This handles the "human speed" vs "computer speed" perfectly.
            line = sys.stdin.readline()
            
            # If line is empty, the pipe was closed (EOF)
            if not line:
                break
            
            # --- LOGGING REQUIREMENT ---
            log_f.write(line)
            log_f.flush() # Ensure it hits the disk immediately
            # ---------------------------

            clean_line = line.strip()
            if not clean_line:
                continue

            if state == 0:
                try: # Expecting 'N'
                    current_batch_size = int(clean_line)
                    current_freq_map = {}
                    items_read = 0
                    state = 1
                except ValueError:
                    print(f" > [Error] Expected number, got: '{clean_line}'")

            elif state == 1: # Waiting pairs "int string"
                parts = clean_line.split(maxsplit=1)
                if len(parts) >= 2:
                    try:
                        freq = int(parts[0])
                        word = parts[1]
                        
                        # Sum frequencies if word appears multiple times in one batch
                        if word in current_freq_map:
                            current_freq_map[word] += freq
                        else:
                            current_freq_map[word] = freq
                            
                    except ValueError:
                        print(f" > [Error] parsing line: {clean_line}")
                
                items_read += 1

                # Check if batch is complete
                if items_read >= current_batch_size:
                    # Batch done, update image
                    update_wordcloud(current_freq_map)
                    state = 0 # Go back to waiting for N

        except Exception as e:
            print(f"Error in listener: {e}")

    log_f.close()

# --- 5. MAIN EXECUTION ---
if __name__ == "__main__":
    # Create the log file or clear it
    with open(LOG_FILE, 'w') as f:
        f.write(f"--- Session Start: {time.ctime()} ---\n")

    # Start the STDIN listener in a background thread (Daemon)
    # Daemon means this thread will automatically die when the main Flask app quits.
    t = threading.Thread(target=stdin_listener, daemon=True)
    t.start()

    # Start the Flask web server (this blocks the main thread)
    print(f" > [Server] Running on http://0.0.0.0:5000")
    app.run(host='0.0.0.0', port=5000, debug=False)