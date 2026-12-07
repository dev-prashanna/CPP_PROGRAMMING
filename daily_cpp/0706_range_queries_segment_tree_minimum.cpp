#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

// Iterative segment tree: O(n) build, O(log n) point assignments and minima.
// Queries use nonempty half-open ranges [begin, end).
class MinSegmentTree {
    std::size_t count_;
    std::vector<long long> tree_;

public:
    explicit MinSegmentTree(const std::vector<long long>& values)
        : count_(values.size()), tree_(2 * count_, std::numeric_limits<long long>::max()) {
        for (std::size_t i = 0; i < count_; ++i) {
            tree_[count_ + i] = values[i];
        }
        for (std::size_t i = count_; i > 1; --i) {
            const auto parent = i - 1;
            tree_[parent] = std::min(tree_[2 * parent], tree_[2 * parent + 1]);
        }
    }

    void set(std::size_t index, long long value) {
        if (index >= count_) {
            throw std::out_of_range("Invalid update index");
        }
        index += count_;
        tree_[index] = value;
        while (index > 1) {
            index /= 2;
            tree_[index] = std::min(tree_[2 * index], tree_[2 * index + 1]);
        }
    }

    long long minimum(std::size_t begin, std::size_t end) const {
        if (begin >= end || end > count_) {
            throw std::out_of_range("Invalid query range");
        }
        long long result = std::numeric_limits<long long>::max();
        for (begin += count_, end += count_; begin < end; begin /= 2, end /= 2) {
            if (begin % 2 != 0) {
                result = std::min(result, tree_[begin++]);
            }
            if (end % 2 != 0) {
                result = std::min(result, tree_[--end]);
            }
        }
        return result;
    }
};

int main() {
    MinSegmentTree tree({5, 2, 7, 1, 3});
    std::cout << tree.minimum(1, 5) << '\n';
    tree.set(3, 8);
    std::cout << tree.minimum(1, 5) << '\n';
    return 0;
}
