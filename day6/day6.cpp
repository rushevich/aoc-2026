#include "day6_common.hpp"

#include <algorithm>
#include <cassert>
#include <print>
#include <queue>
#include <ranges>

auto solve_part1() -> int {
    const auto some_corner = std::ranges::find(
        adj_list, 2, [](const auto& neighbors) { return std::ssize(neighbors); });
    assert(some_corner != end(adj_list));
    struct TraverseState {
        int d {};
        int n1 {};
        int n2 {};
    };
    const int start
        = std::ranges::distance(std::begin(adj_list), some_corner); /* the index of this corner */

    TraverseState cur { .d = start, .n1 = adj_list[start][0], .n2 = adj_list[start][1] };

    /* In-param */
    const auto next_diag = [](TraverseState& state) -> void {
        auto next_diag = std::ranges::find_if(adj_list[state.n1], [&state](auto& neighbor) {
            return neighbor != state.d && std::ranges::contains(adj_list[state.n2], neighbor);
        });
        assert(next_diag != end(adj_list[state.n1]));

        state.d = *next_diag;
        if (std::size(adj_list[state.d]) == 2) {
            state.n1 = state.n2 = -1; /* Done! */
            return;
        }
        auto next_neighbors = adj_list[state.d] | std::views::filter([&state](int neighbor) {
                                  return neighbor != state.n1 && neighbor != state.n2;
                              })
                              | std::ranges::to<std::vector<int>>();
        assert(std::size(next_neighbors) == 2);
        state.n1 = next_neighbors[0];
        state.n2 = next_neighbors[1];
    };

    std::vector<int> traversal { cur.d };
    traversal.reserve(251);
    for (;;) {
        next_diag(cur);
        traversal.push_back(cur.d);
        if (cur.n1 == -1) {
            break;
        }
    }

    return traversal[std::size(traversal) / 2] + 1; /* restore the 1-indexing */
}

auto solve_part2() -> std::pair<int, int> {
    const auto some_corner = std::ranges::find(
        adj_list, 2, [](const auto& neighbors) { return std::ssize(neighbors); });

    assert(some_corner != end(adj_list));

    const int start
        = std::ranges::distance(std::begin(adj_list), some_corner); /* the index of this corner */

    /* First, find some other corner */
    const auto bfs = [](int start) {
        std::vector<int> dist(std::size(adj_list), -1);
        dist[start] = 0;
        std::queue<int> bfs;
        bfs.push(start);
        while (!bfs.empty()) {
            auto v = bfs.front();
            bfs.pop();
            for (auto ne : adj_list[v]) {
                if (dist[ne] != -1) {
                    continue;
                }
                bfs.push(ne);
                dist[ne] = dist[v] + 1;
            }
        }
        return dist;
    };

    auto first_corner_dist = bfs(start);

    auto filtered = std::views::iota(0, ssize(adj_list)) | std::views::filter([start](int v) {
                        return ssize(adj_list[v]) == 2 && v != start;
                    });

    const auto second_corner = std::ranges::min(
        filtered, {}, [&first_corner_dist](int v) { return first_corner_dist[v]; });

    auto second_corner_dist = bfs(second_corner);

    const auto side_length = first_corner_dist[second_corner];

    const auto calc_pos = [&first_corner_dist, &second_corner_dist, side_length](int id) {
        const auto col = (first_corner_dist[id] - second_corner_dist[id] + (side_length - 1)) / 2;
        return std::pair { first_corner_dist[id] - col, col };
    };

    const auto loc_1 = std::pair { 47, 30 };
    const auto loc_2 = std::pair { 29, 59 };
    const auto loc_3 = std::pair { 56, 35 };

    struct Transformation {
        int sign_r {};
        int sign_c {};
        bool swap {};
    };

    constexpr std::array<Transformation, 8> transformations { {
        { .sign_r = 1, .sign_c = 1, .swap = false },
        { .sign_r = 1, .sign_c = -1, .swap = false },
        { .sign_r = -1, .sign_c = 1, .swap = false },
        { .sign_r = -1, .sign_c = -1, .swap = false },
        { .sign_r = 1, .sign_c = 1, .swap = true },
        { .sign_r = 1, .sign_c = -1, .swap = true },
        { .sign_r = -1, .sign_c = 1, .swap = true },
        { .sign_r = -1, .sign_c = -1, .swap = true },
    } };

    const auto apply = [](const auto& transformation, const auto& coords) {
        std::pair<int, int> transformed { coords };
        transformed.first *= transformation.sign_r;
        transformed.second *= transformation.sign_c;
        if (transformation.swap) {
            std::swap(transformed.first, transformed.second);
        }
        return transformed;
    };

    const auto offset
        = [&calc_pos, &apply](const auto& transformation, int id, const auto& target) {
              const auto [r, c] = apply(transformation, calc_pos(id));
              return std::pair { target.first - r, target.second - c };
          };

    auto found = std::ranges::find_if(
        transformations, [&offset, &loc_1, &loc_2, &loc_3](const auto& transformation) -> bool {
            const auto expected = offset(transformation, 0, loc_1);
            return offset(transformation, 1, loc_2) == expected
                   && offset(transformation, 2, loc_3) == expected;
        });
    assert(found != end(transformations));

    const auto [dr, dc] = offset(*found, 0, loc_1);
    const auto [r, c] = apply(*found, calc_pos(2025));
    return { r + dr, c + dc };
}

auto main() -> int {
    std::println("p1: {}", solve_part1());

    std::println("p2: {}", solve_part2());
}
