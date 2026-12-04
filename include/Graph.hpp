#pragma once

#include <stdexcept>
#include <string>
#include <ArraySequence.hpp>

template <typename T>
class Graph {
private:
    int vertexCount;
    ArraySequence<T> vertices;
    ArraySequence<int> adjacencyMatrix;

    int Index(int from, int to) const;

public:
    Graph();
    Graph(int n);

    int GetVertexCount() const;
    void SetVertexData(int index, const T& data);
    void RemoveEdge(int from, int to);
    T GetVertexData(int index) const;
    void AddEdge(int from, int to);
    bool HasEdge(int from, int to) const;
    int AddVertex(const T& data);
    void RemoveVertex(int index);
    ArraySequence<int> GetNeighbors(int v) const;
    ArraySequence<int> GetIncomingNeighbors(int v) const;
};


template <typename T>
int Graph<T>::Index(int from, int to) const {
    return from * vertexCount + to;
}

template <typename T>
Graph<T>::Graph() : vertexCount(0) {}

template <typename T>
Graph<T>::Graph(int n) : vertexCount(n) {
    if (n < 0)
        throw std::invalid_argument("Graph: negative vertex count");
    for (int i = 0; i < n * n; i++) {
        adjacencyMatrix.PushBack(0);
    }
    for (int i = 0; i < n; i++) {
        vertices.PushBack(T());
    }
}

template <typename T>
int Graph<T>::GetVertexCount() const { return vertexCount; }

template <typename T>
void Graph<T>::SetVertexData(int index, const T& data){
    if(index < 0 || index >= vertexCount)
        throw std::out_of_range("Graph::SetVertexData: index out of range");
    vertices.Set(index, data);
}

template <typename T>
T Graph<T>::GetVertexData(int index) const {
    if(index < 0 || index >= vertexCount)
        throw std::out_of_range("Graph::GetVertexData: index out of range");
    return vertices.Get(index);
}

template <typename T>
void Graph<T>::AddEdge(int from, int to){
    if(from < 0 || from >= vertexCount || to < 0 || to >= vertexCount)
        throw std::out_of_range("Graph::AddEdge: vertex index out of range");
    adjacencyMatrix.Set(Index(from, to), 1);
}

template <typename T>
bool Graph<T>::HasEdge(int from, int to) const {
    if (from < 0 || from >= vertexCount || to < 0 || to >= vertexCount) return false;
        return adjacencyMatrix.Get(Index(from, to)) != 0;
}

template <typename T>
ArraySequence<int> Graph<T>::GetNeighbors(int v) const {
    if (v < 0 || v >= vertexCount)
        throw std::out_of_range("Graph::GetNeighbors: index out of range");
    ArraySequence<int> result;
    for (int j = 0; j < vertexCount; j++) {
        if (adjacencyMatrix.Get(Index(v, j)) != 0) result.PushBack(j);
    }
    return result;
}

template <typename T>
ArraySequence<int> Graph<T>::GetIncomingNeighbors(int v) const {
    if (v < 0 || v >= vertexCount)
            throw std::out_of_range("Graph::GetIncomingNeighbors: index out of range");
        ArraySequence<int> result;
        for (int i = 0; i < vertexCount; i++) {
            if (adjacencyMatrix.Get(Index(i, v)) != 0) result.PushBack(i);
        }
        return result;
}

template <typename T>
void Graph<T>::RemoveEdge(int from, int to) {
    if (from < 0 || from >= vertexCount || to < 0 || to >= vertexCount)
        throw std::out_of_range("Graph::RemoveEdge: vertex index out of range");
    adjacencyMatrix.Set(Index(from, to), 0);
}

template <typename T>
int Graph<T>::AddVertex(const T& data) {
    int oldCount = vertexCount;
    int newCount = oldCount + 1;

    ArraySequence<int> newMatrix;

    for (int i = 0; i < newCount; i++) {
        for (int j = 0; j < newCount; j++) {
            if (i < oldCount && j < oldCount) {
                newMatrix.PushBack(
                    adjacencyMatrix.Get(Index(i, j))
                );
            } else {
                newMatrix.PushBack(0);
            }
        }
    }

    vertices.PushBack(data);
    adjacencyMatrix = newMatrix;
    vertexCount = newCount;

    return oldCount;
}

template <typename T>
void Graph<T>::RemoveVertex(int index) {
    if (index < 0 || index >= vertexCount)
        throw std::out_of_range(
            "Graph::RemoveVertex: index out of range"
        );
    ArraySequence<T> newVertices;
    ArraySequence<int> newMatrix;
    for (int i = 0; i < vertexCount; i++) {
        if (i != index)
            newVertices.PushBack(vertices.Get(i));
    }
    for (int i = 0; i < vertexCount; i++) {
        if (i == index) continue;
        for (int j = 0; j < vertexCount; j++) {
            if (j == index) continue;
            newMatrix.PushBack(
                adjacencyMatrix.Get(Index(i, j))
            );
        }
    }
    vertices = newVertices;
    adjacencyMatrix = newMatrix;
    vertexCount--;
}

