#pragma once
#include <string>
#include <cstdint>
#include <vector>
#include <unordered_map>

std::uint64_t count_total_messages(std::string path);

unsigned char parse_char(const unsigned char* msg);

std::string parse_alpha(const unsigned char* msg, std::uint8_t num_bytes);

std::uint64_t parse_int(const unsigned char* msg, std::uint8_t num_bytes);

struct Order {
public:
    std::uint64_t ref {};
    std::uint64_t price {};
    std::uint64_t shares {};
    std::uint64_t timestamp {};
    char side {};
    Order() = default;
    Order(char side_param, std::uint64_t ref_param, std::uint64_t price_param, std::uint64_t shares_param, std::uint64_t time_param);
};

class Book {
private:
    std::unordered_map<std::uint64_t, Order> all_orders;

public:
    void add_order(char side, std::uint64_t ref, std::uint64_t price, std::uint64_t shares, std::uint64_t timestamp);
    void execute_order(std::uint64_t ref, std::uint64_t shares);
    void delete_order(std::uint64_t ref);
    void replace_order(std::uint64_t original_order_ref, std::uint64_t new_order_ref, std::uint64_t shares, std::uint64_t price, std::uint64_t timestamp);
    void visualise_book(const int n);
    std::uint64_t get_all_orders_size();
};

class Parser {
private:
    std::uint64_t total_message_count {};
    std::string desired_stock_ticker;
    std::uint16_t desired_stock_locate {};
    std::uint64_t snapshot_time_ns {};

public:
    Parser(std::string ticker_param, std::string snapshot_param);
    void add_a(const unsigned char* msg, Book& order_book);
    void add_f(const unsigned char* msg, Book& order_book);
    void execute_e(const unsigned char* msg, Book& order_book);
    void execute_c(const unsigned char* msg, Book& order_book);
    void cancel_x(const unsigned char* msg, Book& order_book);
    void delete_d(const unsigned char* msg, Book& order_book);
    void replace_u(const unsigned char* msg, Book& order_book);
    void get_locate_r(const unsigned char*);
    std::uint64_t get_total_message_count();
    std::uint16_t get_stock_locate();
    std::uint64_t get_snapshot_time();
};
