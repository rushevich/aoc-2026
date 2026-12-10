#include "day7_common.hpp"

#include <cstddef>
#include <print>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

struct System {
    std::unordered_map<std::string, std::size_t> index;
    std::vector<std::vector<double>> rows;
    std::size_t vars {};
};

template <typename... Fs> struct visitor : Fs... {
    using Fs::operator()...;
};

template <typename... Fs> visitor(Fs...) -> visitor<Fs...>;

inline auto build_system() -> System {
    System sys;

    std::vector<ParseResult> parsed;
    parsed.reserve(1000);

    std::istringstream iss { input };
    std::string line;

    while (std::getline(iss, line)) {
        if (!line.empty()) {
            parsed.push_back(parse_line(std::move(line)));
        }
    }

    const auto intern = [&](std::string id) { sys.index.try_emplace(id, size(sys.index)); };

    for (const auto& [loc, id] : parsed) {
        intern(id);
        if (const auto* val = std::get_if<Offset>(&loc)) {
            intern(val->from);
        } else if (const auto* val = std::get_if<Between>(&loc)) {
            intern(val->id1);
            intern(val->id2);
        }
    }

    /* Now we have to create the rows */
    const auto N = sys.vars = size(sys.index);

    for (const auto& [loc, id] : parsed) {
        std::vector<double> row(N + 2);
        const auto col = sys.index[id];
        /* At: S = x, y */
        /* Offset = S - M = dx, dy */
        /* Between = S = (M + A) / 2 ==> 2S - M - A = 0  */

        std::visit(visitor { [&](const Point& p) {
                                row[col] += 1;
                                row[N] = p.x;
                                row[N + 1] = p.y;
                            },
                             [&](const Offset& o) {
                                 row[col] += 1;
                                 row[sys.index[o.from]] -= 1;
                                 row[N] = o.dx;
                                 row[N + 1] = o.dy;
                             },
                             [&](const Between& b) {
                                 row[col] += 2;
                                 row[sys.index[b.id1]] -= 1;
                                 row[sys.index[b.id2]] -= 1;
                             } },
                   loc);
        sys.rows.push_back(std::move(row));
    }

    return sys;
}

constexpr double eps = 1e-9;

[[nodiscard]] inline auto reduce(System& sys) -> std::vector<std::optional<std::size_t>> {
    auto& m = sys.rows;
    const auto width = sys.vars + 2;

    std::vector<std::optional<std::size_t>> pivot_row(sys.vars);

    std::size_t r {};
    for (std::size_t col {}; col < sys.vars && r < size(m); ++col) {

        auto best = r;
        for (auto i { r + 1 }; i < size(m); ++i) {
            if (std::abs(m[i][col]) > std::abs(m[best][col])) {
                best = i;
            }
        }

        /* Leave pivot_row[col] as a free variable (std::nullopt) */
        if (std::abs(m[best][col]) < eps) {
            continue;
        }

        std::swap(m[r], m[best]);

        const auto pivot = m[r][col];

        /* Divide the row, we need pivot = 1 */
        for (auto j = col; j < width; ++j) {
            m[r][j] /= pivot;
        }

        for (std::size_t i_r {}; i_r < size(m); ++i_r) {
            const auto f = m[i_r][col];
            if (i_r == r || std::abs(f) < eps) {
                continue;
            }

            for (auto j = col; j < width; ++j) {
                m[i_r][j] -= f * m[r][j];
            }
        }
        pivot_row[col] = r++;
    }
    return pivot_row;
}

auto get_password() {
    auto sys = build_system();
    auto pivots = reduce(sys);

    auto& shovel_pivot = sys.rows[pivots[sys.index["SHOVEL"]].value()];
    const auto p1 = std::pair { shovel_pivot[sys.vars], shovel_pivot[sys.vars + 1] };
    std::println("p1: {}", p1);

    const auto& x_pivot = sys.rows[pivots[sys.index["X"]].value()];
    const auto p2 = std::pair { x_pivot[sys.vars], x_pivot[sys.vars + 1] };
    std::println("p2: {}", p2);
}

auto main() -> int { get_password(); }
