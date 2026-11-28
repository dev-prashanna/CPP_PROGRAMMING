#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

// Unit-cost insertions, deletions, and substitutions; O(n*m) time, O(m) space.
std::size_t editDistance(const std::string& first, const std::string& second) {
    std::vector<std::size_t> previous(second.size() + 1);
    std::vector<std::size_t> current(second.size() + 1);
    std::iota(previous.begin(), previous.end(), std::size_t{0});
    for (std::size_t i = 1; i <= first.size(); ++i) {
        current[0] = i;
        for (std::size_t j = 1; j <= second.size(); ++j) {
            const std::size_t substitution = first[i - 1] == second[j - 1] ? 0 : 1;
            current[j] = std::min({previous[j] + 1, current[j - 1] + 1,
                                   previous[j - 1] + substitution});
        }
        previous.swap(current);
    }
    return previous.back();
}

int main() {
    std::cout << editDistance("kitten", "sitting") << '\n';
    return 0;
}
