#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

struct Counts {
    std::size_t lines = 0;
    std::size_t words = 0;
    std::size_t bytes = 0;
};

Counts count_stream(std::istream& in) {
    Counts c;
    std::string line;
    while (std::getline(in, line)) {
        ++c.lines;
        c.bytes += line.size() + 1;
        bool in_word = false;
        for (unsigned char ch : line) {
            if (std::isspace(ch)) {
                in_word = false;
            } else if (!in_word) {
                in_word = true;
                ++c.words;
            }
        }
    }
    return c;
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        Counts c = count_stream(std::cin);
        std::cout << c.lines << " lines, " << c.words << " words, " << c.bytes << " bytes\n";
        return 0;
    }

    for (int i = 1; i < argc; ++i) {
        std::ifstream file(argv[i], std::ios::binary);
        if (!file.is_open()) {
            std::cerr << "Error: cannot open '" << argv[i] << "'\n";
            continue;
        }
        Counts c = count_stream(file);
        std::cout << argv[i] << ": " << c.lines << "L " << c.words << "W " << c.bytes << "B\n";
    }
    return 0;
}
