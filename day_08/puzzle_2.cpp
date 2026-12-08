#include <filesystem>
#include <fstream>
#include <iostream>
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

// class Buffer
//{
//     private:
//         char mem[10000];
// };

std::string getString(const std::string& seed, size_t start, const size_t len) {
    std::string ret = seed;
    size_t maxSteps{};
    for (size_t len_t = ret.size(); len_t < (start + len); ++maxSteps) {
        len_t += maxSteps;
    }
    // const size_t maxLen = maxSteps * 2;

    for (size_t step{}; step < maxSteps /* (step + ret.size()) < (start + len)*/; ++step) {
        std::cout << "Step: " << std::to_string(step) << " str: " << ret << std::endl;
        const size_t len_t = step + 1;
        std::vector<char> buf_t;
        std::reverse_copy(std::begin(ret), std::begin(ret) + len_t, std::back_inserter(buf_t));
        for (const char c : buf_t) {
            // if (ret.size() < (maxSteps + len)) {
            ret += c;
            //}
        }
        if ((step + 1) == maxSteps) {
            std::cout << ret << " step: " << std::to_string(step) << std::endl;
            // std::string ret_t = ret.substr(step - len, len);
            std::string ret_t = ret.substr(start - 1, len);
            std::cout << "substr: " << ret_t << std::endl;
            // TODO Eero: for (size_t s{}, e = ret_t.size() - 1; s < e; ++s, --e) {
            // TODO Eero:     std::swap(ret_t[s], ret_t[e]);
            // TODO Eero: }
            return ret_t;
        }
        // if ((step + 1 + ret.size()) >= (start + len)) {
        // if ((step + 1) == maxSteps) {
        //    //  std::cout << "ERASING step: " << std::to_string(step) << std::endl;
        //    const size_t s_t = start - step - 1;
        //    try {
        //        ret.erase(0, s_t);
        //    } catch (const std::out_of_range& r) {
        //        std::cout << "Exception Second erase" << std::endl;
        //    }
        //    break;
        //} else {
        ret.erase(0, 1);
        start -= 1;
        //}
    }

    return ret;
}

// size_t getStep

char getChar(const std::string& seed, const size_t idx) {
    // std::cout << "Searhing idx: " << std::to_string(idx) << std::endl;
    if (idx < seed.size()) {
        // std::cout << "FOUND: " << seed.at(idx) << std::endl;
        return seed.at(idx);
    }

    for (size_t step{1}, len = seed.size(); step < UINT16_MAX; ++step) {
        len += step;
        if (idx < len) {
            // std::cout << "Searching step: " << std::to_string(step)
            //           << " len: " << std::to_string(len) << ", idx: " << std::to_string(idx)
            //           << std::endl;
            return getChar(seed, step - 1 + (len - 1 - idx));
        }
    }
    std::cout << "ERROR in getChar" << std::endl;
    return '0';
}

std::string getPasswd(const std::string& seed, const size_t start, const size_t len) {
    // const auto str = getString(seed, start, len);
    std::string str;
    for (size_t i{}; i < len; ++i) {
        str += getChar(seed, start - 1 + i);
    }
    // return str.substr(0, len);
    return str;
}

int main(int argc, char* argv[]) {
    // const auto input = readInput();
    // std::cout << input;
    const auto passwd = getPasswd("gwqjhscr", 1591, 16);
    // const auto passwd = getPasswd("abcde", 60, 8);
    //  const auto passwd = getPasswd("abcde", 6, 3);
    std::cout << std::format("Solution is {}", passwd) << std::endl;
    return EXIT_SUCCESS;
}
