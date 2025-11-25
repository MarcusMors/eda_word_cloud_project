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
        setInterval(function() {
            var img = document.getElementById('cloudImage');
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
    if not frequencies:
        return

    try:
        wc = WordCloud(width=800, height=400, background_color='white')
        wc.generate_from_frequencies(frequencies)
        wc.to_file(IMAGE_PATH)
        print(f" >> New WordCloud generated with {len(frequencies)} items.")
    except Exception as e:
        print(f"Error generating cloud: {e}")

def input_listener():
    print(" >> Input listener started. Waiting for data...")
    
    while True:
        try:
            line = sys.stdin.readline()
            if not line:
                break
                
            line = line.strip()
            if not line:
                continue
            
            try:
                num_items = int(line)
            except ValueError:
                print(f"Error: Expected an integer size, got '{line}'")
                continue

            current_data = {}
            
            for _ in range(num_items):
                data_line = sys.stdin.readline().strip()
                parts = data_line.split(maxsplit=1)
                
                if len(parts) == 2:
                    try:
                        count = int(parts[0])
                        word = parts[1]
                        current_data[word] = count
                    except ValueError:
                        pass
            
            generate_wordcloud(current_data)

        except Exception as e:
            print(f"Input error: {e}")
            break

@app.route('/')
def index():
    return render_template_string(HTML_TEMPLATE)

if __name__ == "__main__":
    t = threading.Thread(target=input_listener, daemon=True)
    t.start()

    print(f" >> Server running at http://localhost:{PORT}", file=sys.stderr)
    app.run(host='0.0.0.0', port=PORT, debug=False, use_reloader=False)
