# Imports
import requests
import os
import sys
from pathlib import Path
from dotenv import load_dotenv
from requests import HTTPError, Timeout
from tqdm import tqdm

load_dotenv()
DATA_DIR = os.getenv("DATA_DIR")
DATE = os.getenv("DATE")

if DATA_DIR:
    data_dir = Path(DATA_DIR)
    raw_dir = data_dir/"raw"
    raw_dir.mkdir(parents=True, exist_ok=True)
else:
    sys.exit("Input a valid data path in .env")

if DATE:
    try:
        print("Attempting to fetch NASDAQ ITCH...")
        r = requests.get(f"https://emi.nasdaq.com/ITCH/Nasdaq%20ITCH/S{DATE}-v50.txt.gz", stream=True, timeout=30)
        r.raise_for_status()
    except HTTPError:
        sys.exit(f"Request failed, status code: {r.status_code}, check if date is available on NASDAQ ITCH.")
    except Timeout:
        sys.exit("Request timed out")
else:
    sys.exit("Input a date in .env")

# Write content to data directory
FILE_NAME = "itch_raw.txt.gz"
itch_file = raw_dir/FILE_NAME
if itch_file.exists():
    sys.exit(f"{FILE_NAME} already exists.")
print(f"Writing content to {itch_file}...")

total_size = int(r.headers["content-length"])

with open(itch_file, "wb") as f: 
    bar = tqdm(total=total_size, unit="B", unit_scale=True, unit_divisor=1024)
    for chunk in r.iter_content(chunk_size=8 * 1024 * 1024):  
        f.write(chunk)
        bar.update(len(chunk))

