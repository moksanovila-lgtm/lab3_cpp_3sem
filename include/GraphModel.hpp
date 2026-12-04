#pragma once

#include <stdexcept>
#include <string>

#include "Graph.hpp"
#include "PartialOrder.hpp"
#include "Task.hpp"

class GraphModel {
private:
    Graph<Task> graph;
    Graph<Task> hasseDiagram;

    bool hasseBuilt = false;

    void InvalidateHasse();

    void ValidateIndex(int index) const;

    bool NameExists(
        const std::string& name,
        int exceptIndex = -1
    ) const;

public:
    GraphModel() = default;

    void Clear();
    int GetTaskCount() const;

    int AddTask(
        const std::string& name,
        const std::string& description = ""
    );

    void RemoveTask(int index);

    void EditTask(
        int index,
        const std::string& name,
        const std::string& description
    );

    Task GetTask(int index) const;

    int FindTask(const std::string& name) const;

    void AddDependency(int from, int to);
    void RemoveDependency(int from, int to);

    bool HasDependency(int from, int to) const;

    ArraySequence<int> GetPredecessors(int index) const;
    ArraySequence<int> GetSuccessors(int index) const;

    bool CheckCycles() const;

    ArraySequence<int> FindMinimal() const;
    ArraySequence<int> FindMaximal() const;
    ArraySequence<int> FindAvailable() const;

    ArraySequence<int> GetLevels() const;

    bool IsAvailable(int index) const;
    bool IsCompleted(int index) const;

    void CompleteTask(int index);
    void UncompleteTask(int index);

    int GetCompletedCount() const;
    double GetProgress() const;

    void BuildHasse();
    bool IsHasseBuilt() const;

    const Graph<Task>& GetGraph() const;
    const Graph<Task>& GetHasse() const;
};


inline void GraphModel::InvalidateHasse() {
    hasseBuilt = false;
}

inline void GraphModel::ValidateIndex(int index) const {
    if (index < 0 || index >= graph.GetVertexCount())
        throw std::out_of_range("Invalid task index");
}

inline bool GraphModel::NameExists(
    const std::string& name,
    int exceptIndex
) const {
    for (int i = 0; i < graph.GetVertexCount(); i++) {
        if (i == exceptIndex) continue;

        if (graph.GetVertexData(i).name == name)
            return true;
    }

    return false;
}

inline void GraphModel::Clear() {
    graph = Graph<Task>();
    hasseDiagram = Graph<Task>();
    hasseBuilt = false;
}

inline int GraphModel::GetTaskCount() const {
    return graph.GetVertexCount();
}

inline int GraphModel::AddTask(
    const std::string& name,
    const std::string& description
) {
    if (name.find_first_not_of(" \t\r\n") == std::string::npos)
        throw std::invalid_argument("Task name is empty");

    if (NameExists(name))
        throw std::invalid_argument("Task already exists");

    Task task;
    task.name = name;
    task.description = description;
    task.completed = false;

    int index = graph.AddVertex(task);

    InvalidateHasse();

    return index;
}

inline void GraphModel::RemoveTask(int index) {
    ValidateIndex(index);

    graph.RemoveVertex(index);

    InvalidateHasse();
}

inline void GraphModel::EditTask(
    int index,
    const std::string& name,
    const std::string& description
) {
    ValidateIndex(index);

    if (name.find_first_not_of(" \t\r\n") == std::string::npos)
        throw std::invalid_argument("Task name is empty");

    if (NameExists(name, index))
        throw std::invalid_argument("Task already exists");

    Task task = graph.GetVertexData(index);

    task.name = name;
    task.description = description;

    graph.SetVertexData(index, task);

    InvalidateHasse();
}

inline Task GraphModel::GetTask(int index) const {
    ValidateIndex(index);

    return graph.GetVertexData(index);
}

inline int GraphModel::FindTask(
    const std::string& name
) const {
    for (int i = 0; i < graph.GetVertexCount(); i++) {
        if (graph.GetVertexData(i).name == name)
            return i;
    }

    return -1;
}

inline void GraphModel::AddDependency(int from, int to) {
    ValidateIndex(from);
    ValidateIndex(to);

    if (from == to)
        throw std::invalid_argument(
            "Task cannot depend on itself"
        );

    if (graph.HasEdge(from, to))
        return;

    if (IsCompleted(to) && !IsCompleted(from))
        throw std::logic_error(
            "Completed task cannot depend on unfinished task"
        );

    graph.AddEdge(from, to);

    if (!PartialOrder<Task>::IsAcyclic(graph)) {
        graph.RemoveEdge(from, to);

        throw std::invalid_argument(
            "Dependency creates a cycle"
        );
    }

    InvalidateHasse();
}

inline void GraphModel::RemoveDependency(int from, int to) {
    ValidateIndex(from);
    ValidateIndex(to);

    graph.RemoveEdge(from, to);

    InvalidateHasse();
}

inline bool GraphModel::HasDependency(
    int from,
    int to
) const {
    ValidateIndex(from);
    ValidateIndex(to);

    return graph.HasEdge(from, to);
}

inline ArraySequence<int> GraphModel::GetPredecessors(
    int index
) const {
    ValidateIndex(index);

    return graph.GetIncomingNeighbors(index);
}

inline ArraySequence<int> GraphModel::GetSuccessors(
    int index
) const {
    ValidateIndex(index);

    return graph.GetNeighbors(index);
}

inline bool GraphModel::CheckCycles() const {
    return PartialOrder<Task>::IsAcyclic(graph);
}

inline ArraySequence<int> GraphModel::FindMinimal() const {
    return PartialOrder<Task>::FindMinimal(graph);
}

inline ArraySequence<int> GraphModel::FindMaximal() const {
    return PartialOrder<Task>::FindMaximal(graph);
}

inline ArraySequence<int> GraphModel::FindAvailable() const {
    ArraySequence<int> result;

    for (int i = 0; i < graph.GetVertexCount(); i++) {
        if (IsAvailable(i))
            result.PushBack(i);
    }

    return result;
}

inline ArraySequence<int> GraphModel::GetLevels() const {
    return PartialOrder<Task>::GetLevels(graph);
}

inline bool GraphModel::IsCompleted(int index) const {
    ValidateIndex(index);

    return graph.GetVertexData(index).completed;
}

inline bool GraphModel::IsAvailable(int index) const {
    ValidateIndex(index);

    if (IsCompleted(index))
        return false;

    auto predecessors = graph.GetIncomingNeighbors(index);

    for (int i = 0; i < predecessors.GetCount(); i++) {
        int predecessor = predecessors.Get(i);

        if (!IsCompleted(predecessor))
            return false;
    }

    return true;
}

inline void GraphModel::CompleteTask(int index) {
    ValidateIndex(index);

    if (IsCompleted(index))
        return;

    if (!IsAvailable(index))
        throw std::logic_error(
            "Task has unfinished predecessors"
        );

    Task task = graph.GetVertexData(index);

    task.completed = true;

    graph.SetVertexData(index, task);

    InvalidateHasse();
}

inline void GraphModel::UncompleteTask(int index) {
    ValidateIndex(index);

    if (!IsCompleted(index))
        return;

    auto successors = graph.GetNeighbors(index);

    for (int i = 0; i < successors.GetCount(); i++) {
        if (IsCompleted(successors.Get(i)))
            throw std::logic_error(
                "Task has completed successors"
            );
    }

    Task task = graph.GetVertexData(index);

    task.completed = false;

    graph.SetVertexData(index, task);

    InvalidateHasse();
}

inline int GraphModel::GetCompletedCount() const {
    int count = 0;

    for (int i = 0; i < graph.GetVertexCount(); i++) {
        if (IsCompleted(i))
            count++;
    }

    return count;
}

inline double GraphModel::GetProgress() const {
    int total = GetTaskCount();

    if (total == 0)
        return 0.0;

    return 100.0 * GetCompletedCount() / total;
}

inline void GraphModel::BuildHasse() {
    hasseDiagram =
        PartialOrder<Task>::BuildHasseDiagram(graph);

    hasseBuilt = true;
}

inline bool GraphModel::IsHasseBuilt() const {
    return hasseBuilt;
}

inline const Graph<Task>& GraphModel::GetGraph() const {
    return graph;
}

inline const Graph<Task>& GraphModel::GetHasse() const {
    if (!hasseBuilt)
        throw std::logic_error(
            "Hasse diagram is not built"
        );

    return hasseDiagram;
}