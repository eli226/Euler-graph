#include <fstream>
#include <iostream>
#include <chrono>
#include "../include/euler_graph.h"
#include <../include/graph_rand.h>

int main() {
    std::ifstream in;
    std::ofstream out;
    in.open("../data/data.txt");
    out.open("../data/out.txt");

    try {
        if (in.is_open() && out.is_open()) {
            graph_rand rd(10000);
            euler_graph obj(rd.genGraph());
            try {
                std::vector<int> cycle;
                obj.makeEulerian();
                // auto t0 = std::chrono::steady_clock::now();
                // cycle = obj.fleurysAlgorithm();
                // auto t1 = std::chrono::steady_clock::now();
                // std::cout << std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count() << "ms\n";
                // for (int to : cycle) {
                //     out << to << " ";
                // }
                auto t2 = std::chrono::steady_clock::now();
                cycle = obj.hierholzersAlgorithm();
                auto t3 = std::chrono::steady_clock::now();
                std::cout << std::chrono::duration_cast<std::chrono::milliseconds>(t3 - t2).count() << " ms\n";
                for (int to : cycle) {
                    out << to << " ";
                }
            } catch (const NotEulerianError& e) {
                out << "Graph can't be Eulerian: " << e.what() << '\n';
            }
        }
    } catch (const std::exception& e) {
        std::cerr <<e.what() << '\n';
        return 1;
    }

    in.close();
    out.close();

    return 0;
}