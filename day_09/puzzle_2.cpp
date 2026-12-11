#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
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

std::vector<std::string> makeVec(const std::string& str) {
    std::istringstream is(str);
    std::vector<std::string> ret;

    for (std::string line; std::getline(is, line);) {
        ret.push_back(line);
    }

    return ret;
}

uint64_t getSpecificTime(const size_t x, const size_t y, const char c) {
    const std::map<char, uint64_t> shapes{{'|', 2}, {'-', 3},  {'F', 5},
                                          {'7', 7}, {'L', 11}, {'J', 13}};
    if (shapes.contains(c)) {
        const uint64_t fac = 1 + y + x * 1000;
        return shapes.at(c) * fac;
    }
    return 0;
}

uint64_t getTime(const std::vector<std::string>& grid) {
    uint64_t res{};
    for (size_t y{}; y < grid.size(); ++y) {
        for (size_t x{}; x < grid.at(0).size(); ++x) {
            const auto c = grid.at(y).at(x);
            res += getSpecificTime(x, y, c);
        }
    }

    return res;
}
template <typename T = std::string> bool isValid(const char c, const T& vals) {
    for (const auto& v : vals) {
        if (v == c) {
            return true;
        }
    }

    return false;
}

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

                if ((isValid(left, {"#J7|"}) and isValid(right, {".-J7"}) and
                     isValid(up, {"#JL-"}) and isValid(down, {".|LJ"})) or
                    (isValid(down, "|JL") and isValid(right, "-7J"))) {
                    grid.at(y).at(x) = 'F';
                    keepgoing = true;
                }

                if ((isValid(left, {"#J7|"}) and isValid(right, {".-J7"}) and
                     isValid(up, {"|.F7"}) and isValid(down, {"#7F-"})) or
                    (isValid(up, "|7F") and isValid(right, "-J7"))) {
                    grid.at(y).at(x) = 'L';
                    keepgoing = true;
                }

                if ((isValid(left, {".-FL"}) and isValid(right, {"#|FL"}) and
                     isValid(up, {"|.F7"}) and isValid(down, {"#7F-"})) or
                    (isValid(left, "LF-") and isValid(up, "|F7"))) {
                    grid.at(y).at(x) = 'J';
                    keepgoing = true;
                }

                if ((isValid(left, {".FL-"}) and isValid(right, {"F#L|"}) and
                     isValid(up, {"#LJ-"}) and isValid(down, {".|LJ"})) or
                    (isValid(left, "FL-") and isValid(down, "|LJ"))) {
                    grid.at(y).at(x) = '7';
                    keepgoing = true;
                }

                if ((isValid(left, {"FL-"}) and isValid(right, {"-7J"})) or
                    (isValid(up, "-#LJ") and isValid(down, "-#F7"))) {
                    grid.at(y).at(x) = '-';
                    keepgoing = true;
                }

                if ((isValid(up, {"|F7"}) and isValid(down, {"|LJ"})) or
                    (isValid(left, "|#J7") and isValid(right, "|#FL"))) {
                    grid.at(y).at(x) = '|';
                    keepgoing = true;
                }
            }
        }
    }
}

// dir
// ^ == 0
// > == 1
// v == 2
// < == 3

struct Node {
    size_t x{};
    size_t y{};

    Node toNext(const char d) const {
        Node node_t = {.x = this->x, .y = this->y};
        switch (d) {
        case '^':
            node_t.y -= 1;
            break;
        case 'v':
            node_t.y += 1;
            break;
        case '<':
            node_t.x -= 1;
            break;
        case '>':
            node_t.x += 1;
            break;
        default:
            break;
        };
        return node_t;
    }
};

bool isDirValid(const char c, const char dir) {
    switch (c) {
    case '-':
        if (dir == '>' or dir == '<')
            return true;
        break;
    case '|':
        if (dir == 'v' or dir == '^')
            return true;
        break;
    case 'L':
        if (dir == 'v' or dir == '<')
            return true;
        break;
    case 'F':
        if (dir == '<' or dir == '^')
            return true;
        break;
    case 'J':
        if (dir == 'v' or dir == '>')
            return true;
        break;
    case '7':
        if (dir == '^' or dir == '>')
            return true;
        break;
    default:
        break;
    };
    return false;
}

char getNextDir(const char c, const char dir) {
    switch (c) {
    case '-':
        return dir;
    case '|':
        return dir;
    case 'L':
        if (dir == 'v')
            return '>';
        else
            return '^';
    case 'F':
        if (dir == '<')
            return 'v';
        else
            return '>';
    case 'J':
        if (dir == 'v')
            return '<';
        else
            return '^';
    case '7':
        if (dir == '^')
            return '<';
        else
            return 'v';
    default:
        break;
    };
    return false;
}

std::vector<std::string> grid_t;
const std::array<char, 6> validC{'-', '|', 'L', 'F', 'J', '7'};
const std::array<char, 3> validUps{'|', 'F', '7'};
const std::array<char, 3> validDowns{'|', 'L', 'J'};
const std::array<char, 3> validRights{'-', '7', 'J'};
const std::array<char, 3> validLefts{'-', 'L', 'F'};
size_t expectedSteps{};
constexpr char noNextConnection = 'N';
constexpr char errorConnection = 'E';

char getNextConnection(const Node node, const char dir) {
    const size_t x = node.x;
    const size_t y = node.y;
    const size_t size_x = grid_t.at(0).size();
    const size_t size_y = grid_t.size();
    const char left = x - 1 < size_x ? grid_t.at(y).at(x - 1) : '#';
    const char right = x + 1 < size_x ? grid_t.at(y).at(x + 1) : '#';
    const char up = y - 1 < size_y ? grid_t.at(y - 1).at(x) : '#';
    const char down = y + 1 < size_y ? grid_t.at(y + 1).at(x) : '#';

    switch (dir) {
    case '>': {
        char ret = noNextConnection;
        if (isValid(up, validUps)) {
            ret = 'J';
        }
        if (isValid(down, validDowns)) {
            if (ret != noNextConnection) {
                return errorConnection;
            }
            ret = '7';
        }
        if (isValid(right, validRights)) {
            if (ret != noNextConnection) {
                return errorConnection;
            }
            ret = '-';
        }
        return ret;
    } break;

    case '<': {
        char ret = noNextConnection;
        if (isValid(up, validUps)) {
            ret = 'L';
        }
        if (isValid(down, validDowns)) {
            if (ret != noNextConnection) {
                return errorConnection;
            }
            ret = 'F';
        }
        if (isValid(left, validLefts)) {
            if (ret != noNextConnection) {
                return errorConnection;
            }
            ret = '-';
        }
        return ret;
    } break;

    case 'v': {
        char ret = noNextConnection;
        if (isValid(right, validRights)) {
            if (ret != noNextConnection) {
                return errorConnection;
            }
            ret = 'L';
        }
        if (isValid(left, validLefts)) {
            if (ret != noNextConnection) {
                return errorConnection;
            }
            ret = 'J';
        }
        if (isValid(down, validDowns)) {
            if (ret != noNextConnection) {
                return errorConnection;
            }
            ret = '|';
        }
        return ret;
    } break;

    case '^': {
        char ret = noNextConnection;
        if (isValid(right, validRights)) {
            if (ret != noNextConnection) {
                return errorConnection;
            }
            ret = 'F';
        }
        if (isValid(left, validLefts)) {
            if (ret != noNextConnection) {
                return errorConnection;
            }
            ret = '7';
        }
        if (isValid(up, validUps)) {
            if (ret != noNextConnection) {
                return errorConnection;
            }
            ret = '|';
        }
        return ret;
    } break;

    default:
        break;
    };

    return noNextConnection;
}

uint64_t debugC{};

uint64_t findPath(const Node node, const char dir, const uint64_t time, const uint64_t steps,
                  std::set<std::pair<size_t, size_t>>& visited) {
    const size_t size_x = grid_t.at(0).size();
    const size_t size_y = grid_t.size();
    const auto isVisited = !visited.insert({node.x, node.y}).second;
    if (node.x == 0 and node.y == 0 and expectedSteps == steps and dir == '^') {
        // if (expectedSteps == steps) {
        std::cout << std::format("FOUND: x: {}, y: {}, dir: {}, steps: {}, expectedSteps: {}, "
                                 "time: {}, setSize: {}",
                                 node.x, node.y, dir, steps, expectedSteps, time, visited.size())
                  << std::endl;
        return time; // + getSpecificTime(x, y, grid_t.at(y).at(x));
        //} else {
        //    return 0;
        //}
    }

    if (++debugC % 1000000 == 0) {
        std::cout << std::format("Searching: x: {}, y: {}, dir: {}, steps: {}/{}", node.x, node.y,
                                 dir, steps, expectedSteps)
                  << std::endl;
    }

    if (expectedSteps < steps or isVisited) {
        //    std::cout << std::format("OverFlow:  x: {}, y: {}, dir: {}, steps: {}", node.x,
        //    node.y, dir,
        //                             steps)
        //              << std::endl;
        return 0;
    }

    try {
        const auto current = grid_t.at(node.y).at(node.x);
        //    std::cout << std::format("Searching: c: {}, x: {}, y: {}, dir: {}, steps: {}",
        //    current,
        //                             node.x, node.y, dir, steps)
        //              << std::endl;
        if (isValid(current, validC) and isDirValid(current, dir)) {
            const auto newTime = time + getSpecificTime(node.x, node.y, current);
            const auto nextDir = getNextDir(current, dir);
            const auto nextNode = node.toNext(nextDir);
            if (nextNode.x >= size_x or nextNode.y >= size_y) {
                std::cout << std::format(
                                 " EXCEPTION: c: {}, x: {}, y: {}, dir: {}, nextDir: {}, steps: {}",
                                 current, node.x, node.y, dir, nextDir, steps)
                          << std::endl;
                assert(0);
            }

            return findPath(node.toNext(nextDir), nextDir, newTime, steps + 1, visited);
        } else if (current == '.') {
            const char nextConnection = getNextConnection(node, dir);
            if (nextConnection == errorConnection) {
                std::cout << "Error in connection " << std::endl;
                return 0;
            }
            if (nextConnection != noNextConnection) {
                const auto newTime = time + getSpecificTime(node.x, node.y, nextConnection);
                const auto nextDir = getNextDir(nextConnection, dir);
                const auto nextNode = node.toNext(nextDir);
                if (nextNode.x < size_x and nextNode.y < size_y) {
                    const auto retTime = findPath(nextNode, nextDir, newTime, steps + 1, visited);
                    if (retTime != 0)
                        return retTime;
                } else {
                    std::cout << std::format(
                                     "Connection ERROR:  x: {}, y: {}, dir: {}, nextConnection: {}",
                                     node.x, node.y, dir, nextConnection)
                              << std::endl;
                }
            } else {
                for (const auto nextMove : validC) {
                    if (isDirValid(nextMove, dir)) {
                        const auto newTime = time + getSpecificTime(node.x, node.y, nextMove);
                        const auto nextDir = getNextDir(nextMove, dir);
                        const auto nextNode = node.toNext(nextDir);
                        if (nextNode.x < size_x and nextNode.y < size_y) {
                            auto visited_t = visited;
                            const auto retTime =
                                findPath(nextNode, nextDir, newTime, steps + 1, visited_t);
                            if (retTime != 0)
                                return retTime;
                        }
                    }
                }
            }
        }

    } catch (const std::out_of_range& e) {
        std::cout << std::format(" EXCEPTION:  x: {}, y: {}", node.x, node.y) << std::endl;
    }
    // std::cout << std::format("ERROR:  x: {}, y: {}, dir: {}, current: {}", node.x, node.y, dir,
    //                          grid_t.at(node.y).at(node.x))
    //           << std::endl;
    return 0;
}

void setExpectedSteps(const std::vector<std::string>& grid) {
    for (auto& line : grid) {
        for (size_t i{}; i < line.size(); ++i) {
            if (line.at(i) != '#')
                ++expectedSteps;
        }
    }
    std::cout << std::format("ExpectedSteps: {}", expectedSteps) << std::endl;
}

int main(int argc, char* argv[]) {
    const auto input = readInput();
    // std::cout << input;
    auto grid = makeVec(input);

    for (auto& line : grid) {
        std::cout << line << std::endl;
    }

    fillGrid(grid);
    setExpectedSteps(grid);
    grid_t = grid;
    std::cout << " ------------------------ " << std::endl;
    for (auto& line : grid) {
        std::cout << line << std::endl;
    }
    // https://github.com/biggysmith/advent_of_code_2026/blob/master/src/day09/day9.cpp
    std::set<std::pair<size_t, size_t>> nodes;
    const auto time = findPath({0, 0}, '^', 0, 0, nodes);
    std::cout << std::format("Solutions is {}", time) << std::endl;
    return EXIT_SUCCESS;
}
