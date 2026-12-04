#pragma once

#include "Graph.hpp"

template <typename T>
class PartialOrder{
public:
    static ArraySequence<int> FindMinimal(const Graph<T>& g);
    static ArraySequence<int> FindMaximal(const Graph<T>& g);
    static bool IsAcyclic(const Graph<T>& g);
    static Graph<T> BuildHasseDiagram(const Graph<T>& g, bool useBFS = true);
    static ArraySequence<int> GetLevels(const Graph<T>& g);
};


template <typename T>
inline ArraySequence<int> PartialOrder<T>::FindMinimal(const Graph<T>& g) {
    ArraySequence<int> result;
    for (int v = 0; v < g.GetVertexCount(); v++) {
        if (g.GetIncomingNeighbors(v).GetCount() == 0) result.PushBack(v);
    }
    return result;
}

template <typename T>
inline ArraySequence<int> PartialOrder<T>::FindMaximal(const Graph<T>& g) {
    ArraySequence<int> result;
    for (int v = 0; v < g.GetVertexCount(); v++) {
        if (g.GetNeighbors(v).GetCount() == 0) result.PushBack(v);
    }
    return result;
}

template <typename T>
inline bool PartialOrder<T>::IsAcyclic(const Graph<T>& g) {
    int n = g.GetVertexCount();
    ArraySequence<int> inDegree;
    for (int i = 0; i < n; i++) inDegree.PushBack(0);
    for (int v = 0; v < n; v++) {
        auto neighbors = g.GetNeighbors(v);
        for (int i = 0; i < neighbors.GetCount(); i++) {
            int to = neighbors.Get(i);
            inDegree.Set(to, inDegree.Get(to) + 1);
        }
    }
    ArraySequence<int> queue;
    for (int i = 0; i < n; i++) {
        if (inDegree.Get(i) == 0) queue.PushBack(i);
    }
    int processed = 0;
    int head = 0;
    while (head < queue.GetCount()) {
        int v = queue.Get(head++);
        processed++;
        auto neighbors = g.GetNeighbors(v);
        for (int i = 0; i < neighbors.GetCount(); i++) {
            int to = neighbors.Get(i);
            inDegree.Set(to, inDegree.Get(to) - 1);
            if (inDegree.Get(to) == 0) queue.PushBack(to);
        }
    }
    return processed == n;
}



template <typename T>
inline Graph<T> PartialOrder<T>::BuildHasseDiagram(const Graph<T>& g, bool useBFS) {
    int n = g.GetVertexCount();
    if (!IsAcyclic(g)) 
        throw std::invalid_argument("PartialOrder::BuildHasseDiagram: graph must be acyclic");
    ArraySequence<bool> reach;
    for (int i = 0; i < n * n; i++) reach.PushBack(false);
    if (useBFS) {
        for (int start = 0; start < n; start++) {
            ArraySequence<int> queue;
            queue.PushBack(start);
            int head = 0;
            reach.Set(start * n + start, true);
            while (head < queue.GetCount()) {
                int u = queue.Get(head++);
                auto nb = g.GetNeighbors(u);
                for (int i = 0; i < nb.GetCount(); ++i) {
                    int v = nb.Get(i);
                    if (!reach.Get(start * n + v)) {
                        reach.Set(start * n + v, true);
                        queue.PushBack(v);
                    }
                }
            }
        }
    } else {
        for (int u = 0; u < n; u++) {
            auto nb = g.GetNeighbors(u);
            for (int i = 0; i < nb.GetCount(); ++i) {
                reach.Set(u * n + nb.Get(i), true);
            }
        }
        for (int w = 0; w < n; w++) {
            for (int u = 0; u < n; u++) {
                if (!reach.Get(u * n + w)) continue;
                for (int v = 0; v < n; v++) {
                    if (reach.Get(w * n + v)) {
                        reach.Set(u * n + v, true);
                    }
                }
            }
        }
    }

    Graph<T> hasse(n);
    for (int i = 0; i < n; i++) {
        hasse.SetVertexData(i, g.GetVertexData(i));
    }
    for (int u = 0; u < n; u++) {
        auto nb = g.GetNeighbors(u);
        for (int i = 0; i < nb.GetCount(); ++i) {
            int v = nb.Get(i);
            bool isTransitive = false;
            for (int w = 0; w < n; w++) {
                if (w == u || w == v) continue;
                if (reach.Get(u * n + w) && reach.Get(w * n + v)) {
                    isTransitive = true;
                    break;
                }
            }
            if (!isTransitive) {
                hasse.AddEdge(u, v);
            }
        }
    }
    return hasse;
}

template <typename T>
inline ArraySequence<int> PartialOrder<T>::GetLevels(const Graph<T>& g) {
    int n = g.GetVertexCount();
    ArraySequence<int> levels;
    ArraySequence<int> inDegree;
    ArraySequence<int> queue;
    for (int i = 0; i < n; i++) {
        levels.PushBack(0);
        inDegree.PushBack(
            g.GetIncomingNeighbors(i).GetCount()
        );
        if (inDegree.Get(i) == 0)
            queue.PushBack(i);
    }
    int head = 0;
    int processed = 0;
    while (head < queue.GetCount()) {
        int v = queue.Get(head++);
        processed++;
        auto neighbors = g.GetNeighbors(v);
        for (int i = 0; i < neighbors.GetCount(); i++) {
            int to = neighbors.Get(i);
            int newLevel = levels.Get(v) + 1;
            if (newLevel > levels.Get(to))
                levels.Set(to, newLevel);
            inDegree.Set(to, inDegree.Get(to) - 1);
            if (inDegree.Get(to) == 0)
                queue.PushBack(to);
        }
    }
    if (processed != n)
        throw std::invalid_argument(
            "Graph contains a cycle"
        );
    return levels;
}
