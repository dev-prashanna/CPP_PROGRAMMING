#include <functional>
#include <iostream>
#include <optional>
#include <queue>
#include <stdexcept>
#include <vector>

// Kahn's algorithm; smallest ready vertex first for deterministic output.
// A cycle returns nullopt, distinct from an empty graph's empty ordering.
std::optional<std::vector<int>> topologicalSort(const std::vector<std::vector<int>>& graph) {
    std::vector<std::size_t> indegree(graph.size());
    for (const auto& neighbors : graph) {
        for (int to : neighbors) {
            if (to < 0 || static_cast<std::size_t>(to) >= graph.size()) {
                throw std::invalid_argument("Invalid edge endpoint");
            }
            ++indegree[to];
        }
    }
    std::priority_queue<int, std::vector<int>, std::greater<int>> ready;
    for (std::size_t vertex = 0; vertex < graph.size(); ++vertex) {
        if (indegree[vertex] == 0) {
            ready.push(static_cast<int>(vertex));
        }
    }
    std::vector<int> order;
    while (!ready.empty()) {
        const int vertex = ready.top();
        ready.pop();
        order.push_back(vertex);
        for (int to : graph[vertex]) {
            if (--indegree[to] == 0) {
                ready.push(to);
            }
        }
    }
    if (order.size() != graph.size()) {
        return std::nullopt;
    }
    return order;
}

int main() {
    const auto order = topologicalSort({{2, 3}, {3}, {4}, {4}, {}});
    if (!order) {
        std::cout << "cycle detected\n";
        return 0;
    }
    for (std::size_t i = 0; i < order->size(); ++i) {
        std::cout << (i == 0 ? "" : " ") << (*order)[i];
    }
    std::cout << '\n';
    return 0;
}
