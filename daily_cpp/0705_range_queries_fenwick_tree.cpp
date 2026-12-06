#include <iostream>
#include <stdexcept>
#include <vector>

// Zero-based point updates and half-open sums. O(log n) per operation.
// All accumulated sums must fit long long.
class FenwickTree {
    std::vector<long long> tree_;

public:
    explicit FenwickTree(std::size_t count) : tree_(count + 1) {}

    void add(std::size_t index, long long delta) {
        if (index >= tree_.size() - 1) {
            throw std::out_of_range("Invalid update index");
        }
        for (++index; index < tree_.size(); index += index & (~index + 1)) {
            tree_[index] += delta;
        }
    }

    long long prefixSum(std::size_t end) const {
        if (end >= tree_.size()) {
            throw std::out_of_range("Invalid prefix endpoint");
        }
        long long total = 0;
        for (; end > 0; end -= end & (~end + 1)) {
            total += tree_[end];
        }
        return total;
    }

    long long rangeSum(std::size_t begin, std::size_t end) const {
        if (begin > end) {
            throw std::invalid_argument("Reversed range");
        }
        return prefixSum(end) - prefixSum(begin);
    }
};

int main() {
    const std::vector<int> values{2, 1, 3, 4, 5};
    FenwickTree tree(values.size());
    for (std::size_t i = 0; i < values.size(); ++i) {
        tree.add(i, values[i]);
    }
    std::cout << tree.rangeSum(1, 4) << '\n';
    tree.add(2, 7);
    std::cout << tree.rangeSum(1, 4) << '\n';
    return 0;
}
