#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

using Interval = std::pair<int, int>;

// Closed intervals sharing an endpoint are merged. O(n log n) time.
std::vector<Interval> mergeIntervals(std::vector<Interval> intervals) {
    for (const auto& [start, end] : intervals) {
        if (start > end) {
            throw std::invalid_argument("Interval start exceeds its end");
        }
    }
    std::sort(intervals.begin(), intervals.end());
    std::vector<Interval> merged;
    for (const auto& interval : intervals) {
        if (merged.empty() || interval.first > merged.back().second) {
            merged.push_back(interval);
        } else {
            merged.back().second = std::max(merged.back().second, interval.second);
        }
    }
    return merged;
}

int main() {
    for (const auto& [start, end] : mergeIntervals({{8, 10}, {1, 3}, {2, 6}, {10, 12}})) {
        std::cout << start << ' ' << end << '\n';
    }
    return 0;
}
