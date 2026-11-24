#include <functional>
#include <iostream>
#include <queue>
#include <tuple>
#include <vector>

// Input arrays must be sorted. O(N log(k + 1)) time and O(k) heap space.
std::vector<int> mergeSortedArrays(const std::vector<std::vector<int>>& arrays) {
    using Entry = std::tuple<int, std::size_t, std::size_t>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> heap;
    for (std::size_t row = 0; row < arrays.size(); ++row) {
        if (!arrays[row].empty()) {
            heap.emplace(arrays[row][0], row, 0);
        }
    }
    std::vector<int> result;
    while (!heap.empty()) {
        const auto [value, row, column] = heap.top();
        heap.pop();
        result.push_back(value);
        if (column + 1 < arrays[row].size()) {
            heap.emplace(arrays[row][column + 1], row, column + 1);
        }
    }
    return result;
}

int main() {
    const auto merged = mergeSortedArrays({{1, 4, 7}, {}, {2, 2, 8}, {3, 6}});
    for (std::size_t i = 0; i < merged.size(); ++i) {
        std::cout << (i == 0 ? "" : " ") << merged[i];
    }
    std::cout << '\n';
    return 0;
}
