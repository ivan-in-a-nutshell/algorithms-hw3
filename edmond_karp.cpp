//
// Created by ivan on 03/12/2025.
//

#include "edmond_karp.hpp"
#include <climits>
#include <iostream>
#include <queue>

EdmondKarp::EdmondKarp(int number_of_nodes) {
    this->number_of_nodes = number_of_nodes;
    graph.resize(number_of_nodes);
}

void EdmondKarp::addEdge(int u, int v, int capacity) {
    Edge a = {v, capacity, 0, static_cast<int>(graph[v].size())};

    Edge b = {u, 0, 0, static_cast<int>(graph[u].size())};

    graph[u].push_back(a);
    graph[v].push_back(b);
}

bool EdmondKarp::bfs(int s, int t, std::vector<std::pair<int, int> > &parent) {
    std::ranges::fill(parent, std::make_pair(-1, -1));
    std::vector visited(number_of_nodes, false);

    std::queue<int> q;
    q.push(s);
    visited[s] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int i = 0; i < graph[u].size(); i++) {
            Edge &e = graph[u][i];

            if (!visited[e.to] && e.capacity - e.flow > 0) {
                parent[e.to] = {u, i};
                visited[e.to] = true;
                q.push(e.to);

                if (e.to == t)
                    return true;
            }
        }
    }

    return false;
}

std::pair<int, const std::vector<std::vector<Edge>>&> EdmondKarp::maxFlow(int s, int t) {
    int max_flow = 0;

    std::vector<std::pair<int, int>> parent(number_of_nodes);

    while (bfs(s, t, parent)) {
        int path_flow = INT_MAX;

        for (int v = t; v != s; v = parent[v].first) {
            int u = parent[v].first;
            int idx = parent[v].second;

            path_flow = std::min(path_flow, graph[u][idx].capacity - graph[u][idx].flow);
        }

        for (int v = t; v != s; v = parent[v].first) {
            int u = parent[v].first;
            int idx = parent[v].second;

            graph[u][idx].flow += path_flow;

            int rev_idx = graph[u][idx].rev;
            graph[v][rev_idx].flow -= path_flow;
        }

        max_flow += path_flow;
    }

    return {max_flow, this->graph};
}

void EdmondKarp::exportToDot() const {
    std::cout << "Copy the code below into: https://dreampuf.github.io/GraphvizOnline/" << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;
    
    std::cout << "digraph FlowNetwork {" << std::endl;
    std::cout << "    rankdir=LR;" << std::endl;
    std::cout << "    node [shape=circle];" << std::endl;
    
    for (int u = 0; u < this->number_of_nodes; u++) {
        for (const auto& e : this->graph[u]) {
            if (e.capacity > 0) {
                std::string color = "black";
                std::string style = "solid";

                if (e.flow == e.capacity) {
                    color = "red";
                    style = "bold";
                } else if (e.flow > 0) {
                    color = "blue"; 
                }

                std::cout << "    " << u << " -> " << e.to 
                     << " [label=\"" << e.flow << "/" << e.capacity << "\""
                     << ", color=\"" << color << "\""
                     << ", style=\"" << style << "\"];" << std::endl;
            }
        }
    }
    std::cout << "}" << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;
}
