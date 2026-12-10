#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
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

std::vector<std::string> makeVec(const std::string& str) {
    std::istringstream is(str);
    std::vector<std::string> ret;

    for (std::string line; std::getline(is, line);) {
        ret.push_back(line);
    }

    return ret;
}

uint64_t getTime(const std::vector<std::string>& grid) {
    uint64_t res{};
    const std::map<char, uint64_t> shapes{{'|', 2}, {'-', 3},  {'F', 5},
                                          {'7', 7}, {'L', 11}, {'J', 13}};
    for (size_t y{}; y < grid.size(); ++y) {
        for (size_t x{}; x < grid.at(0).size(); ++x) {
            const uint64_t fac = 1 + y + x * 1000;
            const auto c = grid.at(y).at(x);
            if (shapes.contains(c)) {
                res += shapes.at(c) * fac;
            }
        }
    }

    return res;
}

bool isValidRight(const char c) { return c == '.' or c == '7' or c == 'J' or c == '-'; }

bool isValidLeft(const char c) { return c == '.' or c == 'F' or c == 'L' or c == '-'; }

bool isValidUp(const char c) { return c == '.' or c == '7' or c == 'F' or c == '|'; }

bool isValidDown(const char c) { return c == '.' or c == 'J' or c == 'L' or c == '|'; }

bool isValid(const char c, const std::string& vals) {
    for (const auto& v : vals) {
        if (v == c) {
            return true;
        }
    }

    return false;
}
/*
void fillGrid(std::vector<std::string>& grid) {
    const size_t size_x = grid.at(0).size();
    const size_t size_y = grid.size();
    bool keepgoing = true;
    while (keepgoing) {
        keepgoing = false;
        for (size_t y{}; y < size_y; ++y) {
            for (size_t x{}; x < size_x; ++x) {
                const char left = x - 1 < size_x ? grid.at(y).at(x - 1) : '#';
                const char right = x + 1 < size_x ? grid.at(y).at(x + 1) : '#';
                const char up = y - 1 < size_y ? grid.at(y - 1).at(x) : '#';
                const char down = y + 1 < size_y ? grid.at(y + 1).at(x) : '#';

                if (grid.at(y).at(x) != '.') {
                    continue;
                }

                // if (left == '#' and up == '#' and right == '.' and down == '.') {
                // if (not isValidLeft(left) and isValidRight(right) and not isValidUp(up) and
                //    isValidDown(down)) {
                if (isValid(left, {"#J7"}) and isValid(right, {".-J7"}) and isValid(up, {"#JL"}) and
                    isValid(down, {".|LJ"})) {
                    grid.at(y).at(x) = 'F';
                    keepgoing = true;
                }

                // if (left == '#' and up == '.' and right == '.' and down == '#') {
                if (isValid(left, {"#J7|"}) and isValid(right, {".-J7"}) and
                    isValid(up, {"|.F7"}) and isValid(down, {"#7F"})) {
                    grid.at(y).at(x) = 'L';
                    keepgoing = true;
                }

                // if (left == '.' and up == '.' and right == '#' and down == '#') {
                if (isValid(left, {".-FL"}) and isValid(right, {"#|FL"}) and
                    isValid(up, {"|.F7"}) and isValid(down, {"#7F"})) {
                    grid.at(y).at(x) = 'J';
                    keepgoing = true;
                }

                // if (left == '.' and up == '#' and right == '#' and down == '.') {
                // if (isValidLeft(left) and not isValidRight(right) and not isValidUp(up) and
                //    isValidDown(down)) {
                if (isValid(left, {".FL-"}) and isValid(right, {"F#L"}) and
                    isValid(up, {"#LJ-"}) and isValid(down, {".|LJ"})) {
                    grid.at(y).at(x) = '7';
                    keepgoing = true;
                }

                // if (isValidLeft(left) and isValidRight(right) and up != '|' and up != '7' and
                //     up != 'F' and down != '|' and down != 'J' and down != 'L') {
                // if ((left == 'F' and right == '7') or (left == 'L' and right == 'J')) {
                if (isValid(left, {"FL-"}) and isValid(right, {"7J"})) {
                    grid.at(y).at(x) = '-';
                    keepgoing = true;
                }

                // if (not isValidLeft(left) and not isValidRight(right) and isValidUp(up) and
                //     isValidDown(down)) {
                if (isValid(up, {"|F7"}) and isValid(down, {"|LJ"})) {
                    grid.at(y).at(x) = '|';
                    keepgoing = true;
                }
            }
        }
    }
}
*/

uint64_t calcPoints(const char val0, const char val1, const char val2, const char val3) {
    uint64_t ret{};
    if (val0 == '.')
        ++ret;
    if (val1 == '.')
        ++ret;
    if (val2 == '.')
        ++ret;
    if (val3 == '.')
        ++ret;
    return ret;
}

void fillGrid(std::vector<std::string>& grid) {
    const size_t size_x = grid.at(0).size();
    const size_t size_y = grid.size();
    bool keepgoing = true;
    while (keepgoing) {
        keepgoing = false;
        for (size_t y{}; y < size_y; ++y) {
            for (size_t x{}; x < size_x; ++x) {
                const char left = x - 1 < size_x ? grid.at(y).at(x - 1) : '#';
                const char right = x + 1 < size_x ? grid.at(y).at(x + 1) : '#';
                const char up = y - 1 < size_y ? grid.at(y - 1).at(x) : '#';
                const char down = y + 1 < size_y ? grid.at(y + 1).at(x) : '#';
                const auto points = calcPoints(left, right, up, down);

                if (grid.at(y).at(x) != '.' or 2 < points) {
                    continue;
                }

                // if (left == '#' and up == '#' and right == '.' and down == '.') {
                // if (not isValidLeft(left) and isValidRight(right) and not isValidUp(up) and
                //    isValidDown(down)) {
                if ((isValid(left, {"#J7|"}) and isValid(right, {".-J7"}) and
                     isValid(up, {"#JL"}) and isValid(down, {".|LJ"})) or
                    (isValid(down, "|JL") and isValid(right, "-7J"))) {
                    grid.at(y).at(x) = 'F';
                    keepgoing = true;
                }

                // if (left == '#' and up == '.' and right == '.' and down == '#') {
                if ((isValid(left, {"#J7|"}) and isValid(right, {".-J7"}) and
                     isValid(up, {"|.F7"}) and isValid(down, {"#7F-"})) or
                    (isValid(up, "|7F") and isValid(right, "-J7"))) {
                    grid.at(y).at(x) = 'L';
                    keepgoing = true;
                }

                // if (left == '.' and up == '.' and right == '#' and down == '#') {
                if ((isValid(left, {".-FL"}) and isValid(right, {"#|FL"}) and
                     isValid(up, {"|.F7"}) and isValid(down, {"#7F-"})) or
                    (isValid(left, "LF-") and isValid(up, "|F7"))) {
                    grid.at(y).at(x) = 'J';
                    keepgoing = true;
                }

                // if (left == '.' and up == '#' and right == '#' and down == '.') {
                // if (isValidLeft(left) and not isValidRight(right) and not isValidUp(up) and
                //    isValidDown(down)) {
                if ((isValid(left, {".FL-"}) and isValid(right, {"F#L|"}) and
                     isValid(up, {"#LJ-"}) and isValid(down, {".|LJ"})) or
                    (isValid(left, "FL-") and isValid(down, "|LJ"))) {
                    grid.at(y).at(x) = '7';
                    keepgoing = true;
                }

                // if (isValidLeft(left) and isValidRight(right) and up != '|' and up != '7' and
                //     up != 'F' and down != '|' and down != 'J' and down != 'L') {
                // if ((left == 'F' and right == '7') or (left == 'L' and right == 'J')) {
                if ((isValid(left, {"FL-"}) and isValid(right, {"-7J"}) /*and not isValid(up, ".") and
                    not isValid(down, "."))*/) or (isValid(up, "-#LJ") and isValid(down, "-#F7"))) {
                    grid.at(y).at(x) = '-';
                    keepgoing = true;
                }

                // if (not isValidLeft(left) and not isValidRight(right) and isValidUp(up) and
                //     isValidDown(down)) {
                if ((isValid(up, {"|F7"}) and isValid(down, {"|LJ"})/* and
                    isValid(left, {"#|7J"}) and isValid(right, "#|LF")*/) or (isValid(left, "|#J7") and isValid(right, "|#FL"))) {
                    grid.at(y).at(x) = '|';
                    keepgoing = true;
                }
            }
        }
    }
}

int main(int argc, char* argv[]) {
    const auto input = readInput();
    // std::cout << input;
    auto grid = makeVec(input);

    for (auto& line : grid) {
        std::cout << line << std::endl;
    }

    fillGrid(grid);
    std::cout << " ------------------------ " << std::endl;
    for (auto& line : grid) {
        std::cout << line << std::endl;
    }

    std::cout << std::format("Solutions is {}", getTime(grid)) << std::endl;
    return EXIT_SUCCESS;
}
// Solutions is 7732314178  // TOO LOW
