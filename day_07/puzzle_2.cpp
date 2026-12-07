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

std::pair<uint64_t, uint64_t> getFrom(const int val0, const int val1,
                                      const std::pair<uint64_t, uint64_t> from) {
    return {from.first + val0, from.second + val1};
}

std::pair<uint64_t, uint64_t> getBetween(const std::pair<uint64_t, uint64_t> vals_0,
                                         const std::pair<uint64_t, uint64_t> vals_1) {
    const uint64_t between_x =
        std::min(vals_0.first, vals_1.first) + std::abs((int)vals_0.first - (int)vals_1.first) / 2;
    const uint64_t between_y = std::min(vals_0.second, vals_1.second) +
                               std::abs((int)vals_0.second - (int)vals_1.second) / 2;
    return {between_x, between_y};
}
std::pair<uint64_t, uint64_t> getBetweenVal(const std::pair<uint64_t, uint64_t> vals_0,
                                            const std::pair<uint64_t, uint64_t> vals_1) {
    const uint64_t diff_x =
        std::max(vals_0.first, vals_1.first) - std::min(vals_0.first, vals_1.first);
    const uint64_t diff_y =
        std::max(vals_0.second, vals_1.second) - std::min(vals_0.second, vals_1.second);
    const uint64_t between_x =
        vals_0.first < vals_1.first ? vals_0.first - diff_x : vals_0.first + diff_x;
    const uint64_t between_y =
        vals_0.second < vals_1.second ? vals_0.second - diff_y : vals_0.second + diff_y;
    return {between_x, between_y};
}

std::map<std::string, std::string> map_t;
const std::regex re0(R"(is at (\d+),(\d+))");
const std::regex re1(R"(is ([-+])(\d+),([-+])(\d+) from (\w+))");
const std::regex re2(R"(is between (\w+) and (\w+))");

std::pair<uint64_t, uint64_t> getCoordinates(const std::string& idx) {
    std::smatch sm;
    try {
        const std::string& inst = map_t.at(idx);

        if (std::regex_match(inst, sm, re0)) {
            return {std::stoi(sm[1]), std::stoi(sm[2])};
        } else if (std::regex_match(inst, sm, re1)) {
            const std::string inst_t = sm[5].str();
            const char sign_0 = sm[1].str().at(0);
            const int val_0 = sign_0 == '-' ? -std::stoi(sm[2]) : std::stoi(sm[2]);
            const char sign_1 = sm[3].str().at(0);
            const int val_1 = sign_1 == '-' ? -std::stoi(sm[4]) : std::stoi(sm[4]);
            return getFrom(val_0, val_1, getCoordinates(inst_t));
        } else if (std::regex_match(inst, sm, re2)) {
            const std::string inst_t_0 = sm[1].str();
            const std::string inst_t_1 = sm[2].str();
            return getBetween(getCoordinates(inst_t_0), getCoordinates(inst_t_1));
        } else {
            std::cout << "ERROR in getCoordinates for: " << idx << std::endl;
        }
    } catch (const std::out_of_range& e) {
        std::cout << "Exception in getCoordinates: " << idx << ": " << e.what() << std::endl;
        for (const auto& [id_t, str_t] : map_t) {
            // if (id_t == nextId) {
            //     idx = id_t;
            //     break;
            // }

            if (std::regex_match(str_t, sm, re1)) {
                const std::string str0 = sm[5].str();
                const std::string str1 = idx;
                std::cout << "TRYING: " << id_t << ", " << str0 << ", " << str1 << std::endl;
                if (str0 == str1) {
                    // if (std::regex_match(str_t, sm, re1)) {
                    //     if (auto it = sm[5].str().find('X'); it != std::string::npos) {
                    std::cout << "FOUND: " << str0 << ", " << str1 << std::endl;
                    //     }
                    //  const auto toVals = getCoordinates(id_t);
                    const std::string inst_t = sm[5].str();
                    const char sign_0 = sm[1].str().at(0);
                    const int val_0 = sign_0 == '-' ? std::stoi(sm[2]) : -std::stoi(sm[2]);
                    const char sign_1 = sm[3].str().at(0);
                    const int val_1 = sign_1 == '-' ? std::stoi(sm[4]) : -std::stoi(sm[4]);
                    return getFrom(val_0, val_1, getCoordinates(id_t));
                }
            }
            if (std::regex_match(str_t, sm, re2) and (sm[1].str() == idx or sm[2].str() == idx)) {
                const std::string inst_t_0 = sm[1].str() == idx ? sm[2].str() : sm[1].str();
                // const std::string inst_t_1 = sm[2].str();
                return getBetweenVal(getCoordinates(id_t), getCoordinates(inst_t_0));
            }

            // std::cout << "Should not reach here: " << idx << std::endl;
        }
    }
    return {};
}

std::pair<uint64_t, uint64_t> getCoordinates2(const std::string& nextId) {
    std::smatch sm;
    std::string idx;

    for (const auto& [id_t, str_t] : map_t) {
        if (id_t == nextId) {
            idx = id_t;
            break;
        }
        if (std::regex_match(str_t, sm, re1) and sm[5].str() == nextId) {
            idx = id_t;
            break;
        }
        if (std::regex_match(str_t, sm, re2) and (sm[1].str() == nextId or sm[2].str() == nextId)) {
            idx = id_t;
            break;
        }
    }

    try {
        const std::string& inst = map_t.at(idx);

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
    } catch (const std::out_of_range& e) {
        std::cout << "Exception in getCoordinates: " << idx << ": " << e.what() << std::endl;
    }
    return {};
}

int main(int argc, char* argv[]) {
    const auto input = readInput();
    // std::cout << input;
    map_t = makeMap(input);
    const auto coords = getCoordinates("X");
    std::cout << std::format("Solution is {},{}", coords.first, coords.second) << std::endl;
    return EXIT_SUCCESS;
}
