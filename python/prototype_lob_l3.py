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
                    order_details = {"side": message[columns[5]], 
                                     "timestamp": int(message[columns[3]]),
                                     "shares": int(message[columns[6]]), 
                                     "price": int(message[columns[8]]),
                                     "ref": order_ref}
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
                    new_order_details = {"side": side, 
                                         "timestamp": int(message[columns[3]]),
                                         "shares": int(message[columns[6]]), 
                                         "price": int(message[columns[7]]),
                                         "ref": new_order_ref}
                    self.book.pop(original_order_ref)
                    self.book[new_order_ref] = new_order_details
                case _:
                    pass
            
        self.book_df = pl.DataFrame(list(self.book.values()))

    def compute_l1_lob(self):
        self.s_df = self.book_df.filter(pl.col("side") == "S")
        self.b_df = self.book_df.filter(pl.col("side") == "B")

        best_sell_price = self.s_df.select(pl.col("price").min()).item()
        best_buy_price = self.b_df.select(pl.col("price").max()).item()

        sell_shares = self.s_df.filter(pl.col("price") == best_sell_price).select(pl.col("shares").sum()).item()
        buy_shares = self.b_df.filter(pl.col("price") == best_buy_price).select(pl.col("shares").sum()).item()

        spread = (best_sell_price - best_buy_price)

        print(f"L1 ORDER BOOK")
        print("-" * 40)
        print(f"ASK:  ${(best_sell_price / 10**4):.2f} x {sell_shares} shares")
        print(f"----- SPREAD: ${(spread / 10**4):.2f} -----")
        print(f"BID:  ${(best_buy_price / 10**4):.2f} x {buy_shares} shares")
        print("-" * 40)
        print("\n")

    def compute_l3_lob(self, n):
        self.s_df = self.book_df.filter(pl.col("side") == "S")
        self.b_df = self.book_df.filter(pl.col("side") == "B")

        s_l3 = {}
        b_l3 = {}
        for row in self.s_df.iter_rows(named=True):
            if row["price"] not in list(s_l3.keys()):
                s_l3[row["price"]] = [{"order_ref": row["ref"], "shares": row["shares"]}]
            elif row["price"] in list(s_l3.keys()):
                s_l3[row["price"]].append({"order_ref": row["ref"], "shares": row["shares"]})
        s_l3 = sorted(s_l3.items())[:n]

        for row in self.b_df.iter_rows(named=True):
            if row["price"] not in list(b_l3.keys()):
                b_l3[row["price"]] = [{"order_ref": row["ref"], "shares": row["shares"]}]
            elif row["price"] in list(b_l3.keys()):
                b_l3[row["price"]].append({"order_ref": row["ref"], "shares": row["shares"]})
        b_l3 = sorted(b_l3.items(), reverse=True)[:n]

        spread = (s_l3[0][0]/10**4) - (b_l3[0][0]/10**4)

        print("L3 ORDER BOOK")
        print("-"*40)
        print("EARLIEST --------------> LATEST (FIFO)")
        for idx in range(n):
            idx = n - 1 - idx
            print(f"ASK: ${((s_l3[idx][0])/10**4):.2f} | {s_l3[idx][1:][0]}")
        print(f"---------- SPREAD: {spread:.2f} ----------")
        for idx in range(n):
            print(f"BID: ${((b_l3[idx][0])/10**4):.2f} | {b_l3[idx][1:][0]}")
        print("\n")
    
book = OrderBook(df)
book.construct_book()
book.compute_l1_lob()
book.compute_l3_lob(10)