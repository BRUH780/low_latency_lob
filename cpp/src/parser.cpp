#include "itch.hpp"
#include <iostream>
#include <cstdint>

unsigned char parse_char(const char* msg) {
    return *msg;
}

std::uint64_t parse_int(const char* msg, std::uint8_t num_bytes) {
    if (num_bytes != 2 && num_bytes != 4 && num_bytes != 6 && num_bytes != 8) {
        return 0;
    }
    else {
        std::uint64_t field {};
        for (int i = 0; i < num_bytes; i++) {
            field = (field << 8) | msg[i];
        }
        return field;
    }
}

void Parser::add_a(const char* msg, Book& order_book) {
    char type = 'A';
    std::uint64_t stock_locate = parse_int(msg, 2);
    std::uint64_t tracking_number = parse_int(msg+2, 2);
    std::uint64_t timestamp = parse_int(msg+4, 6);
    std::uint64_t ref = parse_int(msg+10, 8);
    char side = parse_char(msg+18);
    std::uint64_t shares = parse_int(msg+19, 4);
    std::uint64_t stock = parse_int(msg+23, 8);
    std::uint64_t price = parse_int(msg+31, 4);
    order_book.add_order(side, ref, price, shares, timestamp);
    total_message_count++;
}

void Parser::execute_e(const char* msg, Book& order_book) {
    char type = 'E';
    std::uint64_t stock_locate = parse_int(msg, 2);
    std::uint64_t tracking_number = parse_int(msg+2, 2);
    std::uint64_t timestamp = parse_int(msg+4, 6);
    std::uint64_t ref = parse_int(msg+10, 8);
    std::uint64_t shares = parse_int(msg+18, 4);
    std::uint64_t match_number = parse_int(msg+22, 8);
    order_book.execute_order(ref, shares);
    total_message_count++;
}






std::uint64_t Parser::get_total_message_count() {
    return total_message_count;
}