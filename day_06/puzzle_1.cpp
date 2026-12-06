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

std::vector<Node> buildNodes(const std::string& str) {
    std::vector<Node> ret;
    std::istringstream is(str);
    std::regex re(R"((\d+)-(\d+),?(.*)?)");

    for (std::string line; std::getline(is, line);) {
        std::smatch sm;
        if (std::regex_match(line, sm, re)) {
            Node node;
            const uint64_t nodeId_0 = std::stoi(sm[1]);
            node.id = nodeId_0;
            const uint64_t nodeId_1 = std::stoi(sm[2]);
            node.nextIds.push_back(nodeId_1);
            // std::string restNodes;
            if (sm[3].matched) {
                // restNodes = sm[3];
                std::cout << "REST: " << sm[3] << std::endl;
                std::istringstream is(sm[3]);

                for (std::string s; std::getline(is, s, ',');) {
                    const uint64_t nextId = std::stoi(s);
                    std::cout << "Building subnode: " << std::to_string(nextId) << std::endl;
                    node.nextIds.push_back(nextId);
                    if (auto it =
                            std::find_if(std::begin(ret), std::end(ret),
                                         [&nextId](const Node& node) { return node.id == nextId; });
                        it != std::end(ret)) {
                        // Node subNode;
                        // it->id = nextId;
                        it->nextIds.push_back(nodeId_0);

                    } else {
                        Node subNode;
                        subNode.id = nextId;
                        subNode.nextIds.push_back(nodeId_0);
                        ret.push_back(subNode);
                    }
                }
            }

            ret.push_back(node);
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

uint64_t findMiddle(std::vector<Node> nodes) {

    do {
        std::set<uint64_t> del;
        for (const auto& node : nodes) {
            const auto id = node.id;
            const auto connections = node.nextIds.size();
            if (connections < 4) {
                std::cout << "Removing: " << std::to_string(id)
                          << " con: " << std::to_string(connections) << std::endl;
                del.insert(id);
            }
        }
        std::cout << std::endl;
        nodes = getNewNodes(nodes, del);
    } while (1 < nodes.size());

    std::cout << "find middle " << std::to_string(nodes.size()) << std::endl;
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
    std::cout << input;
    const auto nodes = buildNodes(input);
    printNodes(nodes);
    std::cout << "Size of nodes: " << std::to_string(nodes.size()) << std::endl;
    std::cout << std::format("Solution is {}", findMiddle(nodes)) << std::endl;
    return EXIT_SUCCESS;
}
