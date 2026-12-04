#include <gtest/gtest.h>
#include "Graph.hpp"
#include <stdexcept>


TEST(GraphTest, EmptyGraph) {
    Graph<int> g;
    EXPECT_EQ(g.GetVertexCount(), 0);
}

TEST(GraphTest, InitGraph) {
    Graph<int> g(5);
    EXPECT_EQ(g.GetVertexCount(), 5);
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(g.GetVertexData(i), 0);
    }
}

TEST(GraphTest, SetGetVertexData) {
    Graph<std::string> g(3);
    g.SetVertexData(0, "A");
    g.SetVertexData(1, "B");
    g.SetVertexData(2, "C");
    EXPECT_EQ(g.GetVertexData(0), "A");
    EXPECT_EQ(g.GetVertexData(1), "B");
    EXPECT_EQ(g.GetVertexData(2), "C");
}

TEST(GraphTest, VertexDataOutOfRange) {
    Graph<int> g(2);
    EXPECT_THROW(g.SetVertexData(-1, 10), std::out_of_range);
    EXPECT_THROW(g.SetVertexData(2, 10), std::out_of_range);
    EXPECT_THROW(g.GetVertexData(-1), std::out_of_range);
    EXPECT_THROW(g.GetVertexData(2), std::out_of_range);
}

TEST(GraphTest, AddEdgeAndHasEdge) {
    Graph<int> g(3);
    EXPECT_FALSE(g.HasEdge(0, 1));
    g.AddEdge(0, 1);
    EXPECT_TRUE(g.HasEdge(0, 1));
    EXPECT_FALSE(g.HasEdge(1, 0)); 
    EXPECT_FALSE(g.HasEdge(0, 2));
}

TEST(GraphTest, AddEdgeOutOfRange) {
    Graph<int> g(3);
    EXPECT_THROW(g.AddEdge(-1, 0), std::out_of_range);
    EXPECT_THROW(g.AddEdge(0, 3), std::out_of_range);
}

TEST(GraphTest, HasEdgeOutOfRangeReturnsFalse) {
    Graph<int> g(3);
    EXPECT_FALSE(g.HasEdge(-1, 0));
    EXPECT_FALSE(g.HasEdge(0, 3));
}

TEST(GraphTest, GetNeighbors) {
    Graph<int> g(4);
    g.AddEdge(0, 1);
    g.AddEdge(0, 3);
    auto neighbors = g.GetNeighbors(0);
    EXPECT_EQ(neighbors.GetCount(), 2);
    EXPECT_EQ(neighbors.Get(0), 1);
    EXPECT_EQ(neighbors.Get(1), 3);
    auto emptyNeighbors = g.GetNeighbors(2);
    EXPECT_EQ(emptyNeighbors.GetCount(), 0);
}

TEST(GraphTest, GetIncomingNeighbors) {
    Graph<int> g(4);
    g.AddEdge(1, 2);
    g.AddEdge(3, 2);
    auto incoming = g.GetIncomingNeighbors(2);
    EXPECT_EQ(incoming.GetCount(), 2);
    EXPECT_EQ(incoming.Get(0), 1);
    EXPECT_EQ(incoming.Get(1), 3);
    auto emptyIncoming = g.GetIncomingNeighbors(0);
    EXPECT_EQ(emptyIncoming.GetCount(), 0);
}

TEST(GraphTest, GetNeighborsOutOfRange) {
    Graph<int> g(3);
    EXPECT_THROW(g.GetNeighbors(-1), std::out_of_range);
    EXPECT_THROW(g.GetNeighbors(3), std::out_of_range);
    EXPECT_THROW(g.GetIncomingNeighbors(-1), std::out_of_range);
    EXPECT_THROW(g.GetIncomingNeighbors(3), std::out_of_range);
}