#include <vector>

constexpr char data = {
#embed "day5.in"
};

struct Screen {
    std::vector<int> digits;
    int number {};
};

struct Append {
    int x {};
};

struct Mul {
    int x {};
};

struct Div {
    int x {};
};

struct Remap {
    int from {};
    int to {};
};

struct ToOctal {};

struct Backspace {};
