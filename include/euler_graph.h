#ifndef EULERGRAF_EULERGRAF_H
#define EULERGRAF_EULERGRAF_H
#include <vector>
#include <fstream>
#include <exception>
#include <stdexcept>
#include <string>

class NotEulerianError : public std::runtime_error {
public:
    explicit NotEulerianError(const std::string& what) : std::runtime_error(what) {}
};

class euler_graph {
    int m_vertex;
    size_t iterations = 0;
    std::vector<std::vector<int>> m_graph;
public:
    explicit euler_graph(std::ifstream& in) {
        int vert;
        if (in >> vert && vert > 0) {
            if (vert > 10000) throw std::logic_error("vertex > 10000");
            m_vertex = vert;
            m_graph.resize(vert + 1);
            read(in, m_graph);

            if (m_graph.empty()) throw std::invalid_argument("vector is empty!");
        } else throw std::invalid_argument("in returned void or '0' argument");
    }
    euler_graph(const std::vector<std::vector<int>>& graph) : m_graph(graph),
    m_vertex(static_cast<int>(graph.size() - 1)) {}

    void makeEulerian();
    std::vector<int> fleurysAlgorithm();
    std::vector<int> hierholzersAlgorithm();

    size_t getIterations() const { return iterations; }
    void resetIterations() { iterations = 0; }

private:
    void read(std::ifstream& in, std::vector<std::vector<int>>& graph) const;
};

#endif //EULERGRAF_EULERGRAF_H