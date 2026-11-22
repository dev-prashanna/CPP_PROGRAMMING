#include <iostream>
#include <utility>
#include <vector>

// Return [first index >= target, first index > target) in a sorted array.
std::pair<std::size_t, std::size_t> equalRange(const std::vector<int>& values, int target) {
    std::size_t low = 0;
    std::size_t high = values.size();
    while (low < high) {
        const auto middle = low + (high - low) / 2;
        if (values[middle] < target) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    const auto first = low;
    high = values.size();
    while (low < high) {
        const auto middle = low + (high - low) / 2;
        if (values[middle] <= target) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return {first, low};
}

int main() {
    const auto [first, afterLast] = equalRange({1, 2, 2, 2, 4, 7}, 2);
    std::cout << first << ' ' << afterLast << '\n';
    return 0;
}
