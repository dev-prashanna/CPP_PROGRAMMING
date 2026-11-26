#include <iostream>
#include <string>

// Expand around odd and even centers. O(n^2) time, O(1) auxiliary space.
// Ties return the earliest substring. Strings are interpreted as bytes.
std::string longestPalindrome(const std::string& text) {
    if (text.empty()) {
        return {};
    }
    std::size_t bestStart = 0;
    std::size_t bestLength = 1;
    auto expand = [&](std::size_t left, std::size_t right) {
        while (right < text.size() && text[left] == text[right]) {
            const auto length = right - left + 1;
            if (length > bestLength || (length == bestLength && left < bestStart)) {
                bestStart = left;
                bestLength = length;
            }
            if (left == 0) {
                break;
            }
            --left;
            ++right;
        }
    };
    for (std::size_t center = 0; center < text.size(); ++center) {
        expand(center, center);
        expand(center, center + 1);
    }
    return text.substr(bestStart, bestLength);
}

int main() {
    std::cout << longestPalindrome("forgeeksskeegfor") << '\n';
    return 0;
}
