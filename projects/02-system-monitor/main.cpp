#include "bts/linux.hpp"
#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    try {
        if (argc > 2) {
            throw std::invalid_argument("Usage: system_monitor [pid]");
        }
        const std::string pid = argc == 2 ? std::to_string(bts::number(argv[1], 4194304)) : "self";
        std::ifstream in("/proc/" + pid + "/status");
        if (!in) {
            throw std::runtime_error("cannot read process status");
        }
        std::cout << "Process: " << pid << '\n';
        std::string line;
        bool threads = false;
        while (std::getline(in, line)) {
            if (line.starts_with("Name:") || line.starts_with("State:") ||
                line.starts_with("VmRSS:") || line.starts_with("Threads:") ||
                line.starts_with("voluntary_ctxt_switches:") ||
                line.starts_with("nonvoluntary_ctxt_switches:")) {
                std::cout << line << '\n';
                threads = threads || line.starts_with("Threads:");
            }
        }
        if (!threads) {
            throw std::runtime_error("incomplete process status");
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
