#include <iostream>
#include <string>

char getChar(const std::string& seed, const size_t idx) {
    if (idx < seed.size()) {
        return seed.at(idx);
    }

    for (size_t step{1}, len = seed.size(); /*step < UINT16_MAX*/; ++step) {
        len += step;
        if (idx < len) {
            return getChar(seed, step - 1 + (len - 1 - idx));
        }
    }
    std::cout << "ERROR in getChar" << std::endl;
    return '0';
}

std::string getPasswd(const std::string& seed, const size_t start, const size_t len) {
    std::string str;
    for (size_t i{}; i < len; ++i) {
        str += getChar(seed, start - 1 + i);
    }
    return str;
}

int main(int argc, char* argv[]) {
    const auto passwd = getPasswd("gwqjhscr", 1591 + 100000000000000, 16);
    // const auto passwd = getPasswd("abcde", 60, 8);
    // const auto passwd = getPasswd("abcde", 100000000000060, 8);
    std::cout << std::format("Solution is {}", passwd) << std::endl;
    return EXIT_SUCCESS;
}
