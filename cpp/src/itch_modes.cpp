#include "itch.hpp"
#include <string>
#include <vector>
#include <map>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <functional>
#include <iomanip>
#include <algorithm>

// count total messages in the day
std::uint64_t count_total_messages(std::string path) {
    std::vector<char> buffer(4*1024*1024);
    std::uint64_t total_msgs = 0;

    std::ifstream file(path);
    while (true) {
        file.read(buffer.data(), buffer.size());
        std::uint64_t position {};
        std::uint64_t block_size = file.gcount();
        if (block_size == 0) {break;}
        while (position+2 <= block_size) {
            std::uint16_t length = (std::uint16_t(static_cast<std::uint8_t>(buffer[position])) << 8) // Convert to Big-endian
                     |  std::uint16_t(static_cast<std::uint8_t>(buffer[position+1]));
            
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

Order::Order(char side_param, std::uint64_t ref_param, std::uint64_t price_param, std::uint64_t shares_param, std::uint64_t time_param) {
        ref = ref_param;
        if (time_param <= 864e11) {timestamp = time_param;}
        if (shares_param != 0) {shares = shares_param;}
        price = price_param;
        if (side_param == 'B' or side_param == 'S') {side = side_param;}
    }

// add order: A, F
// order executed/ cancelled : E, C, X (all will have same effect on the book)
// order deleted: D
// order replaced: U
// matching stock ticker to stock locate: R
// these are all the orders relevant to a L3 LOB

std::uint64_t Book::get_all_orders_size() {
    return all_orders.size();
}

void Book::add_order(char side, std::uint64_t ref, std::uint64_t price, std::uint64_t shares, std::uint64_t timestamp) {
    Order add_order(side, ref, price, shares, timestamp);
    all_orders[ref] = add_order;
}

void Book::execute_order(std::uint64_t ref, std::uint64_t shares) {
    if (all_orders.contains(ref)) {
        all_orders[ref].shares -= shares;
        if (all_orders[ref].shares == 0) {
            all_orders.erase(ref);
        }
    }
    else {
        std::cout << "Could not execute " << ref << std::endl;
    }
}

void Book::delete_order(std::uint64_t ref) {
    if (all_orders.contains(ref)) {
        all_orders.erase(ref);
    }
    else {
        std::cout << "Could not delete" <<  ref << std::endl;
    }
}

void Book::replace_order(std::uint64_t original_order_ref, std::uint64_t new_order_ref, std::uint64_t shares, std::uint64_t price, std::uint64_t timestamp) {
    if (all_orders.contains(original_order_ref)) {
        char side = all_orders[original_order_ref].side;
        Order new_order(side, new_order_ref, price, shares, timestamp);
        all_orders.erase(original_order_ref);
        all_orders[new_order_ref] = new_order;
    }
    else {
        std::cout << "Could not replace " << original_order_ref << " with " << new_order_ref << std::endl;
    }
}

void Book::visualise_book(const int n) {
    std::map<std::uint64_t, std::vector<Order>> asks;
    std::map<std::uint64_t, std::vector<Order>, std::greater<>> bids;
    for (const auto& [ref, o] : all_orders) {
        if (o.side == 'B') {bids[o.price].push_back(o);}
        else {asks[o.price].push_back(o);}
    }
    std::vector<std::uint64_t> highest_bids, lowest_asks;
    for (auto& [price, _] : bids) {
        highest_bids.push_back(price);
    }
    for (auto& [price, _] : asks) {
        lowest_asks.push_back(price);
    }
    std::uint64_t spread = lowest_asks[0] - highest_bids[0];

    std::cout << "L3 Order Book" << std::endl;
    std::cout << "----------------------------------------------" << std::endl;
    std::cout << "EARLIEST --------------> LATEST (FIFO)" << std::endl;
    for (int i = 0; i < n; i++){
        std::cout << "ASK: $" << static_cast<double>(lowest_asks[n-i-1] / 10000.0) << " |";
        std::vector<Order> current_price = asks[lowest_asks[n-i-1]];
        std::sort(current_price.begin(), current_price.end(),
          [](const Order& a, const Order& b) { return a.timestamp < b.timestamp; });
        for (int j = 0; j < current_price.size(); j++) {
            std::cout << " REF: " << current_price[j].ref << " SHARES: " << current_price[j].shares << " |";
        }
        std::cout << "\n"; 
    }
    
    std::cout << "---------- SPREAD: $" << static_cast<double>(spread) / 10000.0 << " ----------" << std::endl;
    
    for (int i = 0; i < n; i++){
        std::cout << "BID: $" << static_cast<double>(highest_bids[i] / 10000.0) << " | ";
        std::vector<Order> current_price = bids[highest_bids[i]];
        std::sort(current_price.begin(), current_price.end(),
          [](const Order& a, const Order& b) { return a.timestamp < b.timestamp; });
        for (int j = 0; j < current_price.size(); j++) {
            std::cout << " REF: " << current_price[j].ref << " SHARES: " << current_price[j].shares << " |";
        }
        std::cout << "\n";     
    }    
}
