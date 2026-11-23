#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <utility>
#include <vector>

// Higher frequencies win; ties prefer smaller values. O(n + u log(k + 1)).
std::vector<int> topKFrequent(const std::vector<int>& values, std::size_t k) {
    if (k == 0) {
        return {};
    }
    std::unordered_map<int, std::size_t> counts;
    for (int value : values) {
        ++counts[value];
    }
    // Negate after widening so INT_MIN is safe. The worst candidate is on top.
    using Candidate = std::pair<std::size_t, long long>;
    std::priority_queue<Candidate, std::vector<Candidate>, std::greater<Candidate>> heap;
    for (const auto& [value, count] : counts) {
        heap.emplace(count, -static_cast<long long>(value));
        if (heap.size() > k) {
            heap.pop();
        }
    }
    std::vector<int> result;
    while (!heap.empty()) {
        result.push_back(static_cast<int>(-heap.top().second));
        heap.pop();
    }
    std::reverse(result.begin(), result.end());
    return result;
}

int main() {
    const auto result = topKFrequent({4, 1, 4, 2, 1, 4, 2, 3}, 2);
    for (std::size_t i = 0; i < result.size(); ++i) {
        std::cout << (i == 0 ? "" : " ") << result[i];
    }
    std::cout << '\n';
    return 0;
}
