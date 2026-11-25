#include <iostream>
#include <numeric>
#include <string>
#include <vector>

// KMP finds overlapping matches in O(text.size() + pattern.size()) time.
// An empty pattern matches every boundary, including the end of the text.
std::vector<std::size_t> findOccurrences(const std::string& text, const std::string& pattern) {
    if (pattern.empty()) {
        std::vector<std::size_t> boundaries(text.size() + 1);
        std::iota(boundaries.begin(), boundaries.end(), std::size_t{0});
        return boundaries;
    }
    std::vector<std::size_t> prefix(pattern.size());
    for (std::size_t i = 1, matched = 0; i < pattern.size(); ++i) {
        while (matched > 0 && pattern[i] != pattern[matched]) {
            matched = prefix[matched - 1];
        }
        if (pattern[i] == pattern[matched]) {
            ++matched;
        }
        prefix[i] = matched;
    }
    std::vector<std::size_t> result;
    for (std::size_t i = 0, matched = 0; i < text.size(); ++i) {
        while (matched > 0 && text[i] != pattern[matched]) {
            matched = prefix[matched - 1];
        }
        if (text[i] == pattern[matched]) {
            ++matched;
        }
        if (matched == pattern.size()) {
            result.push_back(i + 1 - matched);
            matched = prefix[matched - 1];
        }
    }
    return result;
}

int main() {
    const auto matches = findOccurrences("ababababa", "ababa");
    for (std::size_t i = 0; i < matches.size(); ++i) {
        std::cout << (i == 0 ? "" : " ") << matches[i];
    }
    std::cout << '\n';
    return 0;
}
