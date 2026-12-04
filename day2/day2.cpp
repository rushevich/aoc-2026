#include "day2_common.hpp"

auto solve_part1(const auto& program) -> void {
    /*
     * We can use a lookup table that maps current position to an array that gives the distance
     * traveled to the destination so say we have current = 'r' and dest = 'y' then we can do
     * lut[current] -> array, then array[dest] = 2 distance travelled
     */

    char current { 'r' };
    long long distance_traveled {};
    for (auto dest : program) {
        distance_traveled += calculate_dist(current, dest);
        current = dest;
    }
    std::cout << "Part 1: The robot travelled " << distance_traveled << " units.\n";
    /* Answer was 3665 */
}

auto solve_part2(const auto& program) -> void {
    /*
     * We can serialize the input program into a frequency array / map, then reconstruct an optimal
     * program by selecting the next destination which gives the largest distance.
     * We need to make sure to update the position at each step with the selected destination, and
     * decrement the frequency as well.
     */
    const auto to_frequency_map = [](const auto& program) -> ColorMap {
        ColorMap map;
        for (auto color : program) {
            ++map[color];
        }
        return map;
    };

    /* Returns the best next destination given the current color, and the available colors */
    const auto best_destination = [](const auto& freq_map, char from) {
        std::pair<char, int> best { -1, -1 };
        for (char dest : colors) {
            if (freq_map[dest] == 0)
                continue;
            const bool better = calculate_dist(from, dest) > best.second;
            if (best.second == -1 || better) {
                best = { dest, calculate_dist(from, dest) };
            }
        }
        return best;
    };
    auto freqs = to_frequency_map(program);
    char current { 'r' };
    long long distance_traveled {};
    for (std::size_t count {}; count < std::size(program); ++count) {
        const auto [best_dest, best_dist] = best_destination(freqs, current);
        --freqs[best_dest];
        distance_traveled += best_dist;
        current = best_dest;
    }

    std::cout << "Part 2: The robot travelled " << distance_traveled << " units.\n";
}

int main() {
    auto program = parse_input("day2.in");

    solve_part1(program);
    solve_part2(program);
}
