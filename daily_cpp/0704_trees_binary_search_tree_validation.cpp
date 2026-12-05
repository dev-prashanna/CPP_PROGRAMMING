#include <iostream>
#include <memory>
#include <optional>

struct Node {
    long long value;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    explicit Node(long long number) : value(number) {}
};

// All descendants must satisfy ancestor bounds; duplicate keys are invalid.
// Optional bounds allow LLONG_MIN and LLONG_MAX as valid keys. O(n) time.
bool isValidBST(const Node* node, std::optional<long long> lower = std::nullopt,
                std::optional<long long> upper = std::nullopt) {
    if (node == nullptr) {
        return true;
    }
    if ((lower && node->value <= *lower) || (upper && node->value >= *upper)) {
        return false;
    }
    return isValidBST(node->left.get(), lower, node->value)
        && isValidBST(node->right.get(), node->value, upper);
}

int main() {
    auto root = std::make_unique<Node>(8);
    root->left = std::make_unique<Node>(3);
    root->right = std::make_unique<Node>(10);
    root->left->right = std::make_unique<Node>(6);
    std::cout << std::boolalpha << isValidBST(root.get()) << '\n';
    root->left->right->value = 9;
    std::cout << isValidBST(root.get()) << '\n';
    return 0;
}
