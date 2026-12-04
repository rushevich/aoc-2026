#pragma once
#include <array>
#include <string_view>
#include <tuple>
#include <utility>

constexpr char input[] = {
#embed "day3.in"
};

consteval auto count_lines() -> std::tuple<std::size_t, std::size_t, std::size_t> {
    const auto N { sizeof(input) };
    std::size_t newlines {};
    std::size_t line_length {};
    std::size_t tree_count {};
    for (std::size_t i {}; i < N; ++i) {
        if (input[i] == '\n') {
            ++newlines;
            if (line_length == 0) {
                line_length = i;
            }
        }
        tree_count += input[i] == '#';
    }
    return { newlines, line_length, tree_count };
}

inline constexpr auto details = count_lines();
inline constexpr auto newline_count = std::get<0>(details);
inline constexpr auto line_length = std::get<1>(details);
inline constexpr auto tree_count = std::get<2>(details);

inline constexpr auto data = [] consteval {
    std::array<std::string_view, newline_count> arr {};

    auto* cur_it = input;
    for (auto& sv : arr) {
        sv = std::string_view(cur_it, cur_it + line_length);
        cur_it += line_length + 1;
    }

    return arr;
}();

struct Tree {
    std::ptrdiff_t x {};
    std::ptrdiff_t y {};
};

inline constexpr auto trees = [] consteval {
    std::array<Tree, tree_count> trees {};
    std::size_t t {};
    for (std::size_t y {}; y < newline_count; ++y) {
        for (std::size_t x {}; x < line_length; ++x) {
            if (data[y][x] == '#') {
                trees[t].x = x;
                trees[t].y = y;
                ++t;
            }
        }
    }
    return trees;
}();
