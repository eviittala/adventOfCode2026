#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <regex>
#include <set>
#include <string>
#include <unordered_map>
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
    auto getFourDigit = [&val](const uint64_t newVal) -> uint64_t {
        if (9999 < newVal) {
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
            // return std::stoi(std::to_string(val) + sm[1].str());
        }
    }
    if (std::regex_match(b, sm, std::regex(R"(\[\*(\d+)\])"))) {
        return getFourDigit(val * std::stoi(sm[1]));
    }
    if (std::regex_match(b, sm, std::regex(R"(\[\/(\d+)\])"))) {
        return val / std::stoi(sm[1]);
    }
    if (std::regex_match(b, sm, std::regex(R"(\[oct\])"))) {
        char buf[7]{};
        std::sprintf(&buf[0], "%o", static_cast<uint32_t>(val));
        return getFourDigit(std::atoi(buf));
        // return std::atoi(buf);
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

        // return getFourDigit(std::stoi(str));
        return std::stoi(str);
    }
    std::cout << "ERROR: val: " << std::to_string(val) << " Button: " << b << std::endl;
    return 0;
}
std::set<uint64_t> vals;
std::vector<std::string> b_t;
std::map<std::pair<size_t, size_t>, bool> mem;

void getValues(uint64_t val, const size_t idx, const size_t size) {
    if (size == 3 /* b_t.size()*/ /*or (mem.contains({idx, size}) and mem[{idx, size}] == true)*/) {
        return;
    }
    //    if (mem.contains({idx, size}))
    //        return;

    const auto& b0 = b_t.at(idx);
    const uint64_t t_val = val;
    val = doButton(t_val, b0);
    vals.insert(val);

    for (size_t i{}; i < b_t.size(); ++i) {
        getValues(val, i, size + 1);
    }
    // mem[{idx, size}] = true;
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
    b_t = getButtons(input);
    for (const auto& b : b_t) {
        std::cout << b << std::endl;
    }
    // const auto values = getValues(buttons);
    for (size_t i{}; i < b_t.size(); ++i) {
        getValues(0, i, 0);
    }
    std::cout << std::format("Solution is {}", getSum(vals)) << std::endl;
    return EXIT_SUCCESS;
}

// 18375074
//  3278129
//  1530240
// 35332647
// 46305974
