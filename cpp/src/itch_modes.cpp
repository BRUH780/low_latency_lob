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
        shares = shares_param;
        price = price_param;
        if (side_param == 'B' or side_param == 'S') {side = side_param;}
    }

// add order: A, F
// order executed/ cancelled : E, C, X (all will have same effect on the book)
// order deleted: D
// order replaced: U
// these are all the orders relevant to a L3 LOB

void Book::add_order(char side, std::uint64_t ref, std::uint64_t price, std::uint64_t shares, std::uint64_t timestamp) {
    Order add_order(side, ref, price, shares, timestamp);
    if (add_order.side == 'B') {
        buy.push_back(add_order);
    }
    else if (add_order.side == 'S') {
        sell.push_back(add_order);
    }
    else {std::cout << "This should not appear (add_order)" << std::endl;}
}

void Book::execute_order(std::uint64_t ref, std::uint64_t shares) {
    auto it_b = std::ranges::find(buy, ref, &Order::ref);
    auto it_s = std::ranges::find(sell, ref, &Order::ref);
    if (it_b != buy.end()) {
        auto it = std::ranges::find(buy, ref, &Order::ref);   
        if (it != buy.end()) {          
            it->shares -= shares;
            if (it->shares == 0) {
                buy.erase(it);
            }
        }
    }
    else if (it_s != sell.end()) {
        auto it = std::ranges::find(sell, ref, &Order::ref);   
        if (it != sell.end()) {          
            it->shares -= shares;
            if (it->shares == 0) {
                sell.erase(it);
            }
        }
    }
    else {std::cout << "This should not appear (execute order) "<< ref << std::endl;}
}

void Book::delete_order(std::uint64_t ref) {
    auto it_b = std::ranges::find(buy, ref, &Order::ref);
    auto it_s = std::ranges::find(sell, ref, &Order::ref);
    if (it_b != buy.end()) {
        auto it = std::ranges::find(buy, ref, &Order::ref);
        if (it != buy.end()) {
            buy.erase(it);
        }
    }
    else if (it_s != sell.end()) {
        auto it = std::ranges::find(sell, ref, &Order::ref);
        if (it != sell.end()) {
            sell.erase(it);
        }
    }
    else {std::cout << "This should not appear (delete order) " << ref << std::endl;}
}

void Book::replace_order(std::uint64_t original_order_ref, std::uint64_t new_order_ref, std::uint64_t shares, std::uint64_t price, std::uint64_t timestamp) {
    auto it_b = std::ranges::find(buy, original_order_ref, &Order::ref);
    auto it_s = std::ranges::find(sell, original_order_ref, &Order::ref);
    if (it_b != buy.end()) {
        Order new_order('B', new_order_ref, price, shares, timestamp);
        buy.erase(it_b);
        buy.push_back(new_order);
    }
    else if (it_s != sell.end()) {
        Order new_order('S', new_order_ref, price, shares, timestamp);
        sell.erase(it_s);
        sell.push_back(new_order);
    }
    else {std::cout << "This should not appear (replace_order)" << std::endl;}
}

std::vector<Order> Book::get_buy() {return buy;}
std::vector<Order> Book::get_sell() {return sell;}