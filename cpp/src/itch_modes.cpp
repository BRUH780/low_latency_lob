#include "itch_parser.hpp"
#include <string>
#include <vector>
#include <queue>
#include <map>
#include <cstdint>
#include <fstream>
#include <algorithm>
#include <iostream>


// count total messages in the day
std::uint64_t count_total_messages(std::string path = "/home/zhixuan/projects/low_latency_lob/data/raw/itch_raw.bin") {
    std::vector<char> buffer(4*1024*1024);
    std::uint64_t total_msgs = 0;

    std::ifstream file(path);
    while (true) {
        file.read(buffer.data(), buffer.size());
        std::uint64_t position = 0;
        std::uint64_t block_size = file.gcount();
        if (block_size == 0) {break;}
        while (position+2 <= block_size) {
            std::uint16_t length = (std::uint64_t(static_cast<std::uint8_t>(buffer[position])) << 8) // Convert to Big-endian
                     |  std::uint64_t(static_cast<std::uint8_t>(buffer[position+1]));
            
            if (position + length + 2 > block_size) {break;}
            else {
                total_msgs++;
                position += (2+length);
            }  
        }
        uint64_t leftover = block_size - position;
        if (leftover > 0) {
            file.clear();
            file.seekg(-static_cast<std::streamoff>(leftover), std::ios::cur);
        }
    }
    return total_msgs;
}

// add order: A, F
// order executed/ cancelled : E, C, X (all will have same effect on the book)
// order deleted: D
// order replaced: U
// these are all the orders relevant to a L3 LOB

struct Order {
    std::uint64_t ref;
    std::uint64_t price;
    std::uint64_t shares;
    std::uint64_t timestamp;
    char side;
};


class Book {
public:
    std::vector<Order> buy, sell;

public:
    void add_order(char side, std::uint64_t ref, std::uint64_t price, std::uint64_t shares, std::uint64_t timestamp) {
        Order add;
        add.ref = ref;
        add.price = price;
        add.side = side;
        add.shares = shares;
        add.timestamp = timestamp;
        if (add.side == 'b') {
            buy.push_back(add);
        }
        else if (add.side == 's') {
            sell.push_back(add);
        }
        else {std::cout << "This should not appear" << std::endl;}
    }

    void execute_order(char side, std::uint64_t ref, std::uint64_t shares) {
        if (side == 'b') {
            auto it = std::ranges::find(buy, ref, &Order::ref);   
            if (it != buy.end()) {          
                it->shares -= shares;
                if (it->shares == 0) {
                    buy.erase(it);
                }
            }
        }
        else if (side == 's') {
            auto it = std::ranges::find(sell, ref, &Order::ref);   
            if (it != sell.end()) {          
                it->shares -= shares;
                if (it->shares == 0) {
                    sell.erase(it);
                }
            }
        }
        else {std::cout << "This should not appear" << std::endl;}
    }

    void delete_order(char side, std::uint64_t ref) {
        if (side == 'b') {
            auto it = std::ranges::find(buy, ref, &Order::ref);
            if (it != buy.end()) {
                buy.erase(it);
            }
        }
        else if (side == 's') {
            auto it = std::ranges::find(sell, ref, &Order::ref);
            if (it != sell.end()) {
                sell.erase(it);
            }
        }
        else {std::cout << "This should not appear" << std::endl;}
    }

    void replace_order(std::uint64_t original_order_ref, std::uint64_t new_order_ref, std::uint64_t shares, std::uint64_t price, std::uint64_t timestamp) {
        auto it_b = std::ranges::find(buy, original_order_ref, &Order::ref);
        auto it_s = std::ranges::find(sell, original_order_ref, &Order::ref);
        if (it_b != buy.end()) {
            Order new_order;
            new_order.ref = new_order_ref;
            new_order.price = price;
            new_order.side = 'b';
            new_order.shares = shares;
            new_order.timestamp = timestamp;
            buy.erase(it_b);
            buy.push_back(new_order);
        }
        else if (it_s != sell.end()) {
            Order new_order;
            new_order.ref = new_order_ref;
            new_order.price = price;
            new_order.side = 's';
            new_order.shares = shares;
            new_order.timestamp = timestamp;
            sell.erase(it_s);
            sell.push_back(new_order);
        }
        else {std::cout << "This should not appear" << std::endl;}
    }

    void current_book() {
 

    }
        




};

// TOFIX: uppercase 'B' and 'S'
// TOFIX: delete and execute doesnt provide sides, use same logic as replace order to identify.