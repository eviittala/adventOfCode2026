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
    int64_t x{INT64_MAX};
    int64_t y{INT64_MAX};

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

    std::string toStr() const {
        const std::string ret = "(" + std::to_string(x) + "," + std::to_string(y) + ")";
        return ret;
    }

    Location addOp(const std::string& op) const {
        Location ret = *this;
        ret.operations += op;
        return ret;
    }

    bool operator==(const Location& other) const {
        return this->x == other.x and this->y == other.y;
    }

    std::string operations{};
};

Location getBetween(const Location vals_0, const Location vals_1) {
    const auto [x_0, y_0, op0] = vals_0;
    const auto [x_1, y_1, op1] = vals_1;
    const int64_t between_x = std::min(x_0, x_1) + std::abs((int)x_0 - (int)x_1) / 2;
    const int64_t between_y = std::min(y_0, y_1) + std::abs((int)y_0 - (int)y_1) / 2;
    return {between_x, between_y};
}

Location getBetweenVal(const Location vals_0, const Location vals_1) {
    const auto [x_0, y_0, op0] = vals_0;
    const auto [x_1, y_1, op1] = vals_1;
    const int64_t diff_x = std::max(x_0, x_1) - std::min(x_0, x_1);
    const int64_t diff_y = std::max(y_0, y_1) - std::min(y_0, y_1);
    const int64_t between_x = x_0 < x_1 ? x_0 - diff_x : x_0 + diff_x;
    const int64_t between_y = y_0 < y_1 ? y_0 - diff_y : y_0 + diff_y;
    return {between_x, between_y};
}

Location getBetweenWithOffsets(const Location loc0, const Location offset0,
                               const Location offset1) {
    const Location diff = {(offset0.x + offset1.x) / 2, (offset0.y + offset1.y) / 2};
    return {loc0.x + diff.x, loc0.y + diff.y};
}

const std::regex reAt(R"((\w+) is at (\d+),(\d+))");
const std::regex reFrom(R"((\w+) is ([-+])(\d+),([-+])(\d+) from (\w+))");
const std::regex reBetween(R"((\w+) is between (\w+) and (\w+))");

bool isValid(const Location& loc) { return loc.x != INT64_MAX and loc.y != INT64_MAX; }

Location getDiff(const std::string& str) {
    std::smatch sm;
    const std::regex re(R"(([-+])(\d+),([-+])(\d+))");

    if (std::regex_search(str, sm, re)) {
        return {std::stoi(sm[1].str() + sm[2].str()), std::stoi(sm[3].str() + sm[4].str())};
    }

    std::cout << "Error in getDiff" << std::endl;
    return {};
}

std::map<std::string, Location> mem;
std::vector<std::tuple<std::string, std::string, Location>> froms;
std::vector<std::tuple<std::string, std::vector<std::string>>> between;

Location getDiffBetween(const std::string& str0, const std::string& str1) {
    for (const auto& [to, from, loc] : froms) {
        if (to == str0 and from == str1) {
            return loc;
        }
    }

    return Location{};
}

std::set<std::string> pathMem;
std::vector<std::string> findPath(const std::string next, const std::string& end,
                                  std::vector<std::string> path) {
    if (not pathMem.insert(next).second) {
        return {};
    }

    if (next == end) {
        return path;
    }

    for (const auto& [to, from, _] : froms) {
        if (to == next) {
            auto temp = path;
            temp.push_back(to);
            temp.push_back(from);
            const auto retVec = findPath(from, end, temp);
            if (not retVec.empty()) {
                return retVec;
            }
        }
    }

    return {};
}

Location calculateDiff(const std::string& start, const std::string& end) {
    if (start == end) {
        return {0, 0};
    }
    pathMem.clear();
    const auto path = findPath(start, end, {});
    // std::cout << "Path found for: " << start << " -> " << end << std::endl;
    // for (size_t i{}; i < path.size(); i += 2) {
    //    std::cout << std::format("{} -> {}", path.at(i), path.at(i + 1)) << std::endl;
    //}
    size_t i{};
    Location ret{0, 0};
    while (i < path.size()) {
        for (const auto& [to, from, diff] : froms) {
            if (to == path.at(i) and from == path.at(i + 1)) {
                // std::cout << std::format("Path {} -> {}", path.at(i), path.at(i + 1)) <<
                // std::endl;
                ret = ret.add(diff);
                i += 2;
                if (path.size() <= i) {
                    return ret;
                }
            }
        }
    }

    return {INT64_MAX, INT64_MAX};
}

// std::map<std::string, Location> mem;
// std::vector<std::tuple<std::string, std::string, Location>> froms;
// std::vector<std::tuple<std::string, std::vector<std::string>>> between;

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
    for (const auto& [str, betweens] : between) {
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
    for (const auto& [str, betweens] : between) {
        const auto& str1 = betweens.at(0);
        const auto& str2 = betweens.at(1);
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

Location solver2(const std::string search, std::set<std::string> visited) {
    if (mem.contains(search)) {
        std::cout << std::format("FOUND: search: {}, at: {}", search, mem.at(search).toStr())
                  << std::endl;
        return mem.at(search);
    }

    const bool isFound = !visited.insert(search).second;

    std::cout << std::format("Searching: {}, isFound: {}, mem size: {}", search, isFound,
                             mem.size())
              << std::endl;

    if (isFound) {
        return Location{};
    }
    // 2N - A - B = (0, 0)
    // https://forum.ada-lang.io/t/2026-day-7-lava-flows/5077
    for (const auto& [str0, subvec] : between) {
        const std::string& str1 = subvec.at(0);
        const std::string& str2 = subvec.at(1);
        if (search == str0) {
            if (const auto loc1 = solver2(str1, visited); isValid(loc1)) {
                if (const auto loc2 = solver2(str2, visited); isValid(loc2)) {
                    const auto res = loc1.add(loc2).divide(2);

                    std::cout << std::format("Returning0: {}, for {}", res.toStr(), search)
                              << std::endl;
                    mem[search] = res;
                    return res;
                }
            }
            for (const auto& [str0_t, subvec_t] : between) {
                const std::string& str1_t = subvec_t.at(0);
                const std::string& str2_t = subvec_t.at(1);
                const auto diff0 = getDiffBetween(str1, str1_t);
                const auto diff1 = getDiffBetween(str2, str2_t);
                const auto diff2 = getDiffBetween(str1, str2_t);
                const auto diff3 = getDiffBetween(str2, str1_t);
                if ((isValid(diff0) and isValid(diff1) and diff0 == diff1) or
                    (isValid(diff2) and isValid(diff3) and diff2 == diff3)) {
                    if (const auto res = solver2(str0_t, visited); isValid(res)) {
                        std::cout << std::format("Returning1: {}, for {}", res.toStr(), str0_t)
                                  << std::endl;
                        mem[search] = res;
                        mem[str0_t] = res;
                        return res;
                    }
                }
            }
        } else if (search == str1) {
            if (const auto loc0 = solver2(str0, visited); isValid(loc0)) {
                if (const auto loc2 = solver2(str2, visited); isValid(loc2)) {
                    const auto res = loc0.multiply(2).minus(loc2);

                    std::cout << std::format("Returning2: {}, for {}", res.toStr(), search)
                              << std::endl;
                    mem[search] = res;
                    return res;
                }
            }
            for (const auto& [str0_t, subvec_t] : between) {
                const std::string& str1_t = subvec_t.at(0);
                const std::string& str2_t = subvec_t.at(1);
                const auto diff0 = getDiffBetween(str0, str0_t);
                const auto diff1 = getDiffBetween(str2, str2_t);
                const auto diff2 = getDiffBetween(str2, str1_t);
                if ((isValid(diff0) and isValid(diff1) and diff0 == diff1) or
                    (isValid(diff0) and isValid(diff2) and diff0 == diff2)) {
                    const std::string& search_t = isValid(diff1) ? str1_t : str2_t;
                    if (const auto res = solver2(search_t, visited); isValid(res)) {
                        std::cout << std::format("Returning3: {}, for {}", res.toStr(), search_t)
                                  << std::endl;
                        mem[search] = res;
                        mem[search_t] = res;
                        return res;
                    }
                }
            }
            // TODO Eero: Calculate diff str0-> str0_t, str2 -> str2_t
        } else if (search == str2) {
            if (const auto loc0 = solver2(str0, visited); isValid(loc0)) {
                if (const auto loc1 = solver2(str1, visited); isValid(loc1)) {
                    const auto res = loc0.multiply(2).minus(loc1);

                    std::cout << std::format("Returning4: {}, for {}", res.toStr(), search)
                              << std::endl;
                    mem[search] = res;
                    return res;
                }
            }
            // TODO Eero: Calculate diff str0-> str0_t, str1 -> str1_t
            for (const auto& [str0_t, subvec_t] : between) {
                const std::string& str1_t = subvec_t.at(0);
                const std::string& str2_t = subvec_t.at(1);
                const auto diff0 = getDiffBetween(str0, str0_t);
                const auto diff1 = getDiffBetween(str1, str1_t);
                const auto diff2 = getDiffBetween(str1, str2_t);
                if ((isValid(diff0) and isValid(diff1) and diff0 == diff1) or
                    (isValid(diff0) and isValid(diff2) and diff0 == diff2)) {
                    const std::string& search_t = isValid(diff1) ? str1_t : str2_t;
                    if (const auto res = solver2(search_t, visited); isValid(res)) {
                        std::cout << std::format("Returning5: {}, for {}", res.toStr(), search_t)
                                  << std::endl;
                        mem[search] = res;
                        mem[search_t] = res;
                        return res;
                    }
                }
            }
        }
        /*
         * KK is between WRSFT and FQWKJ
         * KK is between BVNJTV and FQWKJ
         *
         */
        // std::cout << std::format("finding match for ({}): {} {} {}", search, str0, str1,
        // str2)
        //           << std::endl;
        /*
        for (const auto& [str0_t, subvec_t] : between) {
            const std::string& str1_t = subvec_t.at(0);
            const std::string& str2_t = subvec_t.at(1);
            if (str0 != str0_t or search == str1_t or search == str2_t) {
                continue;
            }
            if (str1 == str1_t or str1 == str2_t) {
                const auto& search_t = str1 == str1_t ? str2_t : str1_t;
                std::cout << std::format("EV: ({}): {} {} {} - {} {} {}", search, str0, str1,
                                         str2, str0_t, str1_t, str2_t)
                          << std::endl;
                if (const auto res = solver2(search_t, visited); isValid(res)) {

                    std::cout << std::format("Returning5: {}, for {}", res.toStr(), search_t)
                              << std::endl;
                    mem[search] = res;
                    mem[search_t] = res;
                    return res;
                }
            }
            if (str2 == str1_t or str2 == str2_t) {
                const auto& search_t = str2 == str2_t ? str1_t : str2_t;
                std::cout << std::format("EV: ({}): {} {} {} - {} {} {}", search, str0, str1,
                                         str2, str0_t, str1_t, str2_t)
                          << std::endl;
                if (const auto res = solver2(search_t, visited); isValid(res)) {
                    std::cout << std::format("Returning6: {}, for {}", res.toStr(), search_t)
                              << std::endl;
                    mem[search] = res;
                    mem[search_t] = res;
                    return res;
                }
            }
        }
        for (const auto& [str0_t, subvec_t] : between) {
            const std::string& str1_t = subvec_t.at(0);
            const std::string& str2_t = subvec_t.at(1);
            const auto diff0 = getDiffBetween(str1, str1_t);
            const auto diff1 = getDiffBetween(str2, str2_t);
            const auto diff2 = getDiffBetween(str1, str2_t);
            const auto diff3 = getDiffBetween(str2, str1_t);

            if (isValid(diff0) and isValid(diff1) and diff0 == diff1) {
                std::cout << std::format("Connection found1: {},{},{} -> {},{},{}", str0, str1,
                                         str2, str0_t, str1_t, str2_t)
                          << std::endl;
                const auto& str_t = search == str1 ? str1_t : str2_t;
                if (const auto res = solver2(str_t, visited); isValid(res)) {

                    std::cout << std::format("Returning7: {}, for {}", res.toStr(), str_t)
                              << std::endl;
                    mem[search] = res;
                    mem[str_t] = res;
                    return res;
                }
            }

            if (isValid(diff2) and isValid(diff3) and diff2 == diff3) {
                std::cout << std::format("Connection found2: {},{},{} -> {},{},{}", str0, str1,
                                         str2, str0_t, str1_t, str2_t)
                          << std::endl;
                const auto& str_t = search == str1 ? str2_t : str1_t;
                if (const auto res = solver2(str_t, visited); isValid(res)) {

                    std::cout << std::format("Returning8: {}, for {}", res.toStr(), str_t)
                              << std::endl;
                    mem[search] = res;
                    mem[str_t] = res;
                    return res;
                }
            }
        }
    }*/
    }

    for (const auto& [to, from, diffFrom] : froms) {
        if (to == search) {
            // std::cout << std::format("to: {} from: {}", to, from) << std::endl;
            if (const auto loc = solver2(from, visited); isValid(loc)) {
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
            const Location loc{std::stoi(sm[2]), std::stoi(sm[3])};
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
            between.push_back({str0, subvec});
        } else {
            std::cout << "Error in parse!" << std::endl;
        }
    }
}

void test() {
    std::cout << "UNIT TESTS STARTS" << std::endl;
    {
        const Location loc0{10, 10};
        const Location loc1{20, 30};
        const auto res = getBetween(loc0, loc1);
        assert(15 == res.x);
        assert(20 == res.y);
    }
    {
        const Location loc0{15, 20};
        const Location loc1{20, 30};
        const auto res = getBetweenVal(loc0, loc1);
        assert(10 == res.x);
        assert(10 == res.y);
    }
    {
        const std::string str0 = "QCN is -48,+125 from TRMK";
        const auto res = getDiff(str0);
        assert(-48 == res.x);
        assert(125 == res.y);
    }
    {
        const std::string str0 = "QCN is +48,-125 from TRMK";
        const auto res = getDiff(str0);
        assert(-48 == -res.x);
        assert(125 == -res.y);
    }
    {
        const Location a{10, 10};
        const Location diff0{5, -5};
        const Location diff1{5, -5};
        const Location res = getBetweenWithOffsets(a, diff0, diff1);
        assert(15 == res.x);
        assert(5 == res.y);

        const Location diff2{30, 7};
        const Location diff3{10, 13};
        const Location res2 = getBetweenWithOffsets(a, diff2, diff3);
        assert(30 == res2.x);
        assert(20 == res2.y);
    }
    {
        const auto diff = calculateDiff("PMD", "HWMQS");
        std::cout << "Diff result: " << diff.toStr() << std::endl;
        assert(-137 == diff.x);
        assert(26 == diff.y);
        const auto diff2 = calculateDiff("HWMQS", "PMD");
        std::cout << "Diff result: " << diff2.toStr() << std::endl;
        assert(137 == diff2.x);
        assert(-26 == diff2.y);
        const auto diff3 = calculateDiff("JTHPV", "RVPGDM");
        std::cout << "Diff result: " << diff3.toStr() << std::endl;
        assert(206 == diff3.x);
        assert((-35 - 114) == diff3.y);
        const auto diff4 = calculateDiff("RVPGDM", "JTHPV");
        std::cout << "Diff result: " << diff4.toStr() << std::endl;
        assert(-206 == diff4.x);
        assert(149 == diff4.y);
    }
    std::cout << "UNIT TESTS ENDS" << std::endl;
}

int main(int argc, char* argv[]) {
    // Check this:
    // https://www.reddit.com/r/adventofcode/comments/1yez2i0/2026_day_7_part_2_why_your_solution_for_part_2/
    // https://forum.ada-lang.io/t/2026-day-7-lava-flows/5077
    const auto input = readInput();
    const auto vec = makeVec(input);
    parse(vec);
    test();
    const auto res = solver2("X", {});
    std::cout << std::format("Solution is {},{}", res.x, res.y) << std::endl;

    printMem();
    return EXIT_SUCCESS;
}

// 1739,1510  // Not right anwer
// -19,129
// 13618,13618 // Not right
// 13618,11849 // Not Right
// X -> (40208,-3562) // Not right
// 13763,12301 // Not right
// 12784,12496 // not right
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
