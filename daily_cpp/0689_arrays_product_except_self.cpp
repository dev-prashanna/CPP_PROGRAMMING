#include <iostream>
#include <vector>

// Prefix and suffix products avoid division and handle zero values.
// Products must fit in long long. Uses O(n) time and O(1) auxiliary space.
std::vector<long long> productExceptSelf(const std::vector<int>& values) {
    std::vector<long long> result(values.size(), 1);
    long long prefix = 1;
    for (std::size_t i = 0; i < values.size(); ++i) {
        result[i] = prefix;
        prefix *= values[i];
    }
    long long suffix = 1;
    for (std::size_t i = values.size(); i > 0; --i) {
        result[i - 1] *= suffix;
        suffix *= values[i - 1];
    }
    return result;
}

int main() {
    const auto products = productExceptSelf({1, 2, 3, 4});
    for (std::size_t i = 0; i < products.size(); ++i) {
        std::cout << (i == 0 ? "" : " ") << products[i];
    }
    std::cout << '\n';
    return 0;
}
