#pragma once
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>

static constexpr auto colors = std::array { 'r', 'o', 'y', 'g', 'b', 'v' };

static constexpr int n_colors = std::size(colors);

static constexpr auto valid_color(char color) -> std::size_t {
    return std::ranges::find(colors, color) != std::end(colors);
}

constexpr auto color_to_index(char color) -> int {
    if (!valid_color(color)) {
        throw std::invalid_argument("Invalid color passed.");
    }
    switch (color) {
    case 'r':
        return 0;
    case 'o':
        return 1;
    case 'y':
        return 2;
    case 'g':
        return 3;
    case 'b':
        return 4;
    case 'v':
        return 5;
    default:
        std::unreachable();
    }
}

inline auto calculate_dist(char from, char to) -> int {
    const auto from_idx = color_to_index(from);
    const auto to_idx = color_to_index(to);
    if (to_idx > from_idx) {
        return to_idx - from_idx;
    }
    return to_idx + n_colors - from_idx;
}

struct ColorMap {
    std::array<int, 6> data {};
    auto operator[](char color) -> int& { return data[color_to_index(color)]; }
    auto operator[](char color) const -> const int& { return data[color_to_index(color)]; }
};

inline std::vector<char> parse_input(const char* filename) {
    std::ifstream in { filename };
    if (!in) {
        std::cerr << "failed to open file: " << filename << '\n';
        std::exit(EXIT_FAILURE);
    }

    std::vector<char> output;
    output.reserve(1000);
    char ch {};
    while (in >> ch) {
        output.push_back(ch);
    }
    return output;
}
