#include "day3_common.hpp"

#include <iostream>
#include <string>
#include <utility>
#include <vector>

static constexpr auto TREE = '#';
constexpr auto M = std::ssize(data);
constexpr auto N = std::ssize(data[0]);

consteval auto solve_part1() -> int {

    const auto count_sq_aligned
        = [](const auto& data, const auto r_start, const auto c_start) -> int {
        int count {};
        for (std::ptrdiff_t r { r_start + 1 }, c { c_start + 1 }; r < M && c < N; ++r, ++c) {
            count += (data[r][c_start] == TREE && data[r_start][c] == TREE && data[r][c] == TREE);
        }
        return count;
    };

    int square_count {};
    for (std::ptrdiff_t r {}; r < M; ++r) {
        for (std::ptrdiff_t c {}; c < N; ++c) {
            if (data[r][c] != '#')
                continue;
            square_count += count_sq_aligned(data, r, c);
        }
    }
    return square_count;
}

consteval auto solve_part2() -> int {
    int square_count {};
    const auto is_tree = [](const auto x, const auto y) -> bool {
        return x >= 0 && y >= 0 && x < N && y < M && data[y][x] == TREE;
    };
    for (std::size_t i {}; i < std::size(trees); ++i) {
        for (std::size_t j {}; j < std::size(trees); ++j) {
            if (i == j) {
                continue;
            }
            const auto& [x_1, y_1] = trees[i];
            const auto& [x_2, y_2] = trees[j];
            const auto d_x = x_1 - x_2;
            const auto d_y = y_1 - y_2;

            const auto x_3 = x_1 - d_y, y_3 = y_1 + d_x;
            const auto x_4 = x_2 - d_y, y_4 = y_2 + d_x;
            if (is_tree(x_3, y_3) && is_tree(x_4, y_4)) {
                ++square_count;
            }
        }
    }
    return square_count / 4;
}

constexpr auto part1_result = solve_part1();
constexpr auto part2_result = solve_part2();

auto main() -> int {
    std::cout << part1_result << '\n';
    std::cout << part2_result << '\n';
}
