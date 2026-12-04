#include <gtest/gtest.h>
#include "PartialOrder.hpp"
#include <stdexcept>
#include <string>


TEST(PartialOrderTest, IsAcyclicEmpty) {
    Graph<int> g(0);
    EXPECT_TRUE(PartialOrder<int>::IsAcyclic(g));
}

TEST(PartialOrderTest, IsAcyclicSingleVertex) {
    Graph<int> g(1);
    EXPECT_TRUE(PartialOrder<int>::IsAcyclic(g));
}

TEST(PartialOrderTest, IsAcyclicLinear) {
    Graph<int> g(3);
    g.AddEdge(0, 1);
    g.AddEdge(1, 2);
    EXPECT_TRUE(PartialOrder<int>::IsAcyclic(g));
}

TEST(PartialOrderTest, IsAcyclicCycle) {
    Graph<int> g(3);
    g.AddEdge(0, 1);
    g.AddEdge(1, 2);
    g.AddEdge(2, 0);
    EXPECT_FALSE(PartialOrder<int>::IsAcyclic(g));
}

TEST(PartialOrderTest, IsAcyclicSelfLoop) {
    Graph<int> g(2);
    g.AddEdge(0, 1);
    g.AddEdge(1, 1);
    EXPECT_FALSE(PartialOrder<int>::IsAcyclic(g));
}

TEST(PartialOrderTest, MinMaxEmpty) {
    Graph<int> g(0);
    EXPECT_EQ(PartialOrder<int>::FindMinimal(g).GetCount(), 0);
    EXPECT_EQ(PartialOrder<int>::FindMaximal(g).GetCount(), 0);
}

TEST(PartialOrderTest, MinMaxLinearChain) {
    Graph<int> g(3);
    g.AddEdge(0, 1);
    g.AddEdge(1, 2);
    auto mins = PartialOrder<int>::FindMinimal(g);
    ASSERT_EQ(mins.GetCount(), 1);
    EXPECT_EQ(mins.Get(0), 0); 
    auto maxs = PartialOrder<int>::FindMaximal(g);
    ASSERT_EQ(maxs.GetCount(), 1);
    EXPECT_EQ(maxs.Get(0), 2); 
}

TEST(PartialOrderTest, MinMaxAntiChain) {
    Graph<int> g(3);
    auto mins = PartialOrder<int>::FindMinimal(g);
    EXPECT_EQ(mins.GetCount(), 3); 
    auto maxs = PartialOrder<int>::FindMaximal(g);
    EXPECT_EQ(maxs.GetCount(), 3); 
}

TEST(PartialOrderTest, MinMaxDiamond) {
    Graph<int> g(4);
    g.AddEdge(0, 1); g.AddEdge(0, 2);
    g.AddEdge(1, 3); g.AddEdge(2, 3);
    auto mins = PartialOrder<int>::FindMinimal(g);
    ASSERT_EQ(mins.GetCount(), 1);
    EXPECT_EQ(mins.Get(0), 0);
    auto maxs = PartialOrder<int>::FindMaximal(g);
    ASSERT_EQ(maxs.GetCount(), 1);
    EXPECT_EQ(maxs.Get(0), 3);
}

TEST(PartialOrderTest, HasseDiagramLinear) {
    Graph<int> g(3);
    g.AddEdge(0, 1);
    g.AddEdge(1, 2);
    Graph<int> hasse = PartialOrder<int>::BuildHasseDiagram(g);
    EXPECT_EQ(hasse.GetVertexCount(), 3);
    EXPECT_TRUE(hasse.HasEdge(0, 1));
    EXPECT_TRUE(hasse.HasEdge(1, 2));
    EXPECT_FALSE(hasse.HasEdge(0, 2)); 
}

TEST(PartialOrderTest, HasseDiagramLongPathWithTransitive) {
    Graph<int> g(4);
    g.AddEdge(0, 1); g.AddEdge(1, 2); g.AddEdge(2, 3);
    g.AddEdge(0, 2);
    g.AddEdge(0, 3); 
    g.AddEdge(1, 3); 
    Graph<int> hasse = PartialOrder<int>::BuildHasseDiagram(g);
    EXPECT_TRUE(hasse.HasEdge(0, 1));
    EXPECT_TRUE(hasse.HasEdge(1, 2));
    EXPECT_TRUE(hasse.HasEdge(2, 3));
    EXPECT_FALSE(hasse.HasEdge(0, 2));
    EXPECT_FALSE(hasse.HasEdge(0, 3));
    EXPECT_FALSE(hasse.HasEdge(1, 3));
}

TEST(PartialOrderTest, HasseDiagramDiamond) {
    Graph<int> g(4);
    g.AddEdge(0, 1); g.AddEdge(0, 2);
    g.AddEdge(1, 3); g.AddEdge(2, 3);
    g.AddEdge(0, 3); 

    Graph<int> hasse = PartialOrder<int>::BuildHasseDiagram(g);
    
    EXPECT_TRUE(hasse.HasEdge(0, 1));
    EXPECT_TRUE(hasse.HasEdge(0, 2));
    EXPECT_TRUE(hasse.HasEdge(1, 3));
    EXPECT_TRUE(hasse.HasEdge(2, 3));
    EXPECT_FALSE(hasse.HasEdge(0, 3)); 
}

TEST(PartialOrderTest, HasseDiagramCycleThrows) {
    Graph<int> g(3);
    g.AddEdge(0, 1);
    g.AddEdge(1, 2);
    g.AddEdge(2, 0);
    EXPECT_THROW(PartialOrder<int>::BuildHasseDiagram(g), std::invalid_argument);
}

TEST(PartialOrderTest, BothAlgorithmsGiveSameResult) {
    Graph<int> g(4);
    g.AddEdge(0, 1); 
    g.AddEdge(1, 2); 
    g.AddEdge(2, 3);
    g.AddEdge(0, 2); 
    g.AddEdge(0, 3); 
    Graph<int> hasseBFS = PartialOrder<int>::BuildHasseDiagram(g, true);
    Graph<int> hasseFW  = PartialOrder<int>::BuildHasseDiagram(g, false);
    for (int u = 0; u < 4; ++u) {
        for (int v = 0; v < 4; ++v) {
            EXPECT_EQ(hasseBFS.HasEdge(u, v), hasseFW.HasEdge(u, v))
                << "Mismatch at (" << u << ", " << v << ")";
        }
    }
}