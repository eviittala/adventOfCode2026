#include <filesystem>
#include <fstream>
#include <iostream>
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

int main(int argc, char* argv[]) {
    const auto input = readInput();
    std::cout << input;

    return EXIT_SUCCESS;
}
