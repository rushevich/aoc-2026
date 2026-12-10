#pragma once
#include <sstream>
#include <string>
#include <string_view>
#include <utility>

struct Details {
    std::string seed;
    std::size_t start_point {}; /* Password starts at this point */
    std::size_t length {};      /* Password is this long */
};

constexpr char input[] = {
#embed "day8.in"
};

constexpr auto input_view = std::string_view(input, sizeof(input));

inline auto parse_input() -> Details {
    Details out;
    std::istringstream iss { std::string(input_view) };

    std::string line;
    std::string token;

    {
        std::getline(iss, line);
        std::istringstream iss { std::move(line) };
        iss >> token >> out.seed;
    }

    {
        std::getline(iss, line);
        std::istringstream line_iss { std::move(line) };
        line_iss >> token >> token >> out.start_point;
        --out.start_point;
    }
    {

        std::getline(iss, line);
        std::istringstream line_iss { std::move(line) };
        line_iss >> token >> token >> out.length;
    }
    return out;
}

const auto details = parse_input();
