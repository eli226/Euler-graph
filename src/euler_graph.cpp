#include "euler_graph.h"
#include <fstream>
#include <algorithm>

static void deleteDuplicate(std::vector<std::vector<int>> &graph) {
    if (graph.empty()) throw std::invalid_argument("graph is empty");

    for (auto &i : graph) {
        std::sort(i.begin(), i.end());
        auto it = std::ranges::unique(i).begin();
        i.erase(it, i.end());
    }
}
static void dfs(std::vector<std::vector<int>> &graph, int start, std::vector<int> &visited) {
    visited[start] = 1;

    for (int to : graph[start]) {
        if (!visited[to]) {
            dfs(graph, to, visited);
        }
    }
}
static void compsDfs(std::vector<std::vector<int>> &graph, int start, std::vector<int> &visited, std::vector<int> &list) {
    visited[start] = 1;
    list.push_back(start);

    for (int to : graph[start]) {
        if (!visited[to]) {
            compsDfs(graph, to, visited, list);
        }
    }
}
static void treeDfs(int start, const std::vector<std::vector<int>> &graphAdd,
    std::vector<int> &parents, std::vector<int> &visited, std::vector<int> &order) {
    visited[start] = 1;
    order.push_back(start);

    for (int to : graphAdd[start]) {
        if (!visited[to]) {
            parents[to] = start;
            treeDfs(to, graphAdd, parents, visited, order);
        }
    }
}
static bool hasEdge(const std::vector<int> &line, int v) {
    for (int i : line) {
        if (i == v) return true;
    }
    return false;
}
static void buildAddition(const std::vector<std::vector<int>> &graph,
    std::vector<std::vector<int> > &graphAdd) {
    for (int v = 1; v < graph.size(); ++v) {
        for (int u = 1; u < graph.size(); ++u) {
            if (u != v && !hasEdge(graph[v], u)) {
                graphAdd[v].push_back(u);
            }
        }
    }
}
static int findMinDeg(const std::vector<int>& comp, const std::vector<std::vector<int>>& graph) {
    int min = comp[0];
    for (int i = 1; i < comp.size(); ++i) {
        if (graph[comp[i]].size() < graph[min].size()) min = comp[i];
    }
    return min;
}
static void fixParity(std::vector<std::vector<int>> &graph) {
    std::vector<std::vector<int>> graphAdd;
    std::vector<int> cnt(graph.size());
    std::vector<int> parents(graph.size());
    std::vector<int> visited(graph.size());
    std::vector<int> order;

    graphAdd.assign(graph.size(), {});
    order.reserve(graph.size() - 1);

    buildAddition(graph, graphAdd);

    for (int i = 1; i < graph.size(); ++i) {
        cnt[i] = static_cast<int>(graph[i].size()) % 2;
    }

    for (int s = 1; s < graph.size(); ++s) {
        if (!visited[s]) {
            parents[s] = -1;
            treeDfs(s, graphAdd, parents, visited, order);
        }
    }
    for (size_t j = order.size(); j > 0; --j) {
        int v = order[j - 1];
        if (cnt[v] == 0) continue;
        int p = parents[v];
        if (p == -1) throw NotEulerianError("parity cant be fixed");
        graph[v].push_back(p);
        graph[p].push_back(v);

        cnt[v] ^= 1; cnt[p] ^= 1;
    }
}

void euler_graph::read(std::ifstream& in, std::vector<std::vector<int>>& graph) const {
    int v1, v2;
    while (in >> v1 >> v2) {
        if (v1 <= m_vertex && v2 <= m_vertex && v1 > 0 && v2 > 0) {
            graph[v1].push_back(v2);
            graph[v2].push_back(v1);
        }
        else throw std::logic_error("vertexes should be 1 <= v1, v2 <= vertex");
    }
}
void euler_graph::makeEulerian() {
    deleteDuplicate(m_graph);
    //граф без рёбер не может быть эйлеровым
    bool hasEdges = false;
    for (int v = 1; v < m_vertex + 1; ++v) {
        if (!m_graph[v].empty()) {
            hasEdges = true;
            break;
        }
    }
    if (!hasEdges) throw NotEulerianError("graph has no edges");

    std::vector<int> visited(m_vertex + 1);
    std::vector<std::vector<int>> comps;
    comps.reserve(1);
    std::vector<int> list;

    for (int i = 1; i < m_vertex + 1; ++i) {
        if (!visited[i]) {
            compsDfs(m_graph, i, visited, list);
            comps.push_back(list);
            list.clear();
        }
    }

    for (int j = 1; j < comps.size(); ++j) {
        int v = findMinDeg(comps[j-1], m_graph);
        int u = findMinDeg(comps[j], m_graph);
        m_graph[v].push_back(u);
        m_graph[u].push_back(v);

    }
    fixParity(m_graph);
}
std::vector<int> euler_graph::fleurysAlgorithm() { //алгоритм Флёри
    std::vector<std::vector<int>> tmpGraph = m_graph;
    std::vector<int> cycle, visited(tmpGraph.size());
    bool found = false;
    cycle.reserve(m_vertex + 1);

    size_t edges = 0;
    for (size_t count = 1; count < tmpGraph.size(); ++count) {
        edges += tmpGraph[count].size();
    }
    int i = 1;
    while (i < tmpGraph.size() && tmpGraph[i].empty()) ++i;
    if (i == tmpGraph.size()) throw NotEulerianError("graph has no edges");

    cycle.push_back(i);

    while (!tmpGraph[i].empty()) {
        if (tmpGraph[i].size() == 1) {
            int to = tmpGraph[i][0];
            std::erase(tmpGraph[i], to);
            std::erase(tmpGraph[to], i);
            cycle.push_back(to);
            i = to;
            continue;
        }
        else {
            std::vector<int> line = tmpGraph[i];
            for (int to : line) {
                visited.assign(tmpGraph.size(), 0);

                std::erase(tmpGraph[i], to);
                std::erase(tmpGraph[to], i);
                dfs(tmpGraph, i, visited);

                if (visited[to]) {
                    cycle.push_back(to);
                    i = to;
                    found = true;
                    break;
                }
                else {
                    tmpGraph[i].push_back(to);
                    tmpGraph[to].push_back(i);
                }
            }
        }
    }
    if (!found) throw NotEulerianError("Fleury: no bridge-free step was found");
    if (cycle.size() != (edges/2)+1) throw NotEulerianError("Fleury: cycle doesn't cover all edges");
    return cycle;
}
std::vector<int> euler_graph::hierholzersAlgorithm() {//алгоритм Хиерхольцера
    std::vector<int> cycle;
    std::vector<int> st;
    std::vector<std::vector<int>> tmp = m_graph;
    cycle.reserve(m_vertex + 1);

    size_t edges = 0;
    for (size_t count = 1; count < tmp.size(); ++count) {
        edges += tmp[count].size();
    }

    int i = 1;
    while (i < tmp.size() && tmp[i].empty()) ++i;
    if (i == tmp.size()) throw NotEulerianError("graph has no edges");

    st.push_back(i);
    while (!st.empty()) {
        int to = st.back();
        if (!tmp[to].empty()) {
            int next = tmp[to].front();
            st.push_back(next);
            std::erase(tmp[to], next);
            std::erase(tmp[next], to);
        }
        else {
            cycle.push_back(to);
            st.pop_back();
        }
    }
    if (cycle.size() != (edges / 2)+1) throw NotEulerianError("Hierholzer: cycle doesn't cover all edges");
    std::reverse(cycle.begin(), cycle.end());

    return cycle;
}