#include "itch_parser.hpp"
#include <string>
#include <iostream>



int main() {
    std::string path = "/home/zhixuan/projects/low_latency_lob/data/raw/itch_raw.bin";
    std::string mode = "count";

    if (mode == "count") {
        int msgs = count_total_messages(path);
        std::cout << msgs << std::endl;
    }
    else if (mode == "parse") {
        return 0;
    }
    return 0;
}

