#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

// Every item can be selected at most once. O(items*capacity) time.
// Weights and capacity are nonnegative; accumulated values must fit long long.
long long knapsack(const std::vector<int>& weights, const std::vector<int>& values, int capacity) {
    if (weights.size() != values.size() || capacity < 0) {
        throw std::invalid_argument("Invalid item lists or capacity");
    }
    std::vector<long long> best(static_cast<std::size_t>(capacity) + 1);
    for (std::size_t i = 0; i < weights.size(); ++i) {
        if (weights[i] < 0) {
            throw std::invalid_argument("Negative item weight");
        }
        // Descending capacities keep the current item from being reused.
        for (int available = capacity; available >= weights[i]; --available) {
            best[available] = std::max(best[available], best[available - weights[i]] + values[i]);
        }
    }
    return best[capacity];
}

int main() {
    std::cout << knapsack({2, 3, 4, 5}, {3, 4, 5, 6}, 5) << '\n';
    return 0;
}
