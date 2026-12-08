#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

constexpr char input_file[] = "input.txt";

std::string readInput() {
    const size_t size = std::filesystem::file_size(input_file);
    std::ifstream in(input_file);
    std::string ret;
    ret.resize(size);
    in.read(ret.data(), size);
    return ret;
}

std::string getString(const std::string& seed, const size_t len) {
    std::string ret = seed;

    for (size_t step{}; ret.size() < len; ++step) {
        const size_t len_t = step + (step + 1);
        std::vector<char> buf;
        std::reverse_copy(std::begin(ret) + step, std::begin(ret) + len_t, std::back_inserter(buf));
        for (const char c : buf) {
            ret += c;
        }
    }

    return ret;
}

std::string getPasswd(const std::string& seed, const size_t start, const size_t len) {
    const auto str = getString(seed, start + len);
    return str.substr(start - 1, len);
}

int main(int argc, char* argv[]) {
    // const auto input = readInput();
    // std::cout << input;
    const auto passwd = getPasswd("gwqjhscr", 1591, 16);
    std::cout << std::format("Solution is {}", passwd) << std::endl;
    return EXIT_SUCCESS;
}
