#include "euler_graph.h"
#include <fstream>
#include <algorithm>
#include <bit>

static void countedErase(std::vector<int> &line, int value, size_t &it) {
    it += line.size();
    std::erase(line, value);
}

static void countCopy(const std::vector<std::vector<int>> &graph, size_t &it) {
    for (const auto &line : graph) {
        it += line.size() + 1;
    }
}
// строит списки смежности с номерами рёбер, возвращает число рёбер
static size_t setID(std::vector<std::vector<std::pair<int, size_t>>> &adj,
    const std::vector<std::vector<int>> &graph, size_t& it) {
    size_t id = 0;
    for (int v = 1; v < adj.size(); ++v) {
        for (int u : graph[v]) {
            if (v < u) {
                adj[v].emplace_back(u, id);
                adj[u].emplace_back(v, id);
                ++id;
                ++it;
            }
            ++it;
        }
    }
    return id;
}
static void deleteDuplicate(std::vector<std::vector<int>> &graph, size_t &it) {
    if (graph.empty()) throw std::invalid_argument("graph is empty");

    for (auto &i : graph) {
        ++it;
        size_t n = i.size();
        it += n * std::bit_width(n); // sort ~ n log n
        std::sort(i.begin(), i.end());
        it += n;                     // unique — один проход
        auto iter = std::ranges::unique(i).begin();
        i.erase(iter, i.end());
    }
}
static void dfs(std::vector<std::vector<int>> &graph, int start, std::vector<int> &visited, size_t &it) {
    ++it;
    visited[start] = 1;

    for (int to : graph[start]) {
        ++it;
        if (!visited[to]) {
            dfs(graph, to, visited, it);
        }
    }
}
static void compsDfs(std::vector<std::vector<int>> &graph, int start, std::vector<int> &visited,
    std::vector<int> &list, size_t &it) {
    ++it;
    visited[start] = 1;
    list.push_back(start);

    for (int to : graph[start]) {
        ++it;
        if (!visited[to]) {
            compsDfs(graph, to, visited, list, it);
        }
    }
}
static void treeDfs(int start, const std::vector<std::vector<int>> &graphAdd,
    std::vector<int> &parents, std::vector<int> &visited, std::vector<int> &order, size_t &it) {
    ++it;
    visited[start] = 1;
    order.push_back(start);

    for (int to : graphAdd[start]) {
        ++it;
        if (!visited[to]) {
            parents[to] = start;
            treeDfs(to, graphAdd, parents, visited, order, it);
        }
    }
}
static bool hasEdge(const std::vector<int> &line, int v, size_t &it) {
    for (int i : line) {
        ++it;
        if (i == v) return true;
    }
    return false;
}
static void buildAddition(const std::vector<std::vector<int>> &graph,
    std::vector<std::vector<int> > &graphAdd, size_t &it) {
    for (int v = 1; v < graph.size(); ++v) {
        for (int u = 1; u < graph.size(); ++u) {
            ++it;
            if (u != v && !hasEdge(graph[v], u, it)) {
                graphAdd[v].push_back(u);
            }
        }
    }
}
static int findMinDeg(const std::vector<int>& comp, const std::vector<std::vector<int>>& graph, size_t &it) {
    int min = comp[0];
    for (int i = 1; i < comp.size(); ++i) {
        ++it;
        if (graph[comp[i]].size() < graph[min].size()) min = comp[i];
    }
    return min;
}
static void fixParity(std::vector<std::vector<int>> &graph, size_t &it) {
    std::vector<std::vector<int>> graphAdd;
    std::vector<int> cnt(graph.size());
    std::vector<int> parents(graph.size());
    std::vector<int> visited(graph.size());
    std::vector<int> order;
    it += 3 * graph.size(); // инициализация cnt, parents, visited

    graphAdd.assign(graph.size(), {});
    it += graph.size();
    order.reserve(graph.size() - 1);

    buildAddition(graph, graphAdd, it);

    for (int i = 1; i < graph.size(); ++i) {
        ++it;
        cnt[i] = static_cast<int>(graph[i].size()) % 2;
    }

    for (int s = 1; s < graph.size(); ++s) {
        ++it;
        if (!visited[s]) {
            parents[s] = -1;
            treeDfs(s, graphAdd, parents, visited, order, it);
        }
    }
    for (size_t j = order.size(); j > 0; --j) {
        ++it;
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
    deleteDuplicate(m_graph, iterations);
    //граф без рёбер не может быть эйлеровым
    bool hasEdges = false;
    for (int v = 1; v < m_vertex + 1; ++v) {
        ++iterations;
        if (!m_graph[v].empty()) {
            hasEdges = true;
            break;
        }
    }
    if (!hasEdges) throw NotEulerianError("graph has no edges");

    std::vector<int> visited(m_vertex + 1);
    iterations += m_vertex + 1;
    std::vector<std::vector<int>> comps;
    comps.reserve(1);
    std::vector<int> list;

    for (int i = 1; i < m_vertex + 1; ++i) {
        ++iterations;
        if (!visited[i]) {
            compsDfs(m_graph, i, visited, list, iterations);
            iterations += list.size(); // копирование list в comps
            comps.push_back(list);
            list.clear();
        }
    }

    for (int j = 1; j < comps.size(); ++j) {
        ++iterations;
        int v = findMinDeg(comps[j-1], m_graph, iterations);
        int u = findMinDeg(comps[j], m_graph, iterations);
        m_graph[v].push_back(u);
        m_graph[u].push_back(v);

    }
    fixParity(m_graph, iterations);
}
std::vector<int> euler_graph::fleurysAlgorithm() { //алгоритм Флёри
    countCopy(m_graph, iterations);
    std::vector<std::vector<int>> tmpGraph = m_graph;
    std::vector<int> cycle, visited(tmpGraph.size());
    iterations += tmpGraph.size();
    bool found = false;
    cycle.reserve(m_vertex + 1);

    size_t edges = 0;
    for (size_t count = 1; count < tmpGraph.size(); ++count) {
        ++iterations;
        edges += tmpGraph[count].size();
    }
    int i = 1;
    while (i < tmpGraph.size() && tmpGraph[i].empty()) { ++iterations; ++i; }
    if (i == tmpGraph.size()) throw NotEulerianError("graph has no edges");

    cycle.push_back(i);

    while (!tmpGraph[i].empty()) {
        ++iterations;
        if (tmpGraph[i].size() == 1) {
            int to = tmpGraph[i][0];
            countedErase(tmpGraph[i], to, iterations);
            countedErase(tmpGraph[to], i, iterations);
            cycle.push_back(to);
            i = to;
            continue;
        }
        else {
            iterations += tmpGraph[i].size(); // копирование строки
            std::vector<int> line = tmpGraph[i];
            for (int to : line) {
                ++iterations;
                iterations += tmpGraph.size(); // visited.assign
                visited.assign(tmpGraph.size(), 0);

                countedErase(tmpGraph[i], to, iterations);
                countedErase(tmpGraph[to], i, iterations);
                dfs(tmpGraph, i, visited, iterations);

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
    std::vector<std::vector<std::pair<int, size_t>>> adj(m_graph.size());

    size_t edges = setID(adj, m_graph, iterations);

    std::vector<char> used(edges, 0);
    std::vector<size_t> ptr(adj.size(), 0);
    iterations += edges + adj.size();
    cycle.reserve(edges + 1);

    int i = 1;
    while (i < adj.size() && adj[i].empty()) { ++iterations; ++i; }
    if (i == adj.size()) throw NotEulerianError("graph has no edges");

    st.push_back(i);
    while (!st.empty()) {
        ++iterations;
        int v = st.back();
        while (ptr[v] < adj[v].size() && used[adj[v][ptr[v]].second]) {
            ++iterations;
            ++ptr[v];
        }
        if (ptr[v] < adj[v].size()) {
            auto [u, id] = adj[v][ptr[v]++];
            used[id] = 1;
            st.push_back(u);
        }
        else {
            cycle.push_back(v);
            st.pop_back();
        }
    }
    if (cycle.size() != edges + 1) throw NotEulerianError("Hierholzer: cycle doesn't cover all edges");
    iterations += cycle.size(); // reverse
    std::reverse(cycle.begin(), cycle.end());

    return cycle;
}
