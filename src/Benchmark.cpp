#include <iostream>
#include <chrono>
#include <random>
#include <iomanip>
#include <string>
#include <windows.h>
#include "Graph.hpp"
#include "PartialOrder.hpp"
#include <ArraySequence.hpp>


template <typename Func>
double MeasureTimeMs(Func func) {
    auto start = std::chrono::high_resolution_clock::now();
    func();
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = end - start;
    return duration.count();
}

Graph<int> GenerateRandomDAG(int n, int edgesPerVertex) {
    Graph<int> g(n);
    std::mt19937 rng(42);
    for (int u = 0; u < n; ++u) {
        for (int k = 0; k < edgesPerVertex; ++k) {
            if (u + 1 < n) {
                std::uniform_int_distribution<int> dist(u + 1, n - 1);
                int v = dist(rng);
                g.AddEdge(u, v);
            }
        }
    }
    return g;
}

Graph<int> GenerateLinearGraph(int n) {
    Graph<int> g(n);
    for (int i = 0; i < n - 1; ++i) {
        g.AddEdge(i, i + 1);
    }
    return g;
}

Graph<int> GenerateTransitiveClosure(int n) {
    Graph<int> g(n);
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            g.AddEdge(i, j);
        }
    }
    return g;
}

int main() {
    SetConsoleOutputCP(65001);

    std::cout << "Запуск бенчмарка алгоритмов частичного порядка\n";

    ArraySequence<int> sizes;
    sizes.PushBack(10);
    sizes.PushBack(50);
    sizes.PushBack(100);
    sizes.PushBack(200);
    sizes.PushBack(500);

    for (int i = 0; i < sizes.GetCount(); ++i) {
        int n = sizes.Get(i);
        std::cout << "Размер графа: " << n << " вершин\n";

        std::cout << std::fixed << std::setprecision(2);

        {
            Graph<int> g = GenerateRandomDAG(n, 3);
            
            double tAcyclic = MeasureTimeMs([&]() { PartialOrder<int>::IsAcyclic(g); });
            double tMin     = MeasureTimeMs([&]() { PartialOrder<int>::FindMinimal(g); });
            double tMax     = MeasureTimeMs([&]() { PartialOrder<int>::FindMaximal(g); });
            
            std::cout << "  Случайный DAG:\n"
                      << "    IsAcyclic    = " << tAcyclic << " мс\n"
                      << "    Minimal  = " << tMin << " мс\n"
                      << "    Maximal  = " << tMax << " мс\n";
            
            std::cout << "    Hasse (BFS)  = " << std::flush;
            double tHasseBFS = MeasureTimeMs([&]() { PartialOrder<int>::BuildHasseDiagram(g, true); });
            std::cout << tHasseBFS << " мс\n";
            
            std::cout << "    Hasse (Floyd)= " << std::flush;
            double tHasseFW = MeasureTimeMs([&]() { PartialOrder<int>::BuildHasseDiagram(g, false); });
            std::cout << tHasseFW << " мс\n";
        }

        {
            Graph<int> g = GenerateLinearGraph(n);
            
            double tAcyclic = MeasureTimeMs([&]() { PartialOrder<int>::IsAcyclic(g); });
            double tMin     = MeasureTimeMs([&]() { PartialOrder<int>::FindMinimal(g); });
            double tMax     = MeasureTimeMs([&]() { PartialOrder<int>::FindMaximal(g); });
            
            std::cout << "  Линейный граф:\n"
                      << "    IsAcyclic    = " << tAcyclic << " мс\n"
                      << "    Minimal  = " << tMin << " мс\n"
                      << "    Maximal  = " << tMax << " мс\n";
            
            std::cout << "    Hasse (BFS)  = " << std::flush;
            double tHasseBFS = MeasureTimeMs([&]() { PartialOrder<int>::BuildHasseDiagram(g, true); });
            std::cout << tHasseBFS << " мс\n";
            
            std::cout << "    Hasse (Floyd)= " << std::flush;
            double tHasseFW = MeasureTimeMs([&]() { PartialOrder<int>::BuildHasseDiagram(g, false); });
            std::cout << tHasseFW << " мс\n";
        }

        {
            Graph<int> g = GenerateTransitiveClosure(n);
            
            double tAcyclic = MeasureTimeMs([&]() { PartialOrder<int>::IsAcyclic(g); });
            double tMin     = MeasureTimeMs([&]() { PartialOrder<int>::FindMinimal(g); });
            double tMax     = MeasureTimeMs([&]() { PartialOrder<int>::FindMaximal(g); });
            
            std::cout << "  Плотный граф:\n"
                      << "    IsAcyclic    = " << tAcyclic << " мс\n"
                      << "    Minimal  = " << tMin << " мс\n"
                      << "    Maximal  = " << tMax << " мс\n";
            
            std::cout << "    Hasse (BFS)  = " << std::flush;
            double tHasseBFS = MeasureTimeMs([&]() { PartialOrder<int>::BuildHasseDiagram(g, true); });
            std::cout << tHasseBFS << " мс\n";
            
            std::cout << "    Hasse (Floyd)= " << std::flush;
            double tHasseFW = MeasureTimeMs([&]() { PartialOrder<int>::BuildHasseDiagram(g, false); });
            std::cout << tHasseFW << " мс\n";
        }
        
        std::cout << "\n";
    }

    std::cout << "Бенчмарк завершён.\n";
    return 0;
}