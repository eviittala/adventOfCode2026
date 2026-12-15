#include <filesystem>
#include <fstream>
#include <iostream>
#include <regex>
#include <set>
#include <string>
#include <unordered_map>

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

std::map<std::string, std::string> makeMap(const std::string& str) {
    std::regex re(R"((\w+)\s(.*))");
    std::smatch sm;
    std::istringstream is(str);
    std::map<std::string, std::string> ret;

    for (std::string line; std::getline(is, line);) {
        if (std::regex_match(line, sm, re)) {
            if (ret.contains(sm[1])) {
                ret[sm[1]] += std::string(":") + sm[2].str();
            } else {
                ret[sm[1]] = sm[2];
            }
        } else {
            std::cout << "ERROR: makeMap" << std::endl;
        }
    }

    return ret;
}

using Location = std::pair<int, int>;

Location getFrom(const int val0, const int val1, Location from) {
    return {from.first + val0, from.second + val1};
}

Location getBetween(const Location vals_0, const Location vals_1) {
    const auto [x_0, y_0] = vals_0;
    const auto [x_1, y_1] = vals_1;
    const uint64_t between_x = std::min(x_0, x_1) + std::abs((int)x_0 - (int)x_1) / 2;
    const uint64_t between_y = std::min(y_0, y_1) + std::abs((int)y_0 - (int)y_1) / 2;
    return {between_x, between_y};
}

Location getBetweenVal(const Location vals_0, const Location vals_1) {
    const auto [x_0, y_0] = vals_0;
    const auto [x_1, y_1] = vals_1;
    const int64_t diff_x = std::max(x_0, x_1) - std::min(x_0, x_1);
    const int64_t diff_y = std::max(y_0, y_1) - std::min(y_0, y_1);
    const int64_t between_x = x_0 < x_1 ? x_0 - diff_x : x_0 + diff_x;
    const int64_t between_y = y_0 < y_1 ? y_0 - diff_y : y_0 + diff_y;
    return {between_x, between_y};
}

std::map<std::string, std::string> map_t;
const std::regex re0(R"(is at (\d+),(\d+))");
const std::regex re1(R"(is ([-+])(\d+),([-+])(\d+) from (\w+))");
const std::regex re2(R"(is between (\w+) and (\w+))");
std::unordered_map<std::string, std::pair<uint64_t, uint64_t>> answers;
std::vector<std::vector<std::string>> betweens;
std::vector<std::vector<std::string>> offsets;

std::pair<uint64_t, uint64_t> getCoordinates2(const std::string& idToFind) {
    std::smatch sm;
    size_t prev{UINT64_MAX};

    while (not answers.contains(idToFind)) {
        if (prev == answers.size()) {
            std::cout << "JAMMED size: " << std::to_string(answers.size()) << std::endl;
            for (const auto& [str, pair] : answers) {
                std::cout << str << ": (" << pair.first << "," << pair.second << ")" << std::endl;
            }
            // std::cout << " -------------------------------------- " << std::endl;
            // for (const auto& [str0, str1] : map_t) {
            //     std::cout << str0 << ":" << str1 << std::endl;
            // }

            std::map<std::string, std::string> betweenMap;
            std::map<std::string, std::string> offsetMap;

            // for (const auto& [id, pair] : answers) {
            for (const auto& [str0, str1] : map_t) {
                std::istringstream is(str1);
                for (std::string line; std::getline(is, line, ':');) {
                    // if (id == str0 or line.find(id) != std::string::npos) {
                    //  std::cout << str0 << ":" << str1 << std::endl;
                    if (line.find("between") != std::string::npos) {
                        betweenMap[str0] = line;
                    } else {
                        offsetMap[str0] = line;
                    }
                    //}
                }
            }
            //}
            std::cout << " -------- Between FIND--------------- " << std::endl;
            for (const auto& [str0, str1] : betweenMap) {
                std::cout << str0 << ": " << str1 << std::endl;
            }
            std::cout << " --------FIND END--------------- " << std::endl;
            std::cout << " -------- offset FIND--------------- " << std::endl;
            for (const auto& [str0, str1] : offsetMap) {
                std::cout << str0 << ": " << str1 << std::endl;
            }
            std::cout << " --------FIND END--------------- " << std::endl;
            std::cout << " --------FIND LAST--------------- " << std::endl;
            // const std::regex re1(R"(is ([-+])(\d+),([-+])(\d+) from (\w+))");
            // const std::regex re2(R"(is between (\w+) and (\w+))");
            for (const auto& [b0, b1] : betweenMap) {
                if (std::regex_match(b1, sm, re2)) {
                    const std::string& s0 = b0;
                    const std::string& s1 = sm[1];
                    const std::string& s2 = sm[2];
                    for (const auto& [o0, o1] : offsetMap) {
                        if (std::regex_match(o1, sm, re1)) {
                            const std::string o2 = sm[5];
                            if (o0 == s0 or o0 == s1 or o0 == s2 or o2 == s0 or o2 == s1 or
                                o2 == s2) {
                                std::cout << "FOUND: " << o0 << ", " << o2 << std::endl;
                            }
                        }
                    }
                }
            }
            std::cout << " --------FIND END--------------- " << std::endl;

            return {};
        }
        prev = answers.size();
        std::set<std::string> del;
        for (const auto& [id_t, str_t] : map_t) {
            std::istringstream is(str_t);
            for (std::string line; std::getline(is, line, ':');) {
                // std::cout << "Line: " << line << std::endl;
                //  at
                if (std::regex_match(line, sm, re0)) {
                    if (not answers.contains(sm[1])) {
                        answers[id_t] = {std::stoi(sm[1]), std::stoi(sm[2])};
                        del.insert(id_t);
                    }
                    // from
                } else if (std::regex_match(line, sm, re1)) {
                    const std::string& s0 = id_t;
                    const std::string& s1 = sm[5];
                    //   std::cout << "from: " << s0 << ", " << s1 << ": " << answers.contains(s0)
                    //             << answers.contains(s1) << std::endl;
                    if (not answers.contains(s0) and answers.contains(s1)) {
                        const char sign_0 = sm[1].str().at(0);
                        const int val_0 = sign_0 == '-' ? -std::stoi(sm[2]) : std::stoi(sm[2]);
                        const char sign_1 = sm[3].str().at(0);
                        const int val_1 = sign_1 == '-' ? -std::stoi(sm[4]) : std::stoi(sm[4]);
                        answers[s0] = getFrom(val_0, val_1, answers[s1]);
                        del.insert(s0);
                    } else if (answers.contains(s0) and not answers.contains(s1)) {
                        const char sign_0 = sm[1].str().at(0);
                        const int val_0 = sign_0 == '-' ? std::stoi(sm[2]) : -std::stoi(sm[2]);
                        const char sign_1 = sm[3].str().at(0);
                        const int val_1 = sign_1 == '-' ? std::stoi(sm[4]) : -std::stoi(sm[4]);
                        answers[s1] = getFrom(val_0, val_1, answers[s0]);
                        del.insert(s1);
                    }

                    // between
                } else if (std::regex_match(line, sm, re2)) {
                    const std::string& s0 = id_t;
                    const std::string& s1 = sm[1];
                    const std::string& s2 = sm[2];
                    if (not answers.contains(s0) and answers.contains(s1) and
                        answers.contains(s2)) {
                        answers[s0] = getBetween(answers.at(s1), answers.at(s2));
                        del.insert(s0);
                        // std::cout << std::format("Between: ({},{}) : ({},{}) - ({},{})",
                        //                          answers.at(s0).first, answers.at(s0).second,
                        //                          answers.at(s1).first, answers.at(s1).second,
                        //                          answers.at(s2).first, answers.at(s2).second)
                        //           << std::endl;
                    }
                    if (answers.contains(s0) and not answers.contains(s1) and
                        answers.contains(s2)) {
                        answers[s1] = getBetweenVal(answers.at(s0), answers.at(s2));
                        del.insert(s1);
                        // std::cout << std::format("Between: ({},{}) : ({},{}) - ({},{})",
                        //                          answers.at(s1).first, answers.at(s1).second,
                        //                          answers.at(s0).first, answers.at(s0).second,
                        //                          answers.at(s2).first, answers.at(s2).second)
                        //           << std::endl;
                    }
                    if (answers.contains(s0) and answers.contains(s1) and
                        not answers.contains(s2)) {
                        answers[s2] = getBetweenVal(answers.at(s0), answers.at(s1));
                        del.insert(s2);
                        // std::cout << std::format("Between: ({},{}) : ({},{}) - ({},{})",
                        //                          answers.at(s2).first, answers.at(s2).second,
                        //                          answers.at(s0).first, answers.at(s0).second,
                        //                          answers.at(s1).first, answers.at(s1).second)
                        //           << std::endl;
                    }
                } else {
                    std::cout << "ERROR in getCoordinates for: " << id_t << std::endl;
                }
            }
        }
        for (const auto& d : del) {
            map_t.erase(d);
        }
    }
    return answers.at(idToFind);
}

void makeBetweens() {
    // std::map<std::string, std::string> map_t;
    // const std::regex re0(R"(is at (\d+),(\d+))");
    // const std::regex re1(R"(is ([-+])(\d+),([-+])(\d+) from (\w+))");
    // const std::regex re2(R"(is between (\w+) and (\w+))");
    // std::unordered_map<std::string, std::pair<uint64_t, uint64_t>> answers;
    // std::map<std::ng, std::pair<std::string, std::string>> betweens;
    std::smatch sm;
    for (const auto& [str0, str1] : map_t) {
        std::istringstream is(str1);
        for (std::string line; std::getline(is, line, ':');) {
            if (std::regex_match(line, sm, re2)) {
                const std::string s0 = str0;
                const std::string s1 = sm[1];
                const std::string s2 = sm[2];
                betweens.push_back({s0, s1, s2});
            }
        }
    }
}

const std::regex reAt(R"(\w+ is at (\d+),(\d+))");
const std::regex reFrom(R"((\w+) is ([-+])(\d+),([-+])(\d+) from (\w+))");
const std::regex reBetween(R"((\w+) is between (\w+) and (\w+))");

std::string findSimilar0(const std::vector<std::string>& vec, const std::string& str_0,
                         const std::string& str_1, const std::string& str_2) {
    std::smatch sm;
    // const std::regex pat_0("\\b" + str_0 + "\\b");
    // const std::regex pat_1("\\b" + str_1 + "\\b");
    // const std::regex pat_2("\\b" + str_2 + "\\b");
    for (const auto& line : vec) {
        if (std::regex_match(line, sm, reBetween)) {
            if (sm[1] != str_0 and
                ((sm[2] == str_1 and sm[3] == str_2) or (sm[2] == str_2 and sm[3] == str_1))) {
                return sm[1];
            }
        }
    }
    return {};
}

std::string findSimilar1(const std::vector<std::string>& vec, const std::string& str_0,
                         const std::string& str_1, const std::string& str_2) {
    std::smatch sm;
    // const std::regex pat_0("\\b" + str_0 + "\\b");
    // const std::regex pat_1("\\b" + str_1 + "\\b");
    // const std::regex pat_2("\\b" + str_2 + "\\b");
    for (const auto& line : vec) {
        if (std::regex_match(line, sm, reBetween)) {
            if (sm[1] == str_0 and sm[2] != str_1 and sm[3] == str_2) {
                return sm[2];
            }
            if (sm[1] == str_0 and sm[2] == str_2 and sm[3] != str_1) {
                return sm[3];
            }
        }
    }
    return {};
}

std::string findSimilar2(const std::vector<std::string>& vec, const std::string& str_0,
                         const std::string& str_1, const std::string& str_2) {
    std::smatch sm;
    // const std::regex pat_0("\\b" + str_0 + "\\b");
    // const std::regex pat_1("\\b" + str_1 + "\\b");
    // const std::regex pat_2("\\b" + str_2 + "\\b");
    for (const auto& line : vec) {
        if (std::regex_match(line, sm, reBetween)) {
            if (sm[1] == str_0 and sm[2] == str_1 and sm[3] != str_2) {
                return sm[3];
            }
            if (sm[1] == str_0 and sm[2] != str_2 and sm[3] == str_1) {
                return sm[2];
            }
        }
    }
    return {};
}

std::vector<std::string> getLines(const std::vector<std::string>& vec, const std::string& str,
                                  const std::vector<std::string>& noMatches) {
    std::vector<std::string> ret;

    for (const auto& line : vec) {
        // if (line.find(str) != std::string::npos) {
        const std::string pat = "\\b" + str + "\\b";
        if (std::regex_search(line, std::regex(pat))) {
            bool isAllowed = true;
            for (const auto& noMatch : noMatches) {
                const std::string noMatchPat = "\\b" + noMatch + "\\b";
                if (std::regex_search(line, std::regex(noMatchPat))) {
                    isAllowed = false;
                    break;
                }
            }
            if (isAllowed) {
                std::cout << line << std::endl;
                ret.push_back(line);
            }
        }
    }

    return ret;
}
std::map<std::string, Location> mem;

Location solver(const std::vector<std::string>& vec, const std::string str,
                std::vector<std::string> noMatches) {
    std::string noMatch;
    for (auto& noM : noMatches) {
        noMatch += noM + ":";
    }
    std::cout << std::format("---- Searching: {}, noMatches: {}", str, noMatch) << std::endl;

    if (mem.contains(str)) {
        std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str, mem.at(str).first,
                                 mem.at(str).second)
                  << std::endl;
        return mem.at(str);
    }

    const std::vector<std::string> lines = getLines(vec, str, noMatches);
    std::smatch sm;

    for (const auto& line : lines) {
        if (std::regex_match(line, sm, reAt)) {
            const auto res = std::make_pair<int, int>(std::stoi(sm[1]), std::stoi(sm[2]));
            mem[str] = res;
            return res;
        }
        if (std::regex_match(line, sm, reFrom)) {
            const std::string str0 = sm[1];
            const std::string str1 = sm[6];
            if (str0 == str) {
                auto noMatches1 = noMatches;
                noMatches1.push_back(str0);
                const auto [coord1x, coord1y] = solver(vec, str1, noMatches1);
                if (coord1x != 0 and coord1y != 0) {
                    const char sign_0 = sm[2].str().at(0);
                    const int delta_x = sign_0 == '-' ? -std::stoi(sm[3]) : std::stoi(sm[3]);
                    const char sign_1 = sm[4].str().at(0);
                    const int delta_y = sign_1 == '-' ? -std::stoi(sm[5]) : std::stoi(sm[5]);
                    const Location loc{coord1x + delta_x, coord1y + delta_y};
                    std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str, loc.first,
                                             loc.second)
                              << std::endl;
                    mem[str0] = loc;
                    return loc;
                }
            }
            if (str1 == str) {
                auto noMatches1 = noMatches;
                noMatches1.push_back(str1);
                const auto [coord0x, coord0y] = solver(vec, str0, noMatches1);
                if (coord0x != 0 and coord0y != 0) {
                    const char sign_0 = sm[2].str().at(0);
                    const int delta_x = sign_0 == '-' ? std::stoi(sm[3]) : -std::stoi(sm[3]);
                    const char sign_1 = sm[4].str().at(0);
                    const int delta_y = sign_1 == '-' ? std::stoi(sm[5]) : -std::stoi(sm[5]);
                    const Location loc{coord0x + delta_x, coord0y + delta_y};
                    std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str, loc.first,
                                             loc.second)
                              << std::endl;
                    mem[str1] = loc;
                    return loc;
                }
            }
        }
        if (std::regex_match(line, sm, reBetween)) {
            const std::string str0 = sm[1];
            const std::string str1 = sm[2];
            const std::string str2 = sm[3];
            if (str0 == str) {
                auto noMatches1 = noMatches;
                auto noMatches2 = noMatches;
                noMatches1.push_back(str0);
                noMatches1.push_back(str2);
                noMatches2.push_back(str0);
                noMatches2.push_back(str1);
                const auto [coord1x, coord1y] = solver(vec, str1, noMatches1);
                const auto [coord2x, coord2y] = solver(vec, str2, noMatches2);
                if (coord1x != 0 and coord1y != 0 and coord2x != 0 and coord2y != 0) {
                    const auto [coordX, coordY] =
                        getBetween({coord1x, coord1y}, {coord2x, coord2y});
                    if (coordX != 0 and coordY != 0) {
                        std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str, coordX,
                                                 coordY)
                                  << std::endl;
                        mem[str] = {coordX, coordY};
                        return {coordX, coordY};
                    }
                } else {
                    const std::string similar = findSimilar0(vec, str0, str1, str2);
                    if (not similar.empty()) {
                        std::cout << std::format("Similar0: {} found for: {}", similar, str0)
                                  << std::endl;
                        auto noMatches1 = noMatches;
                        noMatches1.push_back(str0);
                        noMatches1.push_back(str1);
                        noMatches1.push_back(str2);
                        const auto [coordx, coordy] = solver(vec, similar, noMatches1);
                        if (coordx != 0 and coordy != 0) {
                            std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str,
                                                     coordx, coordy)
                                      << std::endl;
                            mem[similar] = {coordx, coordy};
                            return {coordx, coordy};
                        }
                    }
                }
            }
            if (str1 == str) {
                auto noMatches1 = noMatches;
                auto noMatches2 = noMatches;
                noMatches1.push_back(str1);
                noMatches1.push_back(str2);
                noMatches2.push_back(str0);
                noMatches2.push_back(str1);
                const auto [coord0x, coord0y] = solver(vec, str0, noMatches1);
                const auto [coord2x, coord2y] = solver(vec, str2, noMatches2);
                if (coord0x != 0 and coord0y != 0 and coord2x != 0 and coord2y != 0) {
                    const auto [coordX, coordY] =
                        getBetweenVal({coord0x, coord0y}, {coord2x, coord2y});
                    if (coordX != 0 and coordY != 0) {
                        std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str, coordX,
                                                 coordY)
                                  << std::endl;
                        mem[str] = {coordX, coordY};
                        return {coordX, coordY};
                    }

                } else {
                    const std::string similar = findSimilar1(vec, str0, str1, str2);
                    if (not similar.empty()) {
                        std::cout << std::format("Similar1: {} found for: {}", similar, str1)
                                  << std::endl;
                        auto noMatches1 = noMatches;
                        noMatches1.push_back(str0);
                        noMatches1.push_back(str1);
                        noMatches1.push_back(str2);
                        const auto [coordx, coordy] = solver(vec, similar, noMatches1);
                        if (coordx != 0 and coordy != 0) {
                            std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str,
                                                     coordx, coordy)
                                      << std::endl;
                            mem[similar] = {coordx, coordy};
                            return {coordx, coordy};
                        }
                    }
                }
            }
            if (str2 == str) {
                auto noMatches1 = noMatches;
                auto noMatches2 = noMatches;
                noMatches1.push_back(str1);
                noMatches1.push_back(str2);
                noMatches2.push_back(str0);
                noMatches2.push_back(str2);
                const auto [coord0x, coord0y] = solver(vec, str0, noMatches1);
                const auto [coord2x, coord2y] = solver(vec, str1, noMatches2);
                if (coord0x != 0 and coord0y != 0 and coord2x != 0 and coord2y != 0) {
                    const auto [coordX, coordY] =
                        getBetweenVal({coord0x, coord0y}, {coord2x, coord2y});
                    if (coordX != 0 and coordY != 0) {
                        mem[str] = {coordX, coordY};
                        return {coordX, coordY};
                    }
                } else {
                    const std::string similar = findSimilar2(vec, str0, str1, str2);
                    if (not similar.empty()) {
                        std::cout << std::format("Similar2: {} found for: {}", similar, str2)
                                  << std::endl;
                        auto noMatches1 = noMatches;
                        noMatches1.push_back(str0);
                        noMatches1.push_back(str1);
                        noMatches1.push_back(str2);
                        const auto [coordx, coordy] = solver(vec, similar, noMatches1);
                        if (coordx != 0 and coordy != 0) {
                            std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str,
                                                     coordx, coordy)
                                      << std::endl;
                            mem[similar] = {coordx, coordy};
                            return {coordx, coordy};
                        }
                    }
                }
            }
        }
    }

    std::cout << "No matches found for: " << str << std::endl;
    return {0, 0};
}

int main(int argc, char* argv[]) {
    // Check this:
    // https://www.reddit.com/r/adventofcode/comments/1yez2i0/2026_day_7_part_2_why_your_solution_for_part_2/
    const auto input = readInput();
    auto vec = makeVec(input);
    // for (auto& v : vec) {
    //     std::cout << v << std::endl;
    // }
    // const auto [loc_x, loc_y] = getBetweenVal({8, 8}, {10, 10});
    // std::cout << std::format("GetBetween val ({}, {})", loc_x, loc_y) << std::endl;
    // const auto coords = solver(vec, "RP", {});
    // std::cout << std::format("--- solver RP: ({}, {})", coords.first, coords.second) <<
    // std::endl;
    // const auto coords = solver(vec, "X", {});
    // std::cout << std::format("--- solver X: ({}, {})", coords.first, coords.second) << std::endl;
    // const auto coords2 = solver(vec, "NSFD"); std::cout << std::format("--- solver
    //  NSFD: ({}, {})", coords2.first, coords2.second)
    //            << std::endl;
    //   TODO Eero: solve values
    //   and then make solver - good luck

    // std::cout << input;
    // map_t = makeMap(input);
    // makeBetweens();
    // const auto coords = getCoordinates2("SHOVEL");
    // const auto coords = getCoordinates2("X");
    const auto coords = solver(vec, "X", {});
    std::cout << std::format("Solution is {},{}", coords.first, coords.second) << std::endl;
    return EXIT_SUCCESS;
}

// 1739,1510  // Not right anwer
// -19,129
