#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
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

std::vector<std::string> makeVec(const std::string& str) {
    std::istringstream is(str);
    std::vector<std::string> ret;

    for (std::string line; std::getline(is, line);) {
        ret.push_back(line);
    }

    return ret;
}

uint64_t getTime(const std::vector<std::string>& grid) {
    uint64_t res{};
    const std::map<char, uint64_t> shapes{{'|', 2}, {'-', 3},  {'F', 5},
                                          {'7', 7}, {'L', 11}, {'J', 13}};
    for (size_t y{}; y < grid.size(); ++y) {
        for (size_t x{}; x < grid.at(0).size(); ++x) {
            const uint64_t fac = 1 + y + x * 1000;
            const auto c = grid.at(y).at(x);
            if (shapes.contains(c)) {
                res += shapes.at(c) * fac;
            }
        }
    }

    return res;
}

int main(int argc, char* argv[]) {
    const auto input = readInput();
    // std::cout << input;
    const auto grid = makeVec(input);

    for (const auto& line : grid) {
        std::cout << line << std::endl;
    }

    std::cout << std::format("Solutions is {}", getTime(grid)) << std::endl;
    return EXIT_SUCCESS;
}
