#include <algorithm>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <tuple>
#include <vector>

struct Edge {
    int from;
    int to;
    long long weight;
};

struct Forest {
    long long weight = 0;
    std::vector<Edge> edges;
    int components = 0;
};

// Undirected graph; supports disconnected graphs and negative edge weights.
// O(E log E) time. The total weight must fit long long.
Forest kruskalForest(int vertices, std::vector<Edge> edges) {
    if (vertices < 0) {
        throw std::invalid_argument("Negative vertex count");
    }
    for (const auto& edge : edges) {
        if (edge.from < 0 || edge.from >= vertices || edge.to < 0 || edge.to >= vertices) {
            throw std::invalid_argument("Invalid edge endpoint");
        }
    }
    std::sort(edges.begin(), edges.end(), [](const Edge& first, const Edge& second) {
        return std::tie(first.weight, first.from, first.to)
            < std::tie(second.weight, second.from, second.to);
    });
    std::vector<int> parent(vertices);
    std::vector<int> size(vertices, 1);
    std::iota(parent.begin(), parent.end(), 0);
    auto find = [&](int vertex) {
        while (vertex != parent[vertex]) {
            parent[vertex] = parent[parent[vertex]];
            vertex = parent[vertex];
        }
        return vertex;
    };
    Forest forest;
    forest.components = vertices;
    for (const auto& edge : edges) {
        int first = find(edge.from);
        int second = find(edge.to);
        if (first == second) {
            continue;
        }
        if (size[first] < size[second]) {
            std::swap(first, second);
        }
        parent[second] = first;
        size[first] += size[second];
        forest.weight += edge.weight;
        forest.edges.push_back(edge);
        --forest.components;
    }
    return forest;
}

int main() {
    const auto forest = kruskalForest(5, {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 1}, {2, 3, 5}});
    std::cout << "weight: " << forest.weight << '\n';
    std::cout << "components: " << forest.components << '\n';
    return 0;
}
