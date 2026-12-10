#include "day8_common.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <print>
#include <ranges>
auto get_password() -> std::string {
    std::string out = details.seed;
    out.reserve(10000);

    const auto length_needed = details.start_point + details.length + 1;

    std::size_t sz { size(out) };
    std::size_t cur_N { 1 };
    while (sz <= length_needed) {
        sz += cur_N;
        std::string_view segment { out.data() + cur_N - 1, cur_N };
        for (char c : segment | std::views::reverse) {
            out.push_back(c);
        }
        ++cur_N;
    }

    return out;
}

const auto pass = get_password();

auto solve_p1() -> std::string_view {
    return { pass.data() + details.start_point, details.length };
}

auto triangular_num(long long num) -> long long { return (num * (num + 1)) / 2; }

auto adjust_seg(long long seg, long long reference) {
    while (triangular_num(seg + 1) <= reference) {
        ++seg;
    }
    while (triangular_num(seg) > reference) {
        --seg;
    }
    return seg;
}

auto find_root(long long index) -> char {
    const long long L = size(details.seed);
    while (index >= L) {
        const auto offset_index = index - L;
        const auto seg = adjust_seg(
            static_cast<long long>(std::floor((std::sqrt(8 * offset_index + 1) - 1) / 2)),
            offset_index);
        const auto offset_in_seg = offset_index - triangular_num(seg);

        index = 2 * seg - offset_in_seg;
    }
    return details.seed[index];
}

auto solve_p2() -> std::string {
    std::string out(details.length, ' ');
    long long i = details.start_point + 100'000'000'000'000;
    std::ranges::for_each(out, [&](auto& c) { c = find_root(i++); });
    return out;
}

auto main() -> int {
    const auto p1 = solve_p1();
    assert(size(p1) == details.length);
    std::println("part 1 password: {}", solve_p1());

    std::println("p2: {}", solve_p2());
    return 0;
}
