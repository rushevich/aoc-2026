#include "day1_common.hpp"

#include <algorithm>
#include <iostream>
#include <ranges>
#include <tuple>
static constexpr size_t NUM_IDS = 3;

int main() {
    auto [IDs, ID_frequencies] = parse_input("day1.in");

    auto freq_proj = [&ID_frequencies](int id) { return ID_frequencies[id]; };

    /*  Part 1  */
    std::ranges::nth_element(IDs, std::begin(IDs) + NUM_IDS, std::greater<int> {}, freq_proj);
    std::cout << "Part 1 Answer: " << IDs[0] * IDs[1] * IDs[2] << '\n';

    /*  Part 2  */
    std::ranges::nth_element(IDs, std::begin(IDs) + NUM_IDS, std::less<int> {}, freq_proj);
    std::cout << "Part 2 Answer: " << IDs[0] * IDs[1] * IDs[2] << '\n';

    return 0;
}
