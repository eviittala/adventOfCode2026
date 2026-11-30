#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

std::string readInput() {
    const size_t size = std::filesystem::file_size("input.txt");
    std::ifstream in("input.txt");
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
