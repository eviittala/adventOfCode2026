#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <ranges>
#include <regex>
#include <set>
#include <string>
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

/*
Node getSubNode(const std::vector<Node>& nodes, const uint64_t id) {
    if (auto it = std::ranges::find(
            nodes, id[](const uint64_t val) { return val == id; });
        it != std::end(nodes)) {
        return
    }
}*/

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

uint64_t getConnections(const uint64_t id, const std::vector<Node>& nodes) {
    uint64_t ret{};

    for (const auto& node : nodes) {
        if (node.id != id) {
            if (const auto it = std::ranges::find(node.nextIds, id); it != std::end(node.nextIds)) {
                ++ret;
            }
        }
    }

    return ret;
}

std::vector<Node> getNewNodes(const std::vector<Node>& nodes, const std::set<uint64_t>& del) {
    std::vector<Node> newNodes;

    for (auto& node : nodes) {
        if (const auto it = std::ranges::find(del, node.id); it == std::end(del)) {
            newNodes.push_back(node);
        }
    }

    return newNodes;
}

void removeNodes(std::vector<Node>& nodes, std::set<uint64_t>& set) {
    std::set<uint64_t> ids;
    for (const auto& s : set) {
        const auto id = nodes.at(s).id;
        ids.insert(id);
        for (auto& node : nodes) {
            auto& nextIds = node.nextIds;
            if (auto it = std::ranges::find(nextIds, id); it != std::end(nextIds)) {
                nextIds.erase(it);
            }
        }
    }
    for (const auto id : ids) {
        if (auto it = std::ranges::find_if(nodes, [id](auto& node) { return node.id == id; });
            it != std::end(nodes)) {
            nodes.erase(it);
        }
    }
}

uint64_t findMiddle(std::vector<Node> nodes) {

    do {
        std::set<uint64_t> del;
        for (size_t i{}; i < nodes.size(); ++i) {
            const auto connections = nodes.at(i).nextIds.size();
            if (connections < 4) {
                del.insert(i);
            }
        }
        removeNodes(nodes, del);
    } while (1 < nodes.size());

    return nodes.front().id;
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

int main(int argc, char* argv[]) {
    const auto input = readInput();
    // std::cout << input;
    const auto nodes = buildNodes(input);
    // printNodes(nodes);
    std::cout << std::format("Solution is {}", findMiddle(nodes)) << std::endl;
    return EXIT_SUCCESS;
}
