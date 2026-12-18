#include "itch_parser.hpp"
#include <string>
#include <vector>
#include <map>
#include <cstdint>
#include <fstream>


// count total messages in the day
std::uint64_t count_total_messages(std::string path) {
    std::vector<char> buffer(4*1024*1024);
    std::uint64_t total_msgs = 0;

    std::ifstream file(path);
    while (true) {
        file.read(buffer.data(), buffer.size());
        std::uint64_t position = 0;
        std::uint64_t block_size = file.gcount();
        if (block_size == 0) {break;}
        while (position+2 <= block_size) {
            std::uint16_t length = (std::uint64_t(static_cast<std::uint8_t>(buffer[position])) << 8) // Convert to Big-endian
                     |  std::uint64_t(static_cast<std::uint8_t>(buffer[position+1]));
            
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

// One struct for each type of order.
// 