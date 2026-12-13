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

struct Node {
    size_t x{};
    size_t y{};

    Node up() const {
        Node node_t = *this;
        node_t.y -= 1;
        return node_t;
    }
    Node down() const {
        Node node_t = *this;
        node_t.y += 1;
        return node_t;
    }
    Node left() const {
        Node node_t = *this;
        node_t.x -= 1;
        return node_t;
    }
    Node right() const {
        Node node_t = *this;
        node_t.x += 1;
        return node_t;
    }
};

char getElem(const std::vector<std::string>& grid, const Node node) {
    try {
        return grid.at(node.y).at(node.x);

    } catch (const std::out_of_range&) {
        return '#';
    }
    std::cout << "This should never happen" << std::endl;
    return 'E';
}

struct Element {
    char val;
    std::array<char, 2> dirs;
};

Element elements[] = {{'7', {'<', 'v'}}, {'F', {'>', 'v'}}, {'J', {'<', '^'}},
                      {'L', {'>', '^'}}, {'|', {'v', '^'}}, {'-', {'>', '<'}}};

bool isConnected(const char next, const bool canMove, const std::array<char, 2>& moves,
                 const char dir) {
    if (next == '.') {
        return true;
    }
    return canMove == (std::ranges::find(moves, dir) != std::end(moves));
}

constexpr std::array<char, 3> upDirs{'F', '7', '|'};
constexpr std::array<char, 3> downDirs{'L', 'J', '|'};
constexpr std::array<char, 3> leftDirs{'F', 'L', '-'};
constexpr std::array<char, 3> rightDirs{'7', 'J', '-'};

bool canMove(const std::array<char, 3>& dir, const char c) {
    if (std::ranges::find(dir, c) != std::end(dir)) {
        return true;
    }

    return false;
}

std::vector<char> getMoves(const std::vector<std::string>& grid, const Node node) {
    std::vector<char> ret;
    const char elem = getElem(grid, node);

    if (elem == '.') {
        const char upElem = getElem(grid, node.up());
        const char downElem = getElem(grid, node.down());
        const char leftElem = getElem(grid, node.left());
        const char rightElem = getElem(grid, node.right());

        const bool canMoveUp = canMove(upDirs, upElem);
        const bool canMoveDown = canMove(downDirs, downElem);
        const bool canMoveLeft = canMove(leftDirs, leftElem);
        const bool canMoveRight = canMove(rightDirs, rightElem);

        for (auto& elem : elements) {
            if (isConnected(upElem, canMoveUp, elem.dirs, '^') and
                isConnected(downElem, canMoveDown, elem.dirs, 'v') and
                isConnected(leftElem, canMoveLeft, elem.dirs, '<') and
                isConnected(rightElem, canMoveRight, elem.dirs, '>')) {
                // Try this element
                ret.push_back(elem.val);
            }
        }
    }

    return ret;
}

bool fillGrid(std::vector<std::string>& grid) {
    const size_t size_x = grid.at(0).size();
    const size_t size_y = grid.size();
    bool keepGoing;

    try {
        do {
            keepGoing = false;

            for (size_t y{}; y < size_y; ++y) {
                for (size_t x{}; x < size_x; ++x) {
                    auto& elem = grid.at(y).at(x);
                    if (elem == '.') {
                        const auto moves = getMoves(grid, {x, y});
                        if (moves.empty()) // cannot move anywhere
                        {
                            return false;
                        }
                        if (moves.size() == 1) {
                            elem = moves.front();
                            keepGoing = true;
                        }
                    }
                }
            }

        } while (keepGoing);
    } catch (std::out_of_range&) {
        std::cout << "Error in fillGrid" << std::endl;
    }
    return true;
}

enum dir_t { e_left = 0, e_down, e_right, e_up };
bool connects(const char c, const dir_t dir) {
    switch (c) {
    case '-':
        return dir == e_left or dir == e_right;
    case '|':
        return dir == e_up or dir == e_down;
    case 'F':
        return dir == e_down or dir == e_right;
    case '7':
        return dir == e_down or dir == e_left;
    case 'L':
        return dir == e_up or dir == e_right;
    case 'J':
        return dir == e_up or dir == e_left;
    default:
        return false;
    }
}

enum class Circuit : uint8_t { finish, invalid, unfinish };

Circuit isCompleteCircuit(const std::vector<std::string>& grid, const size_t len) {
    const std::vector<std::pair<int, int>> delta = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    constexpr dir_t opposite[] = {e_right, e_up, e_left, e_down};
    const size_t size_x = grid.at(0).size();
    const size_t size_y = grid.size();
    std::set<std::pair<size_t, size_t>> visited;
    std::vector<Node> pending;

    try {
        for (size_t y{}; y < size_y; ++y) {
            for (size_t x{}; x < size_x; ++x) {
                const char elem = grid.at(y).at(x);
                if (visited.find({x, y}) != std::end(visited) or elem == '#' or elem == '.') {
                    continue;
                }
                pending.push_back(Node{.x = x, .y = y});
                visited.insert({x, y});

                size_t count{};
                bool closed = true;

                while (not pending.empty()) {
                    const auto node = pending.back();
                    pending.pop_back();
                    ++count;

                    for (size_t i{}; i < delta.size(); ++i) {
                        const auto [dx, dy] = delta.at(i);
                        const size_t nx = node.x + dx;
                        const size_t ny = node.y + dy;
                        const char next = getElem(grid, {nx, ny});
                        const bool isConnected = connects(grid.at(node.y).at(node.x), dir_t(i));

                        if (next == '.') {
                            if (isConnected) {
                                closed = false;
                            }
                            continue;
                        }

                        if (isConnected != connects(next, opposite[i])) {
                            return Circuit::invalid;
                        }

                        if (not isConnected) {
                            continue;
                        }

                        if (visited.insert({nx, ny}).second) {
                            pending.push_back(Node{.x = nx, .y = ny});
                        }
                    }
                }

                if (closed) {
                    return count == len ? Circuit::finish : Circuit::invalid;
                }
            }
        }
    } catch (const std::out_of_range& e) {
        std::cout << "ERROR in isComplete circuit" << e.what() << std::endl;
    }

    return Circuit::unfinish;
}

bool findRoute(std::vector<std::string>& grid, const size_t len) {
    if (not fillGrid(grid)) {
        return false;
    }

    switch (isCompleteCircuit(grid, len)) {
    case Circuit::finish:
        return true;
    case Circuit::invalid:
        return false;
    case Circuit::unfinish:
    default:
        break;
    }

    for (size_t y{}; y < grid.size(); ++y) {
        for (size_t x{}; x < grid.at(0).size(); ++x) {
            if (grid.at(y).at(x) == '.') {
                for (const auto move : getMoves(grid, {x, y})) {
                    auto next = grid;
                    next.at(y).at(x) = move;
                    if (findRoute(next, len)) {
                        grid = std::move(next);
                        return true;
                    }
                }
                return false;
            }
        }
    }

    return false;
}

size_t getSize(const std::vector<std::string>& grid) {
    size_t ret{};

    for (const auto& line : grid) {
        ret += line.size() - std::count(std::begin(line), std::end(line), '#');
    }
    return ret;
}

void buildCompleteCircuit(std::vector<std::string>& grid) {
    const size_t size = getSize(grid);
    std::ignore = findRoute(grid, size);
}

int main(int argc, char* argv[]) {
    const auto input = readInput();
    auto grid = makeVec(input);

    // for (auto& line : grid) {
    //     std::cout << line << std::endl;
    // }
    buildCompleteCircuit(grid);
    // std::cout << "------------------------ " << std::endl;
    // for (auto& line : grid) {
    //     std::cout << line << std::endl;
    // }
    std::cout << std::format("Solutions is {}", getTime(grid)) << std::endl;
    return EXIT_SUCCESS;
}
