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

std::vector<std::string> makeVec(const std::string &str) {
    std::vector<std::string> ret;
    std::istringstream is(str);

    for (std::string line; std::getline(is, line);) {
        ret.push_back(line);
    }

    return ret;
}

size_t getSquares(const std::vector<std::string> &vec, const size_t x, const size_t y) {
    const size_t lineSize = vec.at(0).size();
    size_t squares{};

    for (size_t i = x + 1; i < lineSize; ++i) {
        if (vec.at(y).at(i) == '#') {
            const size_t planeSize = i - x;
            const size_t y_t = y + planeSize;
            if (y_t < vec.size() and vec.at(y_t).at(i) == '#' and vec.at(y_t).at(x) == '#') {
                ++squares;
            }
        }
    }

    return squares;
}

uint64_t countSquares(const std::vector<std::string> &vec) {
    const size_t lineSize = vec.at(0).size();
    uint64_t ret{};

    for (size_t y{}; y < vec.size(); ++y) {
        for (size_t x{}; x < lineSize; ++x) {
            if (vec.at(y).at(x) == '#') {
                ret += getSquares(vec, x, y);
            }
        }
    }

    return ret;
}

int main(int argc, char *argv[]) {
    const auto invec = makeVec(readInput());
    // std::cout << input;
    std::cout << std::format("Solution: {}", countSquares(invec)) << std::endl;

    return EXIT_SUCCESS;
}
