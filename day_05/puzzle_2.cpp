#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <regex>
#include <set>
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

std::string trim(const std::string& str) {
    const size_t size = str.size();
    if (str.at(size - 1) == '\n')
        return str.substr(0, size - 1);
    return str;
}

std::vector<std::string> getButtons(const std::string& str) {
    std::istringstream is(str);
    std::vector<std::string> ret;

    for (std::string button; std::getline(is, button, ' ');) {
        ret.push_back(trim(button));
    }

    return ret;
}

uint64_t doButton(const uint64_t val, const std::string& b) {
    auto getFourDigit = [&val](const uint64_t newVal) {
        if (4 < std::to_string(newVal).size()) {
            return val;
        }
        return newVal;
    };
    std::smatch sm;
    if (std::regex_match(b, sm, std::regex(R"(\[(\d+)\])"))) {
        if (val == 0)
            return std::stoi(sm[1]);
        else {
            return getFourDigit(std::stoi(std::to_string(val) + sm[1].str()));
        }
    }
    if (std::regex_match(b, sm, std::regex(R"(\[\*(\d+)\])"))) {
        return getFourDigit(val * std::stoi(sm[1]));
    }
    if (std::regex_match(b, sm, std::regex(R"(\[\/(\d+)\])"))) {
        return val / std::stoi(sm[1]);
    }
    if (std::regex_match(b, sm, std::regex(R"(\[oct\])"))) {
        char buf[64];
        std::sprintf(&buf[0], "%lo", val);
        return getFourDigit(std::atoi(buf));
    }
    if (std::regex_match(b, sm, std::regex(R"(\[bksp\])"))) {
        return val / 10;
    }
    if (std::regex_match(b, sm, std::regex(R"(\[(\d+)->(\d+)\])"))) {
        const std::string v0 = sm[1];
        const std::string v1 = sm[2];
        std::string str = std::to_string(val);

        for (auto& c : str) {
            if (c == v0.at(0)) {
                c = v1.at(0);
            }
        }

        return getFourDigit(std::stoi(str));
    }
    std::cout << "ERROR: val: " << std::to_string(val) << " Button: " << b << std::endl;
    return 0;
}

std::set<uint64_t> getValues(const std::vector<std::string>& buttons) {
    std::set<uint64_t> ret;
    const size_t size = buttons.size();
    std::vector<std::string> temp;
    for (const auto& b : buttons) {
        for (size_t i{}; i < size; ++i) {
            temp.push_back(b);
        }
    }
    std::sort(std::begin(temp), std::end(temp));

    do {
        for (size_t i{1}; i < size; ++i) {
            uint64_t val{};
            for (size_t j{}; j < i; ++j) {
                val = doButton(val, temp.at(j));
                ret.insert(val);
            }
        }
    } while (std::next_permutation(std::begin(temp), std::end(temp)));

    return ret;
}

uint64_t getSum(const std::set<uint64_t>& set) {
    uint64_t ret{};

    for (const auto i : set) {
        ret += i;
    }

    return ret;
}

int main(int argc, char* argv[]) {
    const auto input = readInput();
    // std::cout << input;
    const auto buttons = getButtons(input);
    const auto values = getValues(buttons);
    std::cout << std::format("Solution is {}", getSum(values)) << std::endl;
    return EXIT_SUCCESS;
}
