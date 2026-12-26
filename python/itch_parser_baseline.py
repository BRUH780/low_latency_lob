import os
from dotenv import load_dotenv
from pathlib import Path
from struct import *
import csv
import sys
import sys

load_dotenv()
data_dir = os.getenv("DATA_DIR")
data_dir = Path(data_dir)
INPUT_DIR = data_dir/"raw"/"itch_raw.bin"
OUTPUT_DIR = data_dir/"parsed"/"baseline_parsed.csv"
BASELINE_TICKER =   "AAPL" # Only parse AAPL messages to keep the baseline file small
baseline_stock_locate = None

if len(sys.argv) == 1:
    max = 100_000
    max_msgs = max
else:
    max = int(sys.argv[1])
    max_msgs = max

## Baseline parser will focus only on correctness and not on speed
HEADER = ["H", "H", "6s"]  # stock locate, tracking number, timestamp
ITCH_FORMATS = {
    "S": HEADER + ["c"],
    "R": HEADER + ["8s", "c", "c", "I", "c", "c", "2s", "c", "c", "c", "c", "c", "I", "c"],
    "H": HEADER + ["8s", "c", "c", "4s"],
    "Y": HEADER + ["8s", "c"],
    "L": HEADER + ["4s", "8s", "c", "c", "c"],
    "V": HEADER + ["Q", "Q", "Q"],
    "W": HEADER + ["c"],
    "K": HEADER + ["8s", "I", "c", "I"],
    "J": HEADER + ["8s", "I", "I", "I", "I"],
    "h": HEADER + ["8s", "c", "c"],
    "A": HEADER + ["Q", "c", "I", "8s", "I"],
    "F": HEADER + ["Q", "c", "I", "8s", "I", "4s"],
    "E": HEADER + ["Q", "I", "Q"],
    "C": HEADER + ["Q", "I", "Q", "c", "I"],
    "X": HEADER + ["Q", "I"],
    "D": HEADER + ["Q"],
    "U": HEADER + ["Q", "Q", "I", "I"],
    "P": HEADER + ["Q", "c", "I", "8s", "I", "Q"],
    "Q": HEADER + ["Q", "8s", "I", "Q", "c"],
    "B": HEADER + ["Q"],
    "I": HEADER + ["Q", "Q", "c", "8s", "I", "I", "I", "c", "c"],
    "N": HEADER + ["8s", "c"],
    "O": HEADER + ["8s", "c", "I", "I", "I", "Q", "I", "I"],
}

if not (data_dir/"parsed").exists():
    (data_dir/"parsed").mkdir(parents=True, exist_ok=True)

print("Parsing...")
with open(INPUT_DIR, "rb") as i, open(OUTPUT_DIR, "w", newline="") as o:
    while True:
        length = i.read(2)
        msg_type = i.read(1)
        if length == b'': # End of raw binary file
            break
        length = unpack(">H", length)[0]
        msg_type = (unpack(">c", msg_type)[0]).decode("ascii")
        
        all_fields = [msg_type]
        for format_code in ITCH_FORMATS[msg_type]:
            field = i.read(calcsize(f">{format_code}"))
            field = unpack(f">{format_code}", field)[0]
            if format_code in ["c", "2s", "4s", "8s"]:
                field = field.decode("ascii").strip()
            if format_code == "6s":
                field = int.from_bytes(field)
            all_fields.append(field)
        if all_fields[0] == "R" and all_fields[4] == BASELINE_TICKER:
            baseline_stock_locate = all_fields[1]

        if all_fields[1] == baseline_stock_locate:
            write_csv = csv.writer(o)
            write_csv.writerow(all_fields)
            if max == 0:
                sys.exit(f"{max_msgs} {BASELINE_TICKER} messages parsed and saved to {OUTPUT_DIR}")
            else:
                max -= 1

# Note some fields are still improperly represented (timestamp, price, etc)   



   