#include "day5_common.hpp"

#include <algorithm>
#include <print>
#include <ranges>
#include <string>
#include <unordered_set>

template <typename... Fs> struct visitor : Fs... {
    using Fs::operator()...;
};

template <typename... Fs> visitor(Fs...) -> visitor<Fs...>;

auto solve() -> int {
    Screen screen;

    std::unordered_set<int> distinct_numbers;

    const auto apply_app = [&screen](Append a) {
        screen.number *= 10;
        screen.number += a.x;
    };

    const auto apply_mul = [&screen](Multiply m) { screen.number *= m.x; };

    const auto apply_div = [&screen](Divide d) { screen.number /= d.x; };

    const auto apply_remap = [&screen](Remap r) {
        const auto& [from, to] = r;
        auto digits = std::to_string(screen.number);
        int new_num {};
        for (auto c : digits) {
            int dig = c - '0';
            dig = (dig == from) ? to : dig;
            new_num = new_num * 10 + dig;
        }
        screen.number = new_num;
    };

    const auto apply_oct = [&screen](ToOctal) {
        std::string oct_digits = std::format("{:o}", screen.number);
        screen.number = std::stoi(oct_digits, 0, 10);
    };

    const auto apply_bksp = [&screen](Backspace) { screen.number /= 10; };

    visitor v {
        apply_app, apply_mul, apply_div, apply_remap, apply_oct, apply_bksp,
    };

    const auto process
        = [&distinct_numbers, &screen, &v](this auto& backtrack, int instr_used = 0) -> void {
        if (instr_used == 3) {
            distinct_numbers.insert(screen.number);
            return;
        }
        for (const auto& instr : instructions) {
            const int prior_value = screen.number;
            std::visit(v, instr);
            backtrack(instr_used + 1);
            screen.number = prior_value;
        }
    };

    process();
    return std::ranges::fold_left(distinct_numbers, 0, std::plus<> {});
}

auto solvep2() -> int {
    Screen screen;
    const auto apply_app = [&screen](Append a) {
        screen.number *= 10;
        screen.number += a.x;
    };

    const auto apply_mul = [&screen](Multiply m) { screen.number *= m.x; };

    const auto apply_div = [&screen](Divide d) { screen.number /= d.x; };

    const auto apply_remap = [&screen](Remap r) {
        const auto& [from, to] = r;
        auto digits = std::to_string(screen.number);
        int new_num {};
        for (auto c : digits) {
            int dig = c - '0';
            dig = (dig == from) ? to : dig;
            new_num = new_num * 10 + dig;
        }
        screen.number = new_num;
    };

    const auto apply_oct = [&screen](ToOctal) {
        std::string oct_digits = std::format("{:o}", screen.number);
        screen.number = std::stoi(oct_digits, 0, 10);
    };

    const auto apply_bksp = [&screen](Backspace) { screen.number /= 10; };

    visitor v {
        apply_app, apply_mul, apply_div, apply_remap, apply_oct, apply_bksp,
    };

    std::unordered_set<int> part2_result;
    const auto process2 = [&screen, &part2_result, v](this auto& backtrack) {
        if (part2_result.contains(screen.number) || screen.number >= 10000)
            return;
        part2_result.insert(screen.number);
        for (const auto& instr : instructions) {
            const int prior_value = screen.number;
            std::visit(v, instr);
            backtrack();
            screen.number = prior_value;
        }
    };

    process2();
    return std::ranges::fold_left(part2_result, 0, std::plus<> {});
}

auto main() -> int { std::println("p1: {}, p2: {}", solve(), solvep2()); }
