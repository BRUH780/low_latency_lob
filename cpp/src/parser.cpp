#include "itch.hpp"
#include <iostream>
#include <cstdint>

unsigned char parse_char(const unsigned char* msg) {
    return *msg;
}

std::uint64_t parse_int(const unsigned char* msg, std::uint8_t num_bytes) {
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

void Parser::add_a(const unsigned char* msg, Book& order_book) {
    char type = 'A';
    std::uint64_t stock_locate = parse_int(msg, 2);
    std::uint64_t tracking_number = parse_int(msg+2, 2);
    std::uint64_t timestamp = parse_int(msg+4, 6);
    std::uint64_t ref = parse_int(msg+10, 8);
    unsigned char side = parse_char(msg+18);
    std::uint64_t shares = parse_int(msg+19, 4);
    std::uint64_t stock = parse_int(msg+23, 8);
    std::uint64_t price = parse_int(msg+31, 4);
    order_book.add_order(side, ref, price, shares, timestamp);
    total_message_count++;
}

void Parser::add_f(const unsigned char* msg, Book& order_book) {
    char type = 'F';
    std::uint64_t stock_locate = parse_int(msg, 2);
    std::uint64_t tracking_number = parse_int(msg+2, 2);
    std::uint64_t timestamp = parse_int(msg+4, 6);
    std::uint64_t ref = parse_int(msg+10, 8);
    unsigned char side = parse_char(msg+18);
    std::uint64_t shares = parse_int(msg+19, 4);
    std::uint64_t stock = parse_int(msg+23, 8);
    std::uint64_t price = parse_int(msg+31, 4);
    std::uint64_t attribution = parse_int(msg+35, 4);
    order_book.add_order(side, ref, price, shares, timestamp);
    total_message_count++;
}

void Parser::execute_e(const unsigned char* msg, Book& order_book) {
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

void Parser::execute_c(const unsigned char* msg, Book& order_book) {
    char type = 'C';
    std::uint64_t stock_locate = parse_int(msg, 2);
    std::uint64_t tracking_number = parse_int(msg+2, 2);
    std::uint64_t timestamp = parse_int(msg+4, 6);
    std::uint64_t ref = parse_int(msg+10, 8);
    std::uint64_t shares = parse_int(msg+18, 4);
    std::uint64_t match_number = parse_int(msg+22, 8);
    unsigned char printable = parse_char(msg+30);
    std::uint64_t execution_price = parse_int(msg+31, 4);
    order_book.execute_order(ref, shares);
    total_message_count++;
}

void Parser::cancel_x(const unsigned char* msg, Book& order_book) {
    char type = 'X';
    std::uint64_t stock_locate = parse_int(msg, 2);
    std::uint64_t tracking_number = parse_int(msg+2, 2);
    std::uint64_t timestamp = parse_int(msg+4, 6);
    std::uint64_t ref = parse_int(msg+10, 8);
    std::uint64_t shares = parse_int(msg+18, 4);
    order_book.execute_order(ref, shares);
    total_message_count++;
}

void Parser::delete_d(const unsigned char* msg, Book& order_book) {
    char type = 'D';
    std::uint64_t stock_locate = parse_int(msg, 2);
    std::uint64_t tracking_number = parse_int(msg+2, 2);
    std::uint64_t timestamp = parse_int(msg+4, 6);
    std::uint64_t ref = parse_int(msg+10, 8);
    order_book.delete_order(ref);
    total_message_count++;
}

void Parser::replace_u(const unsigned char* msg, Book& order_book) {
    char type = 'U';
    std::uint64_t stock_locate = parse_int(msg, 2);
    std::uint64_t tracking_number = parse_int(msg+2, 2);
    std::uint64_t timestamp = parse_int(msg+4, 6);
    std::uint64_t original_ref = parse_int(msg+10, 8);
    std::uint64_t new_ref = parse_int(msg+18, 8);
    std::uint64_t shares = parse_int(msg+26, 4);
    std::uint64_t price = parse_int(msg+30, 4);
    order_book.replace_order(original_ref, new_ref, shares, price, timestamp);
    total_message_count++;
}

std::uint64_t Parser::get_total_message_count() {
    return total_message_count;
}
