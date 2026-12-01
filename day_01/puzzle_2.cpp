#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <utility>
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

std::map<uint32_t, uint32_t> getValues(const std::string& input) {
    std::map<uint32_t, uint32_t> ret;
    std::istringstream is(input);

    for (std::string line; std::getline(is, line);) {
        ret[std::stoi(line)]++;
    }

    return ret;
}

std::tuple<uint32_t, uint32_t, uint32_t> getThreeSmallest(
    const std::map<uint32_t, uint32_t>& values) {
    std::vector<std::pair<uint32_t, uint32_t>> nbrs;

    for (const auto& [key, occurance] : values) {
        nbrs.emplace_back(occurance, key);
    }

    std::sort(std::begin(nbrs), std::end(nbrs),
              [](const auto pair1, const auto pair2) {
                  return pair1.first < pair2.first;
              });
    return {nbrs.begin()->second, (nbrs.begin() + 1)->second,
            (nbrs.begin() + 2)->second};
}

int main(int argc, char* argv[]) {
    const auto input = readInput();
    const auto values = getValues(input);
    const auto [val0, val1, val2] = getThreeSmallest(values);
    std::cout << std::format("Solution is: {}", val0 * val1 * val2)
              << std::endl;
    return EXIT_SUCCESS;
}
