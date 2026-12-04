#pragma once
#include <fstream>
#include <iostream>
#include <tuple>
#include <vector>

inline std::tuple<std::vector<int>, std::vector<int>> parse_input(const char* filename) {
    std::ifstream in { filename };
    if (!in) {
        std::cerr << filename << " failed to open.\n";
        exit(EXIT_FAILURE);
    }

    std::vector<int> output;
    output.reserve(1000);
    std::vector<int> frequencies(1000);
    int number {};
    while (in >> number) {
        if (frequencies[number] == 0) {
            output.push_back(number);
        }
        ++frequencies[number];
    }

    return { output, frequencies };
}
