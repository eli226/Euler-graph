#ifndef EULERGRAF_TEST_H
#define EULERGRAF_TEST_H
#include <vector>
#include <random>
#include <iostream>


class graph_rand {
    int m_vertex;
    int m_edges;
public:
    explicit graph_rand(int vertex) : m_vertex(vertex) {
        m_edges = (m_vertex * (m_vertex - 1))/2;
    }
    std::vector<std::vector<int>> genGraph() { //генерация маленьких графов
        std::vector<std::vector<int>> newGraph(m_vertex + 1);
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(1, m_vertex); // при m_vertex = 0 нарушение a <= b
        for (size_t i = 0; i < m_edges; ++i) {
            int v1 = dist(gen);
            int v2 = dist(gen);
            if (v1 == v2) continue;
            newGraph[v1].push_back(v2);
            newGraph[v2].push_back(v1);
        }
        return newGraph;
    }
};

#endif //EULERGRAF_TEST_H