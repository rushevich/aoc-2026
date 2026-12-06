#include <algorithm>
#include <array>
#include <cassert>
#include <span>
#include <variant>

constexpr char data[] = {
#embed "day5.in"
};

struct Screen {
    int number {};
};

struct Append {
    int x {};
};

struct Multiply {
    int x {};
};

struct Divide {
    int x {};
};

struct Remap {
    int from {};
    int to {};
};

struct ToOctal {};

struct Backspace {};

static_assert(sizeof("[0->3]") - 1 == 6);
using Instruction = std::variant<Append, Multiply, Divide, Remap, ToOctal, Backspace>;

inline constexpr auto instr_count = std::ranges::count(data, '[');

inline auto parse_instruction(std::span<const char> bytes) -> Instruction {

    const auto N = std::size(bytes);

    assert(N > 2);

    if (bytes[1] == 'b') {
        return { Backspace {} };
    } else if (bytes[1] == 'o') {
        return { ToOctal {} };
    } else if (N == 6) {
        return { Remap { .from = bytes[1] - '0', .to = bytes[4] - '0' } };
    } else if (N == 3) {
        return { Append { .x = bytes[1] - '0' } };
    } else if (bytes[1] == '*') {
        return { Multiply { .x = bytes[2] - '0' } };
    } else if (bytes[1] == '/') {
        return { Divide { .x = bytes[2] - '0' } };
    }
    assert(false && "wtf bro");
}

inline const auto instructions = [] {
    std::array<Instruction, instr_count> instructions {};

    auto it = std::ranges::find(data, '[');
    std::size_t i {};
    while (it != std::end(data)) {
        auto close = std::ranges::find(it, std::end(data), ']');
        instructions[i++] = parse_instruction({ it, close + 1 });
        it = std::find(close + 1, std::end(data), '[');
    }

    return instructions;
}();
