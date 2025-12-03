#include <iostream>
#include "edmond_karp.hpp"

int main() {

    std::cout << "Example 1" << std::endl;
    int n = 7;
    EdmondKarp g1(n);

    g1.addEdge(0, 1, 3);
    g1.addEdge(0, 3, 3);
    g1.addEdge(1, 2, 4);
    g1.addEdge(2, 0, 3);
    g1.addEdge(2, 3, 1);
    g1.addEdge(2, 4, 2);
    g1.addEdge(3, 4, 2);
    g1.addEdge(3, 5, 6);
    g1.addEdge(4, 1, 1);
    g1.addEdge(4, 6, 1);
    g1.addEdge(5, 6, 9);

    std::cout << "Maximum Flow: " << g1.maxFlow(0, 6).first << std::endl;
    g1.exportToDot();

    std::cout << "Example 2" << std::endl;
    n = 6;
    EdmondKarp g2(n);

    g2.addEdge(0, 1, 16);
    g2.addEdge(0, 2, 13);
    g2.addEdge(1, 2, 10);
    g2.addEdge(1, 3, 12);
    g2.addEdge(2, 1, 4);
    g2.addEdge(2, 4, 14);
    g2.addEdge(3, 2, 9);
    g2.addEdge(3, 5, 20);
    g2.addEdge(4, 3, 7);
    g2.addEdge(4, 5, 4);

    std::cout << "Maximum Flow: " << g2.maxFlow(0, 5).first << std::endl;
    g2.exportToDot();

    std::cout << "Example 3" << std::endl;
    n = 10;
    EdmondKarp g(n);

    g.addEdge(0, 1, 20);
    g.addEdge(0, 2, 10);
    g.addEdge(0, 3, 15);
    g.addEdge(0, 4, 40);
    g.addEdge(1, 5, 10);
    g.addEdge(1, 6, 10);
    g.addEdge(2, 5, 5);
    g.addEdge(2, 7, 10);
    g.addEdge(3, 6, 15);
    g.addEdge(3, 8, 5);
    g.addEdge(4, 7, 20);
    g.addEdge(4, 8, 20);
    g.addEdge(2, 3, 5);
    g.addEdge(6, 7, 5);
    g.addEdge(5, 9, 15);
    g.addEdge(6, 9, 10);
    g.addEdge(7, 9, 20);
    g.addEdge(8, 9, 25);

    std::cout << "Maximum Flow: " << g.maxFlow(0, 9).first << std::endl;

    g.exportToDot();

    return 0;
}