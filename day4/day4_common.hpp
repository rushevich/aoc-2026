#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <string_view>
#include <tuple>

constexpr char input[] = {
#embed "day4.in"
};

inline constexpr auto colors = std::array { 'r', 'o', 'y', 'g', 'b', 'v' };

inline constexpr auto input_size = sizeof(input); /* char = 1 byte */

inline constexpr auto input_end = input + input_size;

consteval auto get_details() -> std::tuple<std::ptrdiff_t> {
    const std::ptrdiff_t newline_count = std::ranges::count(input, '\n');
    return { newline_count };
}

constexpr auto [newline_count] = get_details();

struct Barcode {
    std::string_view sv;
    std::ptrdiff_t unique_count {}; /* count of unique colors */
};

constexpr auto count_unique_colors(auto sv) -> std::ptrdiff_t {
    std::array<int, std::size(colors)> freqs {};
    std::ranges::for_each(sv, [&freqs](char c) mutable {
        auto it = std::ranges::find(colors, c);
        if (it != std::end(colors)) {
            ++freqs[it - std::begin(colors)];
        }
    });
    return static_cast<std::ptrdiff_t>(std::ranges::count_if(freqs, [](int f) { return f > 0; }));
}

inline constexpr auto data = [] consteval {
    std::array<Barcode, newline_count> arr {};
    auto* it = input;
    for (auto& [sv, unique_count] : arr) {
        const auto next_end = std::ranges::find(it, input_end, '\n');
        sv = std::string_view { it, next_end };
        it = next_end + 1;
        unique_count = count_unique_colors(sv);
    }

    return arr;
}();

inline constexpr auto merged_data = [] consteval {
    std::array<char, input_size - newline_count> arr {};
    auto* it = input;
    std::ptrdiff_t arr_i {};
    while (it != input_end) {
        if (*it == '\n') {
            ++it;
            continue;
        }
        arr[arr_i++] = *(it++);
    }
    return arr;
}();
