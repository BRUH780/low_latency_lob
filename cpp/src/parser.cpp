#include "itch.hpp"
#include <iostream>
#include <cstdint>
#include <string>
#include <map>

unsigned char parse_char(const unsigned char* msg) {
    return *msg;
}

std::string parse_alpha(const unsigned char* msg, std::uint8_t num_bytes) {
    std::string field;
    for (int i = 0; i < num_bytes; i++) {
        field += msg[i];
    }
    field.erase(field.find_last_not_of(' ') + 1);
    return field;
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

Parser::Parser(std::string ticker_param, std::string snapshot_param) {
        if (snapshot_param.size() != 8) {std::cout << "Input time in HH:MM:SS format" << std::endl;}
        else {
        std::uint64_t hours   = (snapshot_param[0] - '0') * 10 + (snapshot_param[1] - '0');
        std::uint64_t minutes = (snapshot_param[3] - '0') * 10 + (snapshot_param[4] - '0');
        std::uint64_t seconds = (snapshot_param[6] - '0') * 10 + (snapshot_param[7] - '0');
        snapshot_time_ns = (hours * 3600ULL + minutes * 60ULL + seconds) * 1'000'000'000ULL;
        desired_stock_ticker = ticker_param;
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
    if (stock_locate == desired_stock_locate && timestamp <= snapshot_time_ns) {order_book.add_order(side, ref, price, shares, timestamp);}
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
    if (stock_locate == desired_stock_locate && timestamp <= snapshot_time_ns) {order_book.add_order(side, ref, price, shares, timestamp);}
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
    if (stock_locate == desired_stock_locate && timestamp <= snapshot_time_ns) {order_book.execute_order(ref, shares);}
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
    if (stock_locate == desired_stock_locate && timestamp <= snapshot_time_ns) {order_book.execute_order(ref, shares);}
    total_message_count++;
}

void Parser::cancel_x(const unsigned char* msg, Book& order_book) {
    char type = 'X';
    std::uint64_t stock_locate = parse_int(msg, 2);
    std::uint64_t tracking_number = parse_int(msg+2, 2);
    std::uint64_t timestamp = parse_int(msg+4, 6);
    std::uint64_t ref = parse_int(msg+10, 8);
    std::uint64_t shares = parse_int(msg+18, 4);
    if (stock_locate == desired_stock_locate && timestamp <= snapshot_time_ns) {order_book.execute_order(ref, shares);}
    total_message_count++;
}

void Parser::delete_d(const unsigned char* msg, Book& order_book) {
    char type = 'D';
    std::uint64_t stock_locate = parse_int(msg, 2);
    std::uint64_t tracking_number = parse_int(msg+2, 2);
    std::uint64_t timestamp = parse_int(msg+4, 6);
    std::uint64_t ref = parse_int(msg+10, 8);
    if (stock_locate == desired_stock_locate && timestamp <= snapshot_time_ns) {order_book.delete_order(ref);}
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
    if (stock_locate == desired_stock_locate && timestamp <= snapshot_time_ns) {order_book.replace_order(original_ref, new_ref, shares, price, timestamp);}
    total_message_count++;
}

void Parser::get_locate_r(const unsigned char* msg) {
    char type = 'R';
    std::uint16_t locate = parse_int(msg, 2);
    std::uint16_t tracking = parse_int(msg+2, 2);
    std::uint64_t timestamp = parse_int(msg+4, 6);
    std::string ticker = parse_alpha(msg+10, 8);
    if (ticker == desired_stock_ticker) {
        desired_stock_locate = locate;
    }
    char market_cat = parse_char(msg+18);
    char fin_status = parse_char(msg+19);
    std::uint32_t round_lot = parse_int(msg+20, 4);
    char round_only = parse_char(msg+24);
    char issue_class = parse_char(msg+25);
    std::string issue_subtype = parse_alpha(msg+26, 2);
    char authenticity = parse_char(msg+28);
    char short_sale = parse_char(msg+29);
    char ipo_flag = parse_char(msg+30);
    char luld_tier = parse_char(msg+31);
    char etp_flag = parse_char(msg+32);
    std::uint32_t etp_leverage = parse_int(msg+33, 4);
    char inverse = parse_char(msg+37);
}

std::uint64_t Parser::get_total_message_count() {
    return total_message_count;
}

std::uint16_t Parser::get_stock_locate() {
    return desired_stock_locate;
}

std::uint64_t Parser::get_snapshot_time() {
    return snapshot_time_ns;
}
