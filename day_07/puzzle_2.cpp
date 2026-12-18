#include <cassert>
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

using Location = std::pair<int64_t, int64_t>;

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

const std::regex reAt(R"(\w+ is at (\d+),(\d+))");
const std::regex reFrom(R"((\w+) is ([-+])(\d+),([-+])(\d+) from (\w+))");
const std::regex reBetween(R"((\w+) is between (\w+) and (\w+))");

std::string findSimilar0(const std::vector<std::string>& vec, const std::string& str_0,
                         const std::string& str_1, const std::string& str_2) {
    std::smatch sm;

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

bool isValid(const Location& loc) { return loc.first != INT64_MAX and loc.second != INT64_MAX; }

Location addTo(const Location& from, const Location& delta) {
    Location res;
    res.first = from.first + delta.first;
    res.second = from.second + delta.second;
    return res;
}

Location getDiff(const std::string& str) {
    std::smatch sm;
    const std::regex re(R"(([-+])(\d+),([-+])(\d+))");

    if (std::regex_search(str, sm, re)) {
        return {std::stoi(sm[1].str() + sm[2].str()), std::stoi(sm[3].str() + sm[4].str())};
    }

    std::cout << "Error in getDiff" << std::endl;
    return {};
}

Location getDiff(const std::vector<std::string>& vec, const std::string start,
                 const std::string& end, const Location diff = {INT64_MAX, INT64_MAX},
                 std::set<size_t> visited = {}) {
    std::smatch sm;

    for (const auto& line : vec) {
        if (size_t i{}; std::regex_match(line, sm, reFrom)) {
            const std::string str0 = sm[1];
            const std::string str1 = sm[6];
            if (str0 == end or str1 == end)
                return diff;

            if (visited.insert(i++).second) {
                if (str0 == start) {
                    const char sign_0 = sm[2].str().at(0);
                    const int delta_x = sign_0 == '-' ? -std::stoi(sm[3]) : std::stoi(sm[3]);
                    const char sign_1 = sm[4].str().at(0);
                    const int delta_y = sign_1 == '-' ? -std::stoi(sm[5]) : std::stoi(sm[5]);
                    const Location newDiff = addTo(diff, {delta_x, delta_y});
                    const auto res = getDiff(vec, str1, end, newDiff, visited);
                    if (isValid(res)) {
                        return res;
                    }
                } else if (str1 == start) {
                    const char sign_0 = sm[2].str().at(0);
                    const int delta_x = sign_0 == '-' ? std::stoi(sm[3]) : -std::stoi(sm[3]);
                    const char sign_1 = sm[4].str().at(0);
                    const int delta_y = sign_1 == '-' ? std::stoi(sm[5]) : -std::stoi(sm[5]);
                    const Location newDiff = addTo(diff, {delta_x, delta_y});
                    const auto res = getDiff(vec, str0, end, newDiff, visited);
                    if (isValid(res)) {
                        return res;
                    }
                }
            }
        }
    }
    return {INT64_MAX, INT64_MAX};
}

std::vector<std::string> getLines(const std::vector<std::string>& vec, const std::string& str,
                                  const std::vector<std::string>& noMatches) {
    std::vector<std::string> ret;

    std::cout << std::format("---- Operation lines start ({}) ---- ", str) << std::endl;
    for (size_t i{}; const auto& line : vec) {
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
                std::cout << std::to_string(++i) << ". " << line << std::endl;
                ret.push_back(line);
            }
        }
    }
    std::cout << std::format("---- Operation lines end ---- ") << std::endl;

    return ret;
}

std::map<std::string, Location> mem;

void printMem() {
    std::cout << std::format("---- mem start ({}) ---- ", mem.size()) << std::endl;
    for (const auto& [str, loc] : mem) {
        std::cout << std::format("{} -> ({},{})", str, loc.first, loc.second) << std::endl;
    }
    std::cout << std::format("---- mem end ---- ") << std::endl;
}

bool sortFunction(const std::string& str0, const std::string& str1) {
    const bool isAt0 = str0.find("at") != std::string::npos;
    const bool isAt1 = str1.find("at") != std::string::npos;
    const bool isFrom0 = str0.find("from") != std::string::npos;
    const bool isFrom1 = str1.find("from") != std::string::npos;
    if (isAt0) {
        return true;
    } else if (isAt1) {
        return false;
    } else if (isFrom0) {
        return true;
    } else if (isFrom1) {
        return false;
    }
    return true;
}

void printNoMatchesFound(const std::vector<std::string>& vec, const std::string& str) {

    // const std::regex reAt(R"(\w+ is at (\d+),(\d+))");
    // const std::regex reFrom(R"((\w+) is ([-+])(\d+),([-+])(\d+) from (\w+))");
    // const std::regex reBetween(R"((\w+) is between (\w+) and (\w+))");

    std::set<std::string> strs;
    std::smatch sm;
    const std::string reItem = "\\b" + str + "\\b";
    for (const auto& item : vec) {
        if (std::regex_search(item, std::regex(reItem))) {
            if (std::regex_match(item, sm, reFrom)) {
                strs.insert("\\b" + sm[1].str() + "\\b");
                strs.insert("\\b" + sm[6].str() + "\\b");
            }
            if (std::regex_match(item, sm, reBetween)) {
                strs.insert("\\b" + sm[1].str() + "\\b");
                strs.insert("\\b" + sm[2].str() + "\\b");
                strs.insert("\\b" + sm[3].str() + "\\b");
            }
        }
    }
    for (const auto& re : strs) {
        const std::string str_t = re.substr(2, re.size() - 4);
        std::cout << str_t << " -> (";
        if (mem.contains(str_t)) {
            std::cout << std::to_string(mem.at(str_t).first) << ","
                      << std::to_string(mem.at(str_t).second);
        }
        std::cout << ")" << std::endl;
    }
    for (size_t i{}; const auto& item : vec) {
        for (const auto& re : strs) {
            if (std::regex_search(item, std::regex(re))) {
                std::cout << ++i << ". " << item << std::endl;
                break;
            }
        }
    }
}

Location solver(const std::vector<std::string>& vec, const std::string str,
                std::vector<std::string> noMatches) {
    std::smatch sm;
    std::string noMatch;
    for (auto& noM : noMatches) {
        noMatch += noM + ":";
    }
    std::cout << std::format("---- Searching: {}, mem: {}, noMatches: {}", str, mem.size(), noMatch)
              << std::endl;

    if (mem.contains(str)) {
        std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str, mem.at(str).first,
                                 mem.at(str).second)
                  << std::endl;
        return mem.at(str);
    }

    auto lines = getLines(vec, str, noMatches);
    std::sort(std::begin(lines), std::end(lines), sortFunction);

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
                const auto loc = solver(vec, str1, noMatches1);
                if (isValid(loc)) {
                    const Location res = addTo(loc, getDiff(sm[0]));
                    std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str, res.first,
                                             res.second)
                              << std::endl;
                    mem[str0] = res;
                    mem[str1] = loc;
                    return res;
                }
            }
            if (str1 == str) {
                auto noMatches1 = noMatches;
                noMatches1.push_back(str1);
                const auto loc = solver(vec, str0, noMatches1);
                if (isValid(loc)) {
                    const Location diff = getDiff(sm[0]);
                    const Location res = addTo(loc, {-diff.first, -diff.second});
                    std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str, res.first,
                                             res.second)
                              << std::endl;
                    mem[str0] = loc;
                    mem[str1] = res;
                    return res;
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
                const auto loc1 = solver(vec, str1, noMatches1);
                const auto loc2 = solver(vec, str2, noMatches2);
                if (isValid(loc1) and isValid(loc2)) {
                    const auto res = getBetween(loc1, loc2);
                    if (isValid(res)) {
                        std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str,
                                                 res.first, res.second)
                                  << std::endl;
                        mem[str] = res;
                        return res;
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
                        const auto res = solver(vec, similar, noMatches1);
                        if (isValid(res)) {
                            std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str,
                                                     res.first, res.second)
                                      << std::endl;
                            mem[similar] = res;
                            mem[str] = res;
                            return res;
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
                const auto loc0 = solver(vec, str0, noMatches1);
                const auto loc2 = solver(vec, str2, noMatches2);
                if (isValid(loc0)) {
                    if (isValid(loc2)) {
                        const auto res = getBetweenVal(loc0, loc2);
                        if (isValid(res)) {
                            std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str,
                                                     res.first, res.second)
                                      << std::endl;
                            mem[str] = res;
                            return res;
                        }

                    } else if (const auto diff = getDiff(vec, str1, str2); isValid(diff)) {
                        std::cout << std::format("DIFF: str1: {}, str2: {}, diff: ({},{})", str1,
                                                 str2, diff.first, diff.second)
                                  << std::endl;
                        const auto res = addTo(loc0, {diff.first / 2, diff.second / 2});
                        std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str,
                                                 res.first, res.second)
                                  << std::endl;
                        mem[str1] = res;
                        return res;
                    }
                }
                const std::string similar = findSimilar1(vec, str0, str1, str2);
                if (not similar.empty()) {
                    std::cout << std::format("Similar1: {} found for: {}", similar, str1)
                              << std::endl;
                    auto noMatches1 = noMatches;
                    noMatches1.push_back(str0);
                    noMatches1.push_back(str1);
                    noMatches1.push_back(str2);
                    const auto res = solver(vec, similar, noMatches1);
                    if (isValid(res)) {
                        std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str,
                                                 res.first, res.second)
                                  << std::endl;
                        mem[similar] = res;
                        mem[str] = res;
                        return res;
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
                const auto loc0 = solver(vec, str0, noMatches1);
                const auto loc2 = solver(vec, str1, noMatches2);
                if (isValid(loc0) and isValid(loc2)) {
                    const auto res = getBetweenVal(loc0, loc2);
                    if (isValid(res)) {
                        std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str,
                                                 res.first, res.second)
                                  << std::endl;
                        mem[str] = res;
                        return res;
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
                        const auto res = solver(vec, similar, noMatches1);
                        if (isValid(res)) {
                            std::cout << std::format("Line: {}, {} -> ({},{})", __LINE__, str,
                                                     res.first, res.second)
                                      << std::endl;
                            mem[similar] = res;
                            mem[str] = res;
                            return res;
                        }
                    }
                }
            }
        }
    }

    std::cout << "------ No matches found for: " << str << std::endl;
    printNoMatchesFound(vec, str);
    std::cout << "-----------------------------" << std::endl;
    return {INT64_MAX, INT64_MAX};
}

void test() {
    {
        const Location loc0{10, 10};
        const Location add{20, -5};
        const auto res = addTo(loc0, add);
        assert(30 == res.first);
        assert(5 == res.second);
    }
    {
        const Location loc0{10, 10};
        const Location loc1{20, 30};
        const auto res = getBetween(loc0, loc1);
        assert(15 == res.first);
        assert(20 == res.second);
    }
    {
        const Location loc0{15, 20};
        const Location loc1{20, 30};
        const auto res = getBetweenVal(loc0, loc1);
        assert(10 == res.first);
        assert(10 == res.second);
    }
    {
        const std::string str0 = "JCKFKF is between BB and SDGDFD";
        const std::string str1 = "BTPGVF is between SDGDFD and BB";
        const std::vector<std::string> vec{str0, str1};
        const auto res = findSimilar0(vec, "BTPGVF", "SDGDFD", "BB");
        assert("JCKFKF" == res);
    }
    {
        const std::string str0 = "BTPGVF is between BB and Eero";
        const std::string str1 = "BTPGVF is between SDGDFD and BB";
        const std::vector<std::string> vec{str0, str1};
        const auto res = findSimilar1(vec, "BTPGVF", "SDGDFD", "BB");
        assert("Eero" == res);
    }
    {
        const std::string str0 = "BTPGVF is between Eero and SDGDFD";
        const std::string str1 = "BTPGVF is between SDGDFD and BB";
        const std::vector<std::string> vec{str0, str1};
        const auto res = findSimilar2(vec, "BTPGVF", "SDGDFD", "BB");
        assert("Eero" == res);
    }
    {
        const std::string str0 = "QCN is -48,+125 from TRMK";
        const auto res = getDiff(str0);
        assert(-48 == res.first);
        assert(125 == res.second);
    }
    {
        const std::string str0 = "QCN is +48,-125 from TRMK";
        const auto res = getDiff(str0);
        assert(-48 == -res.first);
        assert(125 == -res.second);
    }
}

int main(int argc, char* argv[]) {
    // Check this:
    // https://www.reddit.com/r/adventofcode/comments/1yez2i0/2026_day_7_part_2_why_your_solution_for_part_2/
    const auto input = readInput();
    auto vec = makeVec(input);
    /*
KQ is between PK and BHC
PK is -172,+332 from BJMQ
WMRKH is between BJMQ and JFQFW
JFQFW is +172,-332 from BHC


KQ -> (13846,12017)
PK -> (14018,11685)
BHC -> (13674,12349)
*/
    test();

    constexpr auto nbrOfLoops{1};
    // mem["PK"] = {14018, 11685};
    // mem["BHC"] = {13674, 12349};
    for (size_t i{}; i < nbrOfLoops; ++i) {
        if (const auto res = solver(vec, "X", {}); isValid(res)) {
            std::cout << std::format("Solution is {},{}", res.first, res.second) << std::endl;
            break;
        }
        // if ((i + 1) == nbrOfLoops) {
        //  Last was 304
        printMem();
        //}
    }
    return EXIT_SUCCESS;
}

// 1739,1510  // Not right anwer
// -19,129
// 13618,13618 // Not right
// 13618,11849 // Not Right
