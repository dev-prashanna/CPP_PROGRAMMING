#include <iostream>
#include <unordered_map>
#include <vector>

// Count nonempty contiguous subarrays in O(n) expected time.
long long countSubarrays(const std::vector<int>& values, long long target) {
    std::unordered_map<long long, long long> frequency{{0, 1}};
    long long prefix = 0;
    long long count = 0;
    for (int value : values) {
        prefix += value;
        auto previous = frequency.find(prefix - target);
        if (previous != frequency.end()) {
            count += previous->second;
        }
        ++frequency[prefix];
    }
    return count;
}

int main() {
    std::cout << countSubarrays({1, -1, 0, 2, -2}, 0) << '\n';
    return 0;
}
