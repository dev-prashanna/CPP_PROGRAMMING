#include <algorithm>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <vector>

// Path compression and union by size give amortized O(alpha(n)) operations.
class DisjointSet {
    std::vector<int> parent_;
    std::vector<int> size_;
    int components_;

public:
    explicit DisjointSet(int count) : components_(count) {
        if (count < 0) {
            throw std::invalid_argument("Negative vertex count");
        }
        parent_.resize(count);
        size_.assign(count, 1);
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    int find(int vertex) {
        if (vertex < 0 || static_cast<std::size_t>(vertex) >= parent_.size()) {
            throw std::out_of_range("Invalid vertex");
        }
        while (vertex != parent_[vertex]) {
            parent_[vertex] = parent_[parent_[vertex]];
            vertex = parent_[vertex];
        }
        return vertex;
    }

    bool unite(int first, int second) {
        first = find(first);
        second = find(second);
        if (first == second) {
            return false;
        }
        if (size_[first] < size_[second]) {
            std::swap(first, second);
        }
        parent_[second] = first;
        size_[first] += size_[second];
        --components_;
        return true;
    }

    int componentCount() const {
        return components_;
    }
};

int main() {
    DisjointSet sets(6);
    sets.unite(0, 1);
    sets.unite(1, 2);
    sets.unite(3, 4);
    std::cout << std::boolalpha << (sets.find(0) == sets.find(2)) << '\n';
    std::cout << sets.componentCount() << '\n';
    return 0;
}
