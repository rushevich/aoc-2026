#include <cstddef>
#include <functional>
constexpr char input[] = {
#embed "day9.in"
};

constexpr auto N_columns = std::invoke([] constexpr -> std::size_t {
    auto cur = input;
    std::size_t len {};
    while (*cur != '\n') {
        ++len;
        ++cur;
    }
    return len;
});

constexpr auto N_rows = std::invoke([] constexpr -> std::size_t {
    std::size_t lines {};
    auto cur = input;
    while (cur != input + sizeof(input)) {
        if (*cur == '\n') {
            ++lines;
        }
        ++cur;
    }
    return lines;
});

constexpr auto grid = std::invoke([] constexpr {
    std::array<std::array<char, N_columns>, N_rows> out {};
    std::size_t r {};
    std::size_t c {};
    auto cur = input;
    while (cur != input + sizeof(input)) {
        if (*cur == '\n') {
            ++r;
            c = 0;
        } else {
            out[r][c] = *cur;
            ++c;
        }
        ++cur;
    }
    return out;
});
