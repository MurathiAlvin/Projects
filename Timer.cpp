#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    using clock = std::chrono::steady_clock;
    auto start = clock::now();

    int exit_code = 0;
    if (argc > 1) {
        std::string cmd;
        for (int i = 1; i < argc; ++i) {
            if (i > 1) {
                cmd += ' ';
            }
            cmd += argv[i];
        }
        exit_code = std::system(cmd.c_str());
    } else {
        std::cout << "Press Enter to stop timer...\n";
        std::string dummy;
        std::getline(std::cin, dummy);
    }

    auto end = clock::now();
    double elapsed_ms = std::chrono::duration<double, std::milli>(end - start).count();

    std::cout << "Elapsed: " << std::fixed << std::setprecision(2) << elapsed_ms << " ms\n";
    return exit_code;
}