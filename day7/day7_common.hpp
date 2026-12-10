#pragma once
#include <functional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

constexpr char input[] = {
#embed "day7.in"
};

struct Point {
    int x {};
    int y {};
};

struct Offset {
    std::string from {};
    int dx {};
    int dy {};
};

struct Between {
    std::string id1 {};
    std::string id2 {};
};

using Loc = std::variant<Point, Offset, Between>;

struct ParseResult {
    Loc loc;
    std::string id {};
};

inline auto parse_line(std::string line) -> ParseResult {
    std::string subject;
    std::istringstream line_iss { line };

    std::string delim;

    line_iss >> subject;
    if (line.contains("from")) {
        /* ex. QS is -230,-89 from BKV */
        Offset off {};
        char comma {};

        line_iss >> delim >> off.dx >> comma >> off.dy >> delim >> off.from;
        return ParseResult { .loc = { off }, .id = std::move(subject) };
    } else if (line.contains("between")) {
        /* ex. HRTN is between KFDRN and PPH */
        Between between {};

        line_iss >> delim >> delim >> between.id1 >> delim >> between.id2;
        return ParseResult { .loc = { between }, .id = std::move(subject) };
    } else {
        /* ex. JT is at 12301,13699 */
        Point at {};
        char comma {};

        line_iss >> delim >> delim >> at.x >> comma >> at.y;
        return ParseResult { .loc = { at }, .id = std::move(subject) };
    }
}
