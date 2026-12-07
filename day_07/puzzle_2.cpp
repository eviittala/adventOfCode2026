#include <filesystem>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>

constexpr char input_file[] = "input.txt";

std::string readInput() {
    const size_t size = std::filesystem::file_size(input_file);
    std::ifstream in(input_file);
    std::string ret;
    ret.resize(size);
    in.read(ret.data(), size);
    return ret;
}

std::map<std::string, std::string> makeMap(const std::string& str) {
    std::regex re(R"((\w+)\s(.*))");
    std::smatch sm;
    std::istringstream is(str);
    std::map<std::string, std::string> ret;

    for (std::string line; std::getline(is, line);) {
        if (std::regex_match(line, sm, re)) {
            ret[sm[1]] = sm[2];
        } else {
            std::cout << "ERROR: makeMap" << std::endl;
        }
    }

    return ret;
}

std::map<std::string, std::string> map_t;
const std::regex re0(R"(is at (\d+),(\d+))");
const std::regex re1(R"(is ([-+])(\d+),([-+])(\d+) from (\w+))");
const std::regex re2(R"(is between (\w+) and (\w+))");

std::pair<uint64_t, uint64_t> getCoordinates(const std::string& idx) {
    const std::string& inst = map_t.at(idx);
    std::smatch sm;

    if (std::regex_match(inst, sm, re0)) {
        return {std::stoi(sm[1]), std::stoi(sm[2])};
    } else if (std::regex_match(inst, sm, re1)) {
        const std::string inst_t = sm[5].str();
        const auto vals = getCoordinates(inst_t);
        const char sign_0 = sm[1].str().at(0);
        const uint64_t val_0 = std::stoi(sm[2]);
        const char sign_1 = sm[3].str().at(0);
        const uint64_t val_1 = std::stoi(sm[4]);
        uint64_t sum_0 = vals.first;
        if (sign_0 == '+') {
            sum_0 += val_0;
        } else {
            sum_0 -= val_0;
        }
        uint64_t sum_1 = vals.second;
        if (sign_1 == '+') {
            sum_1 += val_1;
        } else {
            sum_1 -= val_1;
        }
        return {sum_0, sum_1};
    } else if (std::regex_match(inst, sm, re2)) {
        const std::string inst_t_0 = sm[1].str();
        const std::string inst_t_1 = sm[2].str();
        const auto vals_0 = getCoordinates(inst_t_0);
        const auto vals_1 = getCoordinates(inst_t_1);
        const uint64_t between_x = std::min(vals_0.first, vals_1.first) +
                                   std::abs((int)vals_0.first - (int)vals_1.first) / 2;
        const uint64_t between_y = std::min(vals_0.second, vals_1.second) +
                                   std::abs((int)vals_0.second - (int)vals_1.second) / 2;
        return {between_x, between_y};
    } else {
        std::cout << "ERROR in getCoordinates for: " << idx << std::endl;
    }
    return {};
}

int main(int argc, char* argv[]) {
    const auto input = readInput();
    // std::cout << input;
    map_t = makeMap(input);
    const auto coords = getCoordinates("SHOVEL");
    std::cout << std::format("Solution is {},{}", coords.first, coords.second) << std::endl;
    return EXIT_SUCCESS;
}
