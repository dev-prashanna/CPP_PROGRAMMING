#include <algorithm>
#include <array>
#include <iostream>
#include <string>

// Treat the string as bytes; each byte enters and leaves the window once.
std::size_t longestUniqueSubstring(const std::string& text) {
    std::array<std::size_t, 256> nextStart{};
    std::size_t left = 0;
    std::size_t best = 0;
    for (std::size_t right = 0; right < text.size(); ++right) {
        const auto byte = static_cast<unsigned char>(text[right]);
        left = std::max(left, nextStart[byte]);
        best = std::max(best, right - left + 1);
        nextStart[byte] = right + 1;
    }
    return best;
}

int main() {
    std::cout << longestUniqueSubstring("abcabcbb") << '\n';
    return 0;
}
