#include "day4_common.hpp"

#include <algorithm>
#include <iostream>
#include <vector>
const auto required_instructions = [](const Barcode& bc) -> int {
    auto [code, prefix_length] = bc;
    if (prefix_length < 2) {
        return 1;
    }
    const auto code_length = std::ssize(code);
    for (; prefix_length < code_length; ++prefix_length) {
        std::vector<char> current_code(prefix_length, '?');
        bool ok { true };
        for (std::ptrdiff_t i {}; i < code_length; ++i) {
            auto& code_ch = current_code[i % prefix_length];
            if (code[i] == '?') {
                continue;
            }
            if (code_ch == '?') {
                code_ch = code[i];
            } else if (code_ch != code[i]) {
                ok = false;
                break;
            }
        }
        if (ok) {
            return prefix_length;
        }
    }
    return static_cast<int>(code_length); /* if we reach this, we know we have to use an
                                          instruction for every letter */
};

constexpr auto solve_part1() -> std::pair<int, int> {

    int total_instruction_count {};
    int max_instruction_count {};
    std::ranges::for_each(data,
                          [&total_instruction_count, &max_instruction_count](const Barcode& bc) {
                              const int instructions = required_instructions(bc);
                              total_instruction_count += instructions;
                              max_instruction_count = std::max(max_instruction_count, instructions);
                          });

    return { total_instruction_count, max_instruction_count };
}
constexpr auto [part1_answer, max_instr] = solve_part1();

constexpr auto solve_part2() -> int {
    auto sv = std::string_view { merged_data.data(), std::size(merged_data) };
    return required_instructions(Barcode { .sv = sv, .unique_count = max_instr });
}

constexpr auto part2_answer = solve_part2();

auto main() -> int {
    std::cout << part1_answer << '\n';
    std::cout << part2_answer << '\n';
}
