#include "itch.hpp"
#include <string>
#include <iostream>
#include <cstdint>
#include <fstream>

const std::string input_path {"/home/zhixuan/projects/low_latency_lob/data/raw/itch_raw.bin"};
const std::string output_dir {"/home/zhixuan/projects/low_latency_lob/data/parsed/parsed.csv"};

int main(int argc, char **argv) {
    std::string mode = "book";
    if (argc == 2) {mode = argv[1];}
    if (mode != "book" && mode != "parse" && mode!= "count") {return 1;}

    if (mode == "count") {
        std::uint64_t msgs = count_total_messages(input_path);
        std::cout << "Total message in the Binary File: " << msgs << std::endl;
    }
    else if (mode == "book") {
        std::vector<unsigned char> buffer(4*1024*1024);
        std::ifstream file(input_path);
        Book order_book;
        Parser parser;
        while (true) {
            file.read(reinterpret_cast<char*>(buffer.data()), buffer.size());
            const unsigned char* p = buffer.data();
            std::uint64_t position {};
            std::uint64_t block_size = file.gcount();
            if (block_size == 0) {break;}
            while (position + 2 <= block_size) {
                std::uint16_t msg_len = parse_int(p, 2);
                if (position +2 + msg_len > block_size) {break;}
                else {
                    position += (2+msg_len);
                    p += 2;
                    char msg_type = *p;
                    p++;
                    if (msg_type == 'A') {
                        parser.add_a(p, order_book);
                        p += msg_len-1;
                    }
                    else if (msg_type == 'F') {
                        parser.add_f(p, order_book);
                        p += msg_len-1;
                    }
                    else if (msg_type == 'E') {
                        parser.execute_e(p, order_book);
                        p += msg_len-1;
                    }
                    else if (msg_type == 'C') {
                        parser.execute_c(p, order_book);
                        p += msg_len-1;
                    }
                    else if (msg_type == 'X') {
                        parser.cancel_x(p, order_book);
                        p += msg_len-1;
                    }
                    else if (msg_type == 'D') {
                        parser.delete_d(p, order_book);
                        p += msg_len-1;
                    }
                    else if (msg_type == 'U') {
                        parser.replace_u(p, order_book);
                        p += msg_len-1;
                    }
                    else {
                        p += msg_len-1;  // msg types that are unrelated to order book.
                    }
                    std::uint64_t count = parser.get_total_message_count();
                    if (count % 100000 == 0 && count != 0) {
                        std::cout << count << std::endl;
                    }
                }  
            }
            uint64_t leftover = block_size - position;
            if (leftover > 0) {
                file.clear();
                file.seekg(-static_cast<std::streamoff>(leftover), std::ios::cur);
            }
        }
    }
}


// add works, replace works, execute works, delete works
