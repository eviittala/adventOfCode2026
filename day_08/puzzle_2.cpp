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

std::string getString(const std::string& seed, const size_t start, const size_t len) {
    std::string ret = seed;

    for (size_t step{}; (step + ret.size()) < (start + len); ++step) {
        std::cout << ret << std::endl;
        const size_t len_t = step + 1;
        std::vector<char> buf;
        std::reverse_copy(std::begin(ret), std::begin(ret) + len_t, std::back_inserter(buf));
        for (const char c : buf) {
            ret += c;
        }
        if ((step + 1 + ret.size()) >= (start + len)) {
            std::cout << "ERASING step: " << std::to_string(step) << std::endl;
            const size_t s_t = start - step - 1;
            try {
                ret.erase(0, s_t);
            } catch (const std::out_of_range& r) {
                std::cout << "Exception Second erase" << std::endl;
            }
            break;
        } else {
            ret.erase(0, 1);
        }
    }

    return ret;
}

std::string getPasswd(const std::string& seed, const size_t start, const size_t len) {
    const auto str = getString(seed, start, len);
    return str.substr(0, len);
}

int main(int argc, char* argv[]) {
    // const auto input = readInput();
    // std::cout << input;
    const auto passwd = getPasswd("gwqjhscr", 1591, 16);
    // const auto passwd = getPasswd("abcde", 60, 8);
    std::cout << std::format("Solution is {}", passwd) << std::endl;
    return EXIT_SUCCESS;
}
