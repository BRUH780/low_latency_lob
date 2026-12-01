from pathlib import Path
import polars as pl
import os
from dotenv import load_dotenv
import sys

load_dotenv()
data_dir = Path(os.getenv("DATA_DIR"))
INPUT_DIR = data_dir/"parsed"/"baseline_parsed.csv"
OUTPUT_DIR = data_dir/"book"/"python"     # seperate folders for outputs from cpp and from python

# Create a level 3 lob(snapshots of the lob) at specific timestamps throughout the day
df = pl.read_csv(INPUT_DIR)
STOCK_LOCATE = (df.columns)[1] # AAPL's stock locate
RELEVANT_MESSAGE_TYPES = ["A", "F", "E", "C", "X", "D", "U"]
if len(sys.argv) == 1:
    snapshot_time = "09:00:00" # EST
else:
    snapshot_time = sys.argv[1] ## HH:MM:SS format
if len(snapshot_time) != 8:
    sys.exit("Input time in HH:MM:SS format.")
hour, minute, second = snapshot_time.split(":")
hour = int(hour) * 60 * 60
minute = int(minute) * 60
snapshot_time = (hour + minute + int(second)) * 10**9 ## ns after midnight

columns = df.columns
df = df.filter(pl.col(columns[3]).cast(pl.Int64) <= snapshot_time)

class OrderBook():
    def __init__(self, df):
        self.df = df
        self.book = {}

    def construct_book(self):
        for message in self.df.iter_rows(named=True):
            message_type = message[columns[0]]
            match message_type:
                case "A" | "F":
                    order_ref = message[columns[4]]
                    order_details = {"side": message[columns[5]], "timestamp": int(message[columns[3]]),"shares": int(message[columns[6]]), "price": int(message[columns[8]])}
                    self.book[order_ref] = order_details
                case "E" | "C" | "X": # same action for the book
                    order_ref = message[columns[4]] 
                    shares_deducted = message[columns[5]] 
                    self.book[order_ref]["shares"] -= int(shares_deducted)
                    if self.book[order_ref]["shares"] == 0:
                        self.book.pop(order_ref)
                case "D":
                    order_ref = message[columns[4]]
                    self.book.pop(order_ref)
                case "U":
                    original_order_ref = message[columns[4]]
                    new_order_ref = message[columns[5]]
                    side = self.book[original_order_ref]["side"]
                    new_order_details = {"side": side, "timestamp": int(message[columns[3]]),"shares": int(message[columns[6]]), "price": int(message[columns[7]])}
                    self.book.pop(original_order_ref)
                    self.book[new_order_ref] = new_order_details
                case _:
                    pass

    def sanity_check(self):
        for message in self.df.iter_rows(named=True):
            message_type = 
                    
    