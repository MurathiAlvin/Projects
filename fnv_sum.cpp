#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

std::uint64_t fnv1a_64(std::istream& in) {
    constexpr std::uint64_t kOffsetBasis = 14695981039346656037ULL;
    constexpr std::uint64_t kPrime = 1099511628211ULL;

    std::uint64_t hash = kOffsetBasis;
    char buf[4096];
    while (in.read(buf, sizeof(buf)) || in.gcount() > 0) {
        std::streamsize n = in.gcount();
        for (std::streamsize i = 0; i < n; ++i) {
            hash ^= static_cast<unsigned char>(buf[i]);
            hash *= kPrime;
        }
    }
    return hash;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <filepath>\n";
        return 1;
    }

    std::ifstream file(argv[1], std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: cannot open '" << argv[1] << "'\n";
        return 1;
    }

    std::uint64_t digest = fnv1a_64(file);
    std::cout << std::hex << std::setfill('0') << std::setw(16) << digest
              << "  " << argv[1] << '\n';
    return 0;
}