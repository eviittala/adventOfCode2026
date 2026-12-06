#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <ranges>
#include <regex>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

constexpr char input_file[] = "input.txt";

struct Node {
    uint64_t id{};
    std::vector<uint64_t> nextIds;
};

std::string readInput() {
    const size_t size = std::filesystem::file_size(input_file);
    std::ifstream in(input_file);
    std::string ret;
    ret.resize(size);
    in.read(ret.data(), size);
    return ret;
}

void connectTwoNodes(std::vector<Node>& nodes, const uint64_t id1, const uint64_t id2) {
    if (auto it = std::find_if(std::begin(nodes), std::end(nodes),
                               [id1](const Node& node) { return node.id == id1; });
        it != std::end(nodes)) {
        it->nextIds.push_back(id2);
    } else {
        Node node;
        node.id = id1;
        node.nextIds.push_back(id2);
        nodes.push_back(node);
    }
    if (auto it = std::find_if(std::begin(nodes), std::end(nodes),
                               [id2](const Node& node) { return node.id == id2; });
        it != std::end(nodes)) {
        it->nextIds.push_back(id1);
    } else {
        Node node;
        node.id = id2;
        node.nextIds.push_back(id1);
        nodes.push_back(node);
    }
}

std::vector<Node> buildNodes(const std::string& str) {
    std::vector<Node> ret;
    std::istringstream is(str);
    std::regex re(R"((\d+)-(\d+),?(.*)?)");

    for (std::string line; std::getline(is, line);) {
        std::smatch sm;
        if (std::regex_match(line, sm, re)) {
            const uint64_t nodeId_0 = std::stoi(sm[1]);
            const uint64_t nodeId_1 = std::stoi(sm[2]);
            connectTwoNodes(ret, nodeId_0, nodeId_1);
            if (sm[3].matched) {
                std::istringstream is(sm[3]);

                for (std::string s; std::getline(is, s, ',');) {
                    const uint64_t nextId = std::stoi(s);
                    connectTwoNodes(ret, nodeId_0, nextId);
                }
            }
        } else {
            std::cout << "ERROR canoot parse line: " << line << std::endl;
        }
    }

    return ret;
}

std::vector<Node> nodes_t;
std::unordered_map<uint64_t, uint64_t> visited;

uint64_t getShortestDistance(const uint64_t id, const uint64_t idToFind, const uint64_t steps) {
    if (id == idToFind) {
        return steps;
    }
    if (visited.contains(id) and visited[id] <= steps) {
        return UINT64_MAX;
    }
    visited[id] = steps;
    uint64_t ret = UINT64_MAX;
    if (const auto it =
            std::ranges::find_if(nodes_t, [&id](const auto node) { return node.id == id; });
        it != std::end(nodes_t)) {
        for (const auto& nextId : it->nextIds) {
            const auto val = getShortestDistance(nextId, idToFind, steps + 1);
            if (val < ret) {
                ret = val;
            }
        }
    } else {
        std::cout << "ERROR: cannot find node" << std::endl;
    }
    return ret;
}

void printNodes(const std::vector<Node>& nodes) {
    for (const auto& node : nodes) {
        std::cout << "Id: " << node.id << ": ";
        for (const auto& next : node.nextIds) {
            std::cout << std::to_string(next) << ", ";
        }
        std::cout << std::endl;
    }
}

uint64_t getDistance(const uint64_t x0, const uint64_t x1, const uint64_t y0, const uint64_t y1) {
    return ((std::max(x0, x1) - std::min(x0, x1)) + (std::max(y0, y1) - std::min(y0, y1)));
}

std::string getCoordinates(const std::vector<Node>& nodes) {
    const uint64_t idToFind = 2026;
    const std::pair<uint64_t, uint64_t> id0 = {47, 30};
    const std::pair<uint64_t, uint64_t> id1 = {29, 59};
    const std::pair<uint64_t, uint64_t> id2 = {56, 35};
    // const uint64_t idToFind = 7;
    // const std::pair<uint64_t, uint64_t> id0 = {11, 20};
    // const std::pair<uint64_t, uint64_t> id1 = {10, 22};
    // const std::pair<uint64_t, uint64_t> id2 = {12, 20};
    visited.clear();
    nodes_t = nodes;
    const auto dist0 = getShortestDistance(1, idToFind, 0);
    visited.clear();
    const auto dist1 = getShortestDistance(2, idToFind, 0);
    visited.clear();
    const auto dist2 = getShortestDistance(3, idToFind, 0);
    std::vector<std::pair<uint64_t, uint64_t>> points;
    for (uint64_t x{0}; x < 200; ++x) {
        for (uint64_t y{0}; y < 200; ++y) {
            if (getDistance(id0.first, x, id0.second, y) == dist0 and
                getDistance(id1.first, x, id1.second, y) == dist1 and
                getDistance(id2.first, x, id2.second, y) == dist2) {
                points.push_back(std::make_pair(x, y));
            }
        }
    }

    if (not points.empty()) {
        const auto& point = points.at(points.size() / 2);
        return {std::to_string(point.first) + "," + std::to_string(point.second)};
    }

    std::cout << "Something went wrong" << std::endl;
    return {"00,00"};
}

int main(int argc, char* argv[]) {
    const auto input = readInput();
    const auto nodes = buildNodes(input);
    std::cout << std::format("Solution is {}", getCoordinates(nodes)) << std::endl;
    return EXIT_SUCCESS;
}
