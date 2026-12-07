#pragma once

#include <functional>
#include <sstream>
#include <string>

inline constexpr char inp[] = {
#embed "day6.in"
};

/* Decrement input numbers by 1 */

inline const auto adj_list = std::invoke([] {
    std::vector<std::vector<int>> output;

    std::istringstream iss { inp };
    std::string line;

    const auto parse_list = [](auto& list, std::istringstream& line_ss) {
        int from {};
        if (!(line_ss >> from)) {
            return;
        }

        --from; /* 0-based */
        if (from >= std::ssize(list)) {
            list.resize(from + 1);
        }

        char delim {}; /* for '-' and ',' */
        line_ss >> delim;

        int neighbor {};
        while (line_ss >> neighbor) {
            --neighbor;
            if (neighbor >= std::ssize(list)) {
                list.resize(neighbor + 1);
            }
            list[from].push_back(neighbor);
            list[neighbor].push_back(from);
            line_ss >> delim;
        }
    };

    while (std::getline(iss, line)) {
        std::istringstream line_ss { line };
        parse_list(output, line_ss);
    }

    return output;
});
