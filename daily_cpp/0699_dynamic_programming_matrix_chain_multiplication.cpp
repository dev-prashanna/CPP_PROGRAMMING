#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

// A_i has dimensions[i] rows and dimensions[i+1] columns.
// Positive dimensions; costs must fit long long. O(n^3) time, O(n^2) space.
long long matrixChainCost(const std::vector<int>& dimensions) {
    for (int dimension : dimensions) {
        if (dimension <= 0) {
            throw std::invalid_argument("Matrix dimensions must be positive");
        }
    }
    if (dimensions.size() < 2) {
        return 0;
    }
    const auto count = dimensions.size() - 1;
    std::vector<std::vector<long long>> cost(count, std::vector<long long>(count));
    for (std::size_t length = 2; length <= count; ++length) {
        for (std::size_t first = 0; first + length <= count; ++first) {
            const auto last = first + length - 1;
            cost[first][last] = std::numeric_limits<long long>::max();
            for (std::size_t split = first; split < last; ++split) {
                const long long multiply = 1LL * dimensions[first]
                    * dimensions[split + 1] * dimensions[last + 1];
                cost[first][last] = std::min(cost[first][last],
                    cost[first][split] + cost[split + 1][last] + multiply);
            }
        }
    }
    return cost[0][count - 1];
}

int main() {
    std::cout << matrixChainCost({40, 20, 30, 10, 30}) << '\n';
    return 0;
}
