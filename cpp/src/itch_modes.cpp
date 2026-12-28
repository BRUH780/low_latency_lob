#include "itch.hpp"
#include <string>
#include <vector>
#include <map>
#include <cstdint>
#include <fstream>
#include <algorithm>
#include <iostream>
#include <functional>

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
        if (shares != 0) {shares = shares_param;}
        price = price_param;
        if (side_param == 'B' or side_param == 'S') {side = side_param;}
    }

// add order: A, F
// order executed/ cancelled : E, C, X (all will have same effect on the book)
// order deleted: D
// order replaced: U
// matching stock ticker to stock locate: R
// these are all the orders relevant to a L3 LOB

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

std::unordered_map<std::uint64_t, Order> Book::get_all_orders() {return all_orders;}
