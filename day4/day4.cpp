#include "day4_common.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

consteval auto solve_part1() -> int {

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

    int total_instruction_count {};
    std::ranges::for_each(data,
                          [&total_instruction_count, &required_instructions](const Barcode& bc) {
                              total_instruction_count += required_instructions(bc);
                          });

    return total_instruction_count;
}

consteval auto solve_part2() -> int { return 0; }

inline constexpr auto part1_answer = solve_part1();
inline constexpr auto part2_answer = solve_part2();

auto main() -> int {
    const auto code1 = data[0];

    std::cout << part1_answer << '\n';
}
