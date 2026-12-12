#include <fstream>
#include <string>
#include <cstdint>
#include <iostream>
#include <map>
using namespace std;

int main(int argc, char* argv[]) {
    string path = "/home/zhixuan/projects/low_latency_lob/data/raw/itch_raw.bin";
    string mode = "count";
    if (argc == 3) {
        path = argv[1];
        mode = argv[2];
    }

    if (mode == "count") {
        unsigned char buffer[2];
        char type;
        uint64_t bytes_read = 0;
        map<char, uint64_t> count;

        int deletethis = 0;

        ifstream f(path, ios::binary);
        if (!f) {
            cout << "nvr read f" << endl;
            return 1;
        }
        while (true) {
            f.read(reinterpret_cast<char*>(buffer), 2);
            if (f.gcount() == 0) {break;}
            f.read(&type, 1);
            uint16_t len = (static_cast<uint16_t>(buffer[0]) << 8) | buffer[1];
            count[type]++;
            f.seekg(len-1, ios::cur);
            
            deletethis++;
            if (deletethis % 10000000 == 0) {cout << deletethis << endl;}

        }

    uint64_t total = 0;
    for (const auto& [key, value]: count) {
        cout << key << ": " << value << endl;
        total += value;
    }
    cout << total << endl;

    }
}