#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

constexpr char input_file[] = "input.txt";

constexpr char pattern[] = "roygbv";

std::string readInput() {
    const size_t size = std::filesystem::file_size(input_file);
    std::ifstream in(input_file);
    std::string ret;
    ret.resize(size);
    in.read(ret.data(), size);
    return ret;
}

uint64_t getDistance(const std::string& prog, const size_t idx,
                     const uint64_t dist) {
    if (idx == prog.size()) {
        return dist;
    }

    const auto& c = prog.at(idx);

    for (size_t i = dist + 1; i < dist + 20; ++i) {
        const size_t patIdx =
            i % (sizeof(pattern) - 1);  // -1 since there is '\0' at the end
        if (c == pattern[patIdx]) {
            return getDistance(prog, idx + 1, i);
        }
        if (i + 1 == dist + 20) {
            std::cout << std::format("ERROR idx: {} prog: {}", idx, c)
                      << std::endl;
        }
    }
    std::cout << "SHOULD NEVER REACH HERE" << std::endl;
    return 0;
}

std::string trim(std::string& str) {
    auto endIt =
        std::remove_if(std::begin(str), std::end(str), [](const char c) {
            constexpr bool remove{true};
            for (size_t i{}; i < sizeof(pattern) - 1; ++i) {
                if (c == pattern[i]) {
                    return !remove;
                }
            }
            return remove;
        });
    str.resize(std::distance(std::begin(str), endIt));
    return str;
}

int main(int argc, char* argv[]) {
    auto input = readInput();
    std::cout << std::format("Solution is: {}", getDistance(trim(input), 0, 0))
              << std::endl;

    return EXIT_SUCCESS;
}
