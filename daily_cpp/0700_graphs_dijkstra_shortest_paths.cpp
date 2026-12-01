#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

using WeightedGraph = std::vector<std::vector<std::pair<int, long long>>>;
constexpr long long infinity = std::numeric_limits<long long>::max();

// Nonnegative edges only. Distances >= infinity are reported as unreachable.
std::vector<long long> shortestPaths(const WeightedGraph& graph, int source) {
    if (source < 0 || static_cast<std::size_t>(source) >= graph.size()) {
        throw std::out_of_range("Invalid source vertex");
    }
    for (const auto& neighbors : graph) {
        for (const auto& [to, weight] : neighbors) {
            if (to < 0 || static_cast<std::size_t>(to) >= graph.size() || weight < 0) {
                throw std::invalid_argument("Invalid endpoint or negative edge weight");
            }
        }
    }
    using Entry = std::pair<long long, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pending;
    std::vector<long long> distance(graph.size(), infinity);
    distance[source] = 0;
    pending.emplace(0, source);
    while (!pending.empty()) {
        const auto [cost, vertex] = pending.top();
        pending.pop();
        if (cost != distance[vertex]) {
            continue;
        }
        for (const auto& [to, weight] : graph[vertex]) {
            if (weight <= infinity - cost && cost + weight < distance[to]) {
                distance[to] = cost + weight;
                pending.emplace(distance[to], to);
            }
        }
    }
    return distance;
}

int main() {
    WeightedGraph graph{{{1, 4}, {2, 1}}, {{3, 1}}, {{1, 2}, {3, 5}}, {}, {}};
    const auto distance = shortestPaths(graph, 0);
    for (std::size_t vertex = 0; vertex < distance.size(); ++vertex) {
        std::cout << vertex << ": ";
        if (distance[vertex] == infinity) {
            std::cout << "unreachable\n";
        } else {
            std::cout << distance[vertex] << '\n';
        }
    }
    return 0;
}
