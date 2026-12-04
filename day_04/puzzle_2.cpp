#include <filesystem>
#include <fstream>
#include <iostream>
#include <ranges>
#include <string>

constexpr char input_file[] = "input.txt";

constexpr char ins[] = "roygbv";

std::string readInput() {
    const size_t size = std::filesystem::file_size(input_file);
    std::ifstream in(input_file);
    std::string ret;
    ret.resize(size);
    in.read(ret.data(), size);
    return ret;
}

bool compare(const std::string &str1, const std::string &str2) {
    for (size_t i{}; i < str2.size(); ++i) {
        if (str1.at(i % str1.size()) != str2.at(i)) {
            return false;
        }
    }

    return true;
}

char getNextValid(const std::string &str, const size_t pos, const size_t size) {
    for (size_t i = pos; i < str.size(); i += size) {
        if (str.at(i) != '?')
            return str.at(i);
    }

    return ins[0];
}

bool fillQuestionMarks(std::string &str1, std::string &str2) {
    if (std::all_of(std::begin(str1), std::end(str1), [](const char c) { return c == '?'; }) and
        std::all_of(std::begin(str2), std::end(str2), [](const char c) { return c == '?'; })) {
        std::ranges::fill(str1, ins[0]);
        std::ranges::fill(str2, ins[0]);
        return true;
    }

    for (size_t i{}; i < std::max(str1.size(), str2.size()); ++i) {
        auto &s1 = str1.at(i % str1.size());
        auto &s2 = str2.at(i % str2.size());
        const auto s3 = getNextValid(str2, i, str1.size());
        if (s1 == '?' and s2 != '?') {
            s1 = s2;
        } else if (s1 != '?' and s2 == '?') {
            s2 = s1;
        } else if (s1 == '?' and s2 == '?') {
            s1 = s2 = s3;
        } else if (s1 == '?' and str2.size() < i) {
            s1 = ins[0];
        }
    }

    if (str1.find('?') != std::string::npos) {
        std::cout << "ERROR str1: " << str1 << std::endl;
    }
    if (str2.find('?') != std::string::npos) {
        std::cout << "ERROR str2: " << str2 << std::endl;
    }
    if (str1.find('?') != std::string::npos or str2.find('?') != std::string::npos) {
        return false;
    }
    return true;
}

uint64_t getInstructionSet(const std::string &str) {
    uint64_t ret{UINT64_MAX};

    for (size_t i{1}; i < str.size(); ++i) {
        auto sub1 = str.substr(0, i);
        auto sub2 = str.substr(i);
        // std::cout << sub1 << ", " << sub2 << std::endl;
        if (fillQuestionMarks(sub1, sub2)) {
            if (compare(sub1, sub2) and i < ret) {
                // std::cout << "res: " << std::to_string(i) << " sub1: " << sub1 << std::endl;
                ret = i;
            }
        }
    }

    if (ret == UINT64_MAX) {
        ret = str.size();
    }

    if (ret == UINT64_MAX) {
        std::cout << str << " ret: " << std::to_string(ret) << std::endl;
    }
    return ret;
}

uint64_t getShortestSequence(const std::string &str) {
    std::string newStr;
    std::istringstream is(str);

    for (std::string line; std::getline(is, line);) {
        newStr += line;
    }

    return getInstructionSet(newStr);
}

int main(int argc, char *argv[]) {
    const auto input = readInput();
    // std::cout << input;
    std::cout << std::format("Solution is {}", getShortestSequence(input)) << std::endl;

    return EXIT_SUCCESS;
}

// 8600
