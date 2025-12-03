//
// Created by ivan on 03/12/2025.
//

#ifndef HW3_EDMOND_KARP_HPP
#define HW3_EDMOND_KARP_HPP
#include <algorithm>
#include <vector>

struct Edge {
    int to;
    int capacity;
    int flow;
    int rev;
};

class EdmondKarp {
    int number_of_nodes;
    std::vector<std::vector<Edge>> graph;

public:
    explicit EdmondKarp(int number_of_nodes);

    void addEdge(int u, int v, int capacity);

    bool bfs(int s, int t, std::vector<std::pair<int, int>>& parent);

    std::pair<int, const std::vector<std::vector<Edge>>&> maxFlow(int s, int t);

    void exportToDot() const;
};

#endif //HW3_EDMOND_KARP_HPP