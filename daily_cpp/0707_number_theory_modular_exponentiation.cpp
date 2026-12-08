#include <cstdint>
#include <iostream>
#include <stdexcept>

// Binary exponentiation in O(log exponent) time.
// A 32-bit modulus keeps every modular product within uint64_t.
std::uint64_t modularPower(std::int64_t base, std::uint64_t exponent, std::uint32_t modulus) {
    if (modulus == 0) {
        throw std::invalid_argument("The modulus must be positive");
    }
    const auto signedModulus = static_cast<std::int64_t>(modulus);
    std::int64_t remainder = base % signedModulus;
    if (remainder < 0) {
        remainder += signedModulus;
    }
    std::uint64_t factor = static_cast<std::uint64_t>(remainder);
    std::uint64_t result = 1 % modulus;
    while (exponent > 0) {
        if (exponent & 1U) {
            result = result * factor % modulus;
        }
        factor = factor * factor % modulus;
        exponent >>= 1U;
    }
    return result;
}

int main() {
    std::cout << modularPower(2, 100, 1000000007) << '\n';
    std::cout << modularPower(-2, 5, 13) << '\n';
    return 0;
}
