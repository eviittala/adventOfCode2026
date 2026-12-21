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
        Location res{this->x + other.x, this->y + other.y};
        return res;
    }

    Location divide(const int64_t divider) const {
        Location res{this->x / divider, this->y / divider};
        return res;
    }

    Location multiply(const int64_t multiplier) const {
        Location res{this->x * multiplier, this->y * multiplier};
        return res;
    }

    std::string toStr() const {
        const std::string ret = "(" + std::to_string(x) + "," + std::to_string(y) + ")";
        return ret;
    }
};

Location getBetween(const Location vals_0, const Location vals_1) {
    const auto [x_0, y_0] = vals_0;
    const auto [x_1, y_1] = vals_1;
    const int64_t between_x = std::min(x_0, x_1) + std::abs((int)x_0 - (int)x_1) / 2;
    const int64_t between_y = std::min(y_0, y_1) + std::abs((int)y_0 - (int)y_1) / 2;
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

std::vector<std::tuple<std::string, std::string, std::string>> getBetweens(const std::string& str) {
    std::vector<std::tuple<std::string, std::string, std::string>> ret;

    for (const auto& [str0, subvec] : between) {
        if (str0 == str) {
            ret.push_back({str0, subvec.at(0), subvec.at(1)});
        }
    }

    return ret;
}

void printMem() {
    std::cout << std::format("---- mem start ({}) ---- ", mem.size()) << std::endl;
    for (const auto& [str, loc] : mem) {
        std::cout << std::format("{} -> ({},{})", str, loc.x, loc.y) << std::endl;
    }
    std::cout << std::format("---- mem end ---- ") << std::endl;
}

Location solver(const std::string str, std::set<std::string> noMatches) {
    if (mem.contains(str)) {
        return mem.at(str);
    }

    const bool isFound = !noMatches.insert(str).second;

    std::cout << std::format("Searching: {}, isFound: {}, mem size: {}", str, isFound, mem.size())
              << std::endl;

    if (isFound) {
        return {INT64_MAX, INT64_MAX};
    }

    for (const auto& [memStr, memLoc] : mem) {
        const auto diff = calculateDiff(str, memStr);
        if (isValid(diff)) {
            const auto res = memLoc.add(diff);
            std::cout << std::format("Match found: {} -> {}, res: {}", str, memStr, res.toStr())
                      << std::endl;
            return res;
        }
    }

    for (const auto& [to, from, diff] : froms) {
        if (to == str /*and not noMatches.contains(to) and not noMatches.contains(from) */) {
            // std::cout << std::format("to: {} from: {}", to, from) << std::endl;
            //  auto noMatches_t = noMatches;
            //  noMatches_t[str] = true;
            const auto loc = solver(from, noMatches);
            if (isValid(loc)) {
                const auto res = loc.add(diff);
                mem[str] = res;
                std::cout << std::format("Returning: {}, for {}", res.toStr(), str) << std::endl;
                return res;
            }
        }
    }

    // std::cout << "Eero check str: " << str << std::endl;

    for (const auto& [str0, subvec] : between) {
        const std::string& str1 = subvec.at(0);
        const std::string& str2 = subvec.at(1);
        if (str0 == str /* and not noMatches.contains(str)*/) {
            std::cout << std::format("Checking0: {} {} {}", str0, str1, str2) << std::endl;
            // TODO Eero: is this needed?
            // noMatches_t[str] = true;
            const auto loc1 = solver(str1, noMatches);
            const auto loc2 = solver(str2, noMatches);
            if (isValid(loc1) and isValid(loc2)) {
                const auto res = loc1.add(loc2).divide(2);
                mem[str] = res;
                return res;
            } else {
                for (const auto& [str0_t, subvec] : between) {
                    if (str0_t != str0 and not noMatches.contains(subvec.at(0)) and
                        not noMatches.contains(subvec.at(1))) {
                        const auto diff1 = calculateDiff(str1, subvec.at(0));
                        const auto diff2 = calculateDiff(str2, subvec.at(1));
                        // std::cout << std::format("str0_t: {}, {} -> {} diff: {}", str0_t, str1,
                        //                          subvec.at(0), diff1.toStr())
                        //           << std::endl;
                        if (isValid(diff1) and isValid(diff2)) {
                            std::cout << std::format(
                                             "Connection {} {} {} -> {} {} {} diff1: {}, diff2: {}",
                                             str0, str1, str2, str0_t, subvec.at(0), subvec.at(1),
                                             diff1.toStr(), diff2.toStr())
                                      << std::endl;
                            auto noMatches_t = noMatches;
                            noMatches_t.insert(subvec.at(0));
                            noMatches_t.insert(subvec.at(1));
                            const auto res0 = solver(str0_t, noMatches_t);
                            if (isValid(res0)) {
                                const auto res = res0.add(diff1.add(diff2).divide(2));
                                std::cout
                                    << std::format("Result for: {} res: {}", str0, res.toStr())
                                    << std::endl;
                                // mem[str0_t] = res;
                                mem[str0] = res;
                                return res;
                            }
                        }
                    }
                }
            }
        }
        if ((str1 == str or str2 == str) and str != str0 /* and not noMatches.contains(str)*/) {
            // std::cout << std::format("TODO Eero: implement str: {}", str) << std::endl;
            std::cout << std::format("Checking1: {} {} {}", str0, str1, str2) << std::endl;
            // auto noMatches_t = noMatches;
            //  noMatches_t[str0] = true;
            // noMatches_t.insert(str);
            if (const auto loc0 = solver(str0, noMatches); isValid(loc0)) {
                const std::string toSearch = str1 == str ? str2 : str1;
                if (const auto loc1 = solver(toSearch, noMatches); isValid(loc1)) {
                    const auto loc2 = getBetweenVal(loc0, loc1);
                    mem[str] = loc2;
                    return loc2;
                }
            }
        }
    }

    std::cout << std::format("No matches found for: {}", str) << std::endl;
    return {INT64_MAX, INT64_MAX};
}

std::set<std::string> visited;
Location solver2(const std::string str, const Location diff) {
    if (mem.contains(str)) {
        std::cout << std::format("FOUND: {}", str) << std::endl;
        return mem.at(str).add(diff);
    }

    const bool isFound = !visited.insert(str).second;

    std::cout << std::format("Searching2: {}, isFound: {}, mem size: {}", str, isFound, mem.size())
              << std::endl;

    if (isFound) {
        return Location{};
    }

    for (const auto& [to, from, diffFrom] : froms) {
        if (to == str /*and not noMatches.contains(to) and not noMatches.contains(from) */) {
            // std::cout << std::format("to: {} from: {}", to, from) << std::endl;
            //  auto noMatches_t = noMatches;
            //  noMatches_t[str] = true;
            if (const auto loc = solver2(from, diff.add(diffFrom)); isValid(loc)) {
                // const auto res = loc.add(diff);
                // mem[str] = res;
                std::cout << std::format("Returning: {}, for {}", loc.toStr(), str) << std::endl;
                return loc;
            }
        }
    }
    for (const auto& [str0, subvec] : between) {
        const std::string& str1 = subvec.at(0);
        const std::string& str2 = subvec.at(1);
        if (str == str0) {
            const auto newDiff = diff.multiply(2);
            if (const auto loc = solver2(str1, newDiff); isValid(loc)) {
                return loc;
            }
            if (const auto loc = solver2(str2, newDiff); isValid(loc)) {
                return loc;
            }
            for (const auto& [str0_t, subvec_t] : between) {
                if (subvec == subvec_t) {
                    if (const auto loc = solver2(str0_t, diff); isValid(loc)) {
                        return loc;
                    }
                }
            }
        } else if (str == str1 or str == str2) {
            if (const auto loc = solver2(str0, diff.divide(2)); isValid(loc)) {
                return loc;
            }
        }
    }
    std::cout << std::format("No matches found for: {}", str) << std::endl;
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
//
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
