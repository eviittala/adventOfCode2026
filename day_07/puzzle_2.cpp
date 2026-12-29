#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <regex>
#include <set>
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

std::vector<std::string> makeVec(const std::string& str) {
    std::istringstream is(str);
    std::vector<std::string> ret;

    for (std::string line; std::getline(is, line);) {
        ret.push_back(line);
    }

    return ret;
}

struct Location {
    float x{std::numeric_limits<float>::max()};
    float y{std::numeric_limits<float>::max()};

    Location add(const Location& other) const {
        Location ret = *this;
        ret.x += other.x;
        ret.y += other.y;
        return ret;
    }

    Location minus(const Location& other) const {
        Location ret = *this;
        ret.x -= other.x;
        ret.y -= other.y;
        return ret;
    }

    Location divide(const int64_t divider) const {
        Location ret = *this;
        ret.x /= divider;
        ret.y /= divider;
        return ret;
    }

    Location multiply(const int64_t multiplier) const {
        Location ret = *this;
        ret.x *= multiplier;
        ret.y *= multiplier;
        return ret;
    }

    Location getDiff(const Location& other) const {
        Location diff = *this;
        return diff.minus(other);
    }

    std::string toStr() const {
        const std::string ret = "(" + std::to_string(x) + "," + std::to_string(y) + ")";
        return ret;
    }

    bool operator==(const Location& other) const {
        return this->x == other.x and this->y == other.y;
    }

    bool isValid() const {
        return x != std::numeric_limits<float>::max() and y != std::numeric_limits<float>::max();
    }
};

const std::regex reAt(R"((\w+) is at (\d+),(\d+))");
const std::regex reFrom(R"((\w+) is ([-+])(\d+),([-+])(\d+) from (\w+))");
const std::regex reBetween(R"((\w+) is between (\w+) and (\w+))");

Location getDiff(const std::string& str) {
    std::smatch sm;
    const std::regex re(R"(([-+])(\d+),([-+])(\d+))");

    if (std::regex_search(str, sm, re)) {
        return {.x = std::stof(sm[1].str() + sm[2].str()),
                .y = std::stof(sm[3].str() + sm[4].str())};
    }

    std::cout << "Error in getDiff" << std::endl;
    return {};
}

std::map<std::string, Location> mem;
std::vector<std::tuple<std::string, std::string, Location>> froms;
std::vector<std::tuple<std::string, std::vector<std::string>>> betweens;

Location getDiffBetween(const std::string& str0, const std::string& str1) {
    if (str0 == str1) {
        // std::cout << std::format("getDiffBetween: str0: {}, str1: {} diff: (0,0)", str0, str1)
        //           << std::endl;
        return Location{0, 0};
    }
    if (mem.contains(str0) and mem.contains(str1)) {
        const auto loc0 = mem.at(str0);
        const auto loc1 = mem.at(str1);
        const auto diff = loc0.getDiff(loc1);
        // std::cout << std::format("getDiffBetween: str0: {}, str1: {} diff: {}", str0, str1,
        //                          diff.toStr())
        //           << std::endl;
        return diff;
    }
    for (const auto& [to, from, loc] : froms) {
        if (to == str0 and from == str1) {
            return loc;
        }
    }

    return {};
}

void printSearchStr(const std::string& search) {
    std::cout << std::format("--- No matches found for: {}", search) << std::endl;
    std::set<std::string> prints;
    const std::string re = "\\b" + search + "\\b";

    for (const auto& [str, loc] : mem) {
        if (std::regex_search(str, std::regex(re))) {
            prints.insert(str);
        }
    }
    for (const auto& [to, from, loc] : froms) {
        if (std::regex_search(to, std::regex(re))) {
            prints.insert(to);
            prints.insert(from);
        }
    }
    for (const auto& [str, betweens] : betweens) {
        const auto& str1 = betweens.at(0);
        const auto& str2 = betweens.at(1);
        if (std::regex_search(str, std::regex(re)) or std::regex_search(str1, std::regex(re)) or
            std::regex_search(str2, std::regex(re))) {
            prints.insert(str);
            prints.insert(str1);
            prints.insert(str2);
        }
    }
    auto isFound = [&prints](const std::string& str) -> bool { return prints.contains(str); };

    for (const auto& [str, loc] : mem) {
        if (isFound(str)) {
            std::cout << std::format("{} is at {}", str, loc.toStr()) << std::endl;
        }
    }
    for (const auto& [to, from, loc] : froms) {
        if (isFound(to)) {
            std::cout << std::format("{} is {} from {}", to, loc.toStr(), from) << std::endl;
        }
    }
    for (const auto& [str, between] : betweens) {
        const auto& str1 = between.at(0);
        const auto& str2 = between.at(1);
        if (isFound(str) or isFound(str1) or isFound(str2)) {
            std::cout << std::format("{} is between {} and {}", str, str1, str2) << std::endl;
        }
    }
    std::cout << std::format("----------------------") << std::endl;
}

void printMem() {
    std::cout << std::format("---- mem start ({}) ---- ", mem.size()) << std::endl;
    for (const auto& [str, loc] : mem) {
        std::cout << std::format("{} -> ({},{})", str, loc.x, loc.y) << std::endl;
    }
    std::cout << std::format("---- mem end ---- ") << std::endl;
}

Location solver(const std::string search, std::set<std::string> visited) {
    if (mem.contains(search)) {
        std::cout << std::format("FOUND: search: {}, at: {}", search, mem.at(search).toStr())
                  << std::endl;
        return mem.at(search);
    }
    const bool isFound = !visited.insert(search).second;
    if (isFound) {
        return Location{};
    }

    std::cout << std::format("Searching: {}, isFound: {}, mem size: {}", search, isFound,
                             mem.size())
              << std::endl;
    // 2N - A - B = (0, 0)
    // https://forum.ada-lang.io/t/2026-day-7-lava-flows/5077
    for (const auto& [str0, subvec] : betweens) {
        const std::string& str1 = subvec.at(0);
        const std::string& str2 = subvec.at(1);
        if (search == str0) {
            std::cout << std::format("Between: {},{},{}", str0, str1, str2) << std::endl;
            if (const auto loc1 = solver(str1, visited); loc1.isValid()) {
                if (const auto loc2 = solver(str2, visited); loc2.isValid()) {
                    const auto res = loc1.add(loc2).divide(2);
                    std::cout << std::format("Returning0: {}, for {}", res.toStr(), search)
                              << std::endl;
                    mem[search] = res;
                    return res;
                }
            }
            for (const auto& [str0_t, subvec_t] : betweens) {
                if (str0_t != search) {
                    const std::string& str1_t = subvec_t.at(0);
                    const std::string& str2_t = subvec_t.at(1);
                    const auto diff0 = getDiffBetween(str1, str1_t);
                    const auto diff1 = getDiffBetween(str2, str2_t);
                    const auto diff2 = getDiffBetween(str1, str2_t);
                    const auto diff3 = getDiffBetween(str2, str1_t);
                    if ((diff0.isValid() and diff1.isValid() and diff0 == diff1) or
                        (diff2.isValid() and diff3.isValid() and diff2 == diff3)) {
                        if (const auto res = solver(str0_t, visited); res.isValid()) {
                            std::cout << std::format("Returning1: {}, for {}", res.toStr(), str0_t)
                                      << std::endl;
                            mem[search] = res;
                            mem[str0_t] = res;
                            return res;
                        }
                    }
                }
            }
        } else if (search == str1) {
            std::cout << std::format("Between: {},{},{}", str0, str1, str2) << std::endl;
            if (const auto loc0 = solver(str0, visited); loc0.isValid()) {
                if (const auto loc2 = solver(str2, visited); loc2.isValid()) {
                    const auto res = loc0.multiply(2).minus(loc2);
                    std::cout << std::format("Returning2: {}, for {}", res.toStr(), search)
                              << std::endl;
                    mem[search] = res;
                    return res;
                }
            }
            for (const auto& [str0_t, subvec_t] : betweens) {
                const std::string& str1_t = subvec_t.at(0);
                const std::string& str2_t = subvec_t.at(1);
                if (str1_t != search) {
                    const auto diff0 = getDiffBetween(str0, str0_t);
                    const auto diff1 = getDiffBetween(str2, str2_t);
                    const auto diff2 = getDiffBetween(str2, str1_t);
                    if ((diff0.isValid() and diff1.isValid() and diff0 == diff1) or
                        (diff0.isValid() and diff2.isValid() and diff0 == diff2)) {
                        const std::string& search_t = diff1.isValid() ? str1_t : str2_t;
                        if (const auto res = solver(search_t, visited); res.isValid()) {
                            std::cout
                                << std::format("Returning3: {}, for {}", res.toStr(), search_t)
                                << std::endl;
                            mem[search] = res;
                            mem[search_t] = res;
                            return res;
                        }
                    }
                }
            }
        } else if (search == str2) {
            std::cout << std::format("Between: {},{},{}", str0, str1, str2) << std::endl;
            if (const auto loc0 = solver(str0, visited); loc0.isValid()) {
                if (const auto loc1 = solver(str1, visited); loc1.isValid()) {
                    const auto res = loc0.multiply(2).minus(loc1);
                    std::cout << std::format("Returning4: {}, for {}", res.toStr(), search)
                              << std::endl;
                    mem[search] = res;
                    return res;
                }
            }
            for (const auto& [str0_t, subvec_t] : betweens) {
                const std::string& str1_t = subvec_t.at(0);
                const std::string& str2_t = subvec_t.at(1);
                if (str2_t != search) {
                    const auto diff0 = getDiffBetween(str0, str0_t);
                    const auto diff1 = getDiffBetween(str1, str1_t);
                    const auto diff2 = getDiffBetween(str1, str2_t);
                    if ((diff0.isValid() and diff1.isValid() and diff0 == diff1) or
                        (diff0.isValid() and diff2.isValid() and diff0 == diff2)) {
                        const std::string& search_t = diff1.isValid() ? str2_t : str1_t;
                        if (const auto res = solver(search_t, visited); res.isValid()) {
                            std::cout
                                << std::format("Returning5: {}, for {}", res.toStr(), search_t)
                                << std::endl;
                            mem[search] = res;
                            mem[search_t] = res;
                            return res;
                        }
                    }
                }
            }
        }
    }

    for (const auto& [to, from, diffFrom] : froms) {
        if (to == search and not visited.contains(from)) {
            // std::cout << std::format("to: {} from: {}", to, from) << std::endl;
            if (const auto loc = solver(from, visited); loc.isValid()) {
                const auto res = loc.add(diffFrom);
                std::cout << std::format("Returning6: {}, for {}", res.toStr(), search)
                          << std::endl;
                mem[search] = res;
                return res;
            }
        }
    }

    printSearchStr(search);
    return Location{};
}

void parse(const std::vector<std::string>& vec) {
    std::smatch sm;

    for (const auto& line : vec) {
        if (std::regex_match(line, sm, reAt)) {
            const std::string str0 = sm[1];
            const Location loc{std::stof(sm[2]), std::stof(sm[3])};
            assert(not mem.contains(str0));
            mem[str0] = loc;
        } else if (std::regex_match(line, sm, reFrom)) {
            const std::string str0 = sm[1];
            const std::string str1 = sm[6];
            const Location loc{getDiff(line)};
            froms.push_back({str0, str1, loc});
            froms.push_back({str1, str0, {-loc.x, -loc.y}});
        } else if (std::regex_match(line, sm, reBetween)) {
            const std::string str0 = sm[1];
            const std::string str1 = sm[2];
            const std::string str2 = sm[3];
            std::vector<std::string> subvec{str1, str2};
            std::sort(std::begin(subvec), std::end(subvec));
            betweens.push_back({str0, subvec});
        } else {
            std::cout << "Error in parse!" << std::endl;
        }
    }
}

void test() {
    std::cout << "UNIT TESTS STARTS" << std::endl;
    {
        const std::string str0 = "QCN is -48,+125 from TRMK";
        const auto res = getDiff(str0);
        assert(-48 == res.x);
        assert(125 == res.y);
    }
    {
        const std::string str0 = "QCN is +48,-125 from TRMK";
        const auto res = getDiff(str0);
        assert(48 == res.x);
        assert(-125 == res.y);
    }
    {
        const Location loc1{100, 100};
        const Location loc2{10, 10};
        const auto res = loc1.multiply(2).minus(loc2);
        assert(190 == res.x);
        assert(190 == res.y);
    }
    std::cout << "UNIT TESTS ENDS" << std::endl;
}

void doVerification(const std::vector<std::string>& vec) {
    std::smatch sm;

    for (const auto& line : vec) {
        if (std::regex_match(line, sm, reAt)) {
            const std::string str0 = sm[1];
            const Location loc{std::stof(sm[2]), std::stof(sm[3])};
            if (mem.contains(str0)) {
                if (not(mem.at(str0) == loc)) {
                    std::cout << std::format("ERROR: {} is not same {} : {}", str0,
                                             mem.at(str0).toStr(), loc.toStr())
                              << std::endl;
                }
            } else {
                std::cout << std::format("Cannot do verification for str: {}", str0) << std::endl;
            }

        } else if (std::regex_match(line, sm, reFrom)) {
            const std::string str0 = sm[1];
            const std::string str1 = sm[6];
            const Location loc{getDiff(line)};
            if (mem.contains(str0) and mem.contains(str1)) {
                const auto diff = mem.at(str0).getDiff(mem.at(str1));
                if (not(loc == diff)) {
                    std::cout << std::format("ERROR: str0: {} is not same than str1: {}, {} != {}",
                                             str0, str1, loc.toStr(), diff.toStr())
                              << std::endl;
                }
            }
        } else if (std::regex_match(line, sm, reBetween)) {
            const std::string str0 = sm[1];
            const std::string str1 = sm[2];
            const std::string str2 = sm[3];
            if (mem.contains(str0) and mem.contains(str1) and mem.contains(str2)) {
                if (not(mem.at(str0) == mem.at(str1).add(mem.at(str2)).divide(2))) {
                    std::cout
                        << std::format(
                               "ERROR: str0 {} ({}) is not between str1: {} ({}) and str2: {} ({})",
                               str0, mem.at(str0).toStr(), str1, mem.at(str1).toStr(), str2,
                               mem.at(str2).toStr())
                        << std::endl;
                }
            } /*else {
                std::cout << std::format("Cannot do verification for str0: {}, str1: {}, str2: {}",
                                         str0, str1, str2)
                          << std::endl;
            }*/
            // std::vector<std::string> subvec{str1, str2};
            //    std::sort(std::begin(subvec), std::end(subvec));
            //    between.push_back({str0, subvec});
            //} else {
            //    std::cout << "Error in parse!" << std::endl;
            //}
        }
    }
    std::cout << std::format("Verification over") << std::endl;
}

int main(int argc, char* argv[]) {
    // Check this:
    // https://www.reddit.com/r/adventofcode/comments/1yez2i0/2026_day_7_part_2_why_your_solution_for_part_2/
    // https://forum.ada-lang.io/t/2026-day-7-lava-flows/5077
    const auto input = readInput();
    const auto vec = makeVec(input);
    parse(vec);
    test();
    const auto res = solver("X", {});
    // const auto res = solver("SHOVEL", {});
    std::cout << std::format("Solution is {},{}", res.x, res.y) << std::endl;

    printMem();
    doVerification(vec);
    return EXIT_SUCCESS;
}

// 1739,1510  // Not right anwer
// -19,129
// 13618,13618 // Not right
// 13618,11849 // Not Right
// X -> (40208,-3562) // Not right
// 13763,12301 // Not right
// 12784,12496 // not right
// 13925,11502 // Not right
// 13926,11502 // Not right 13630,11827 (296,-325)
// X -> (13925.875,11502.4375)
/*
FOUND: NHJCW
FRJKTS is -112,-25 from X
FRJKTS is -112,-25 from JCKFKF
JCKFKF is between BB and SDGDFD
BTPGVF is between SDGDFD and BB
BTPGVF is between DT and PTSCQP
DT is +280,+2 from VRRPNB
VRRPNB is between QBN and HF
QBN is -141,+135 from HDFNN
MC is -141,+135 from HDFNN
MC is between MSHW and JWQDWK
SK is between TJ and MSHW

DT is between NTHSMV and MC
*/
