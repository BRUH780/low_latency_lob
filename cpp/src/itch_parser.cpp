#include "itch_parser.hpp"
#include <string>
#include <iostream>
#include <cstdint>

const std::string input_path {"/home/zhixuan/projects/low_latency_lob/data/raw/itch_raw.bin"};
const std::string output_dir {"/home/zhixuan/projects/low_latency_lob/data/raw/parsed.csv"};

int main(int argc, char **argv) {
    std::string mode = "book";
    if (argc == 2) {mode = argv[1];}
    if (mode != "book" && mode != "parse" && mode!= "count") {return 1;}

    if (mode == "count") {
        std::uint64_t msgs = count_total_messages(input_path);
        std::cout << "Total message in the Binary File: " << msgs << std::endl;
    }
    else if (mode == "book" or mode == "parse") {
        Book bk;
        bk.add_order('B', 54321, 152, 100, 100);
        bk.add_order('B', 598764321, 1523456, 100, 100);
        bk.delete_order(54321);

        Order b = bk.get_buy()[0];
        std::cout << "ref" << b.ref << std::endl;
        std::cout << "price" << b.price << std::endl;
        std::cout << "shares" << b.shares << std::endl;
        std::cout << "timestamp" << b.timestamp << std::endl;

 

    }
    std::cout << "DONE" << std::endl;
    return 0;
}
// add works, replace works, execute works, delete works
