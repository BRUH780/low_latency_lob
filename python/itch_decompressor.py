# Imports
import requests
import os
import sys
from pathlib import Path
from dotenv import load_dotenv
from requests import HTTPError, Timeout
from tqdm import tqdm
import gzip

# Decompress .gz in python as real live exchange feeds are not compressed
load_dotenv()
data_dir = os.getenv("DATA_DIR")
data_dir = Path(data_dir)
COMPRESSED_DIR = data_dir/"raw"/"itch_raw.txt.gz"
DECOMPRESSED_DIR = data_dir/"raw"/"itch_raw.bin"

if not COMPRESSED_DIR.exists():
    sys.exit("Download compressed ITCH data using itch_downloader.py first")
else:
    compressed_size = COMPRESSED_DIR.stat().st_size
    
    if compressed_size < 1024**2: # 1 MB
        sys.exit("File size smaller than 1 MB")
    else:
        with gzip.open(COMPRESSED_DIR, "rb") as c, open(DECOMPRESSED_DIR, "wb") as d:
            w = 0
            while True:
                c.seek(w)
                decompressed = c.read(1024**2)
                if decompressed == b'':
                    sys.exit("done")
                d.write(decompressed)
                w += len(decompressed)
                        
            


