#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Build the O(n*m) table and reconstruct one longest common subsequence.
std::string longestCommonSubsequence(const std::string& first, const std::string& second) {
    std::vector<std::vector<std::size_t>> length(
        first.size() + 1, std::vector<std::size_t>(second.size() + 1));
    for (std::size_t i = 1; i <= first.size(); ++i) {
        for (std::size_t j = 1; j <= second.size(); ++j) {
            length[i][j] = first[i - 1] == second[j - 1]
                ? length[i - 1][j - 1] + 1
                : std::max(length[i - 1][j], length[i][j - 1]);
        }
    }
    std::string result;
    std::size_t i = first.size();
    std::size_t j = second.size();
    while (i > 0 && j > 0) {
        if (first[i - 1] == second[j - 1]) {
            result.push_back(first[i - 1]);
            --i;
            --j;
        } else if (length[i - 1][j] >= length[i][j - 1]) {
            --i;
        } else {
            --j;
        }
    }
    std::reverse(result.begin(), result.end());
    return result;
}

int main() {
    std::cout << longestCommonSubsequence("AGGTAB", "GXTXAYB") << '\n';
    return 0;
}
