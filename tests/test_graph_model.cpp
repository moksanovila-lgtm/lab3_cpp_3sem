#include <gtest/gtest.h>
#include "GraphModel.hpp"
#include "Task.hpp"


TEST(GraphModelTest, AddAndGetTask) {
    GraphModel model;
    int id1 = model.AddTask("Код", "Написать код");
    int id2 = model.AddTask("Тесты", "Написать тесты");
    EXPECT_EQ(model.GetTaskCount(), 2);
    EXPECT_EQ(id1, 0);
    EXPECT_EQ(id2, 1);
    Task t1 = model.GetTask(0);
    EXPECT_EQ(t1.name, "Код");
    EXPECT_EQ(t1.description, "Написать код");
    EXPECT_FALSE(t1.completed);
}

TEST(GraphModelTest, CannotAddDuplicateTask) {
    GraphModel model;
    model.AddTask("Код");
    EXPECT_THROW(model.AddTask("Код"), std::invalid_argument);
}

TEST(GraphModelTest, CannotAddEmptyTask) {
    GraphModel model;
    EXPECT_THROW(model.AddTask("   "), std::invalid_argument);
}

TEST(GraphModelTest, EditTask) {
    GraphModel model;
    int id = model.AddTask("Код");
    model.EditTask(id, "Новый код", "Новое описание");
    Task t = model.GetTask(id);
    EXPECT_EQ(t.name, "Новый код");
    EXPECT_EQ(t.description, "Новое описание");
}

TEST(GraphModelTest, FindTaskByName) {
    GraphModel model;
    model.AddTask("Код");
    model.AddTask("Тесты");
    EXPECT_EQ(model.FindTask("Код"), 0);
    EXPECT_EQ(model.FindTask("Тесты"), 1);
    EXPECT_EQ(model.FindTask("Нет такой"), -1);
}

TEST(GraphModelTest, RemoveTask) {
    GraphModel model;
    int id1 = model.AddTask("Код");
    int id2 = model.AddTask("Тесты");
    model.AddDependency(id1, id2); 
    EXPECT_EQ(model.GetTaskCount(), 2);
    model.RemoveTask(id1);
    EXPECT_EQ(model.GetTaskCount(), 1);
    EXPECT_EQ(model.FindTask("Код"), -1);
    int testId = model.FindTask("Тесты");
    EXPECT_NE(testId, -1);
}

TEST(GraphModelTest, AddDependency) {
    GraphModel model;
    int a = model.AddTask("A");
    int b = model.AddTask("B");
    model.AddDependency(a, b);
    EXPECT_TRUE(model.HasDependency(a, b));
    EXPECT_FALSE(model.HasDependency(b, a));
}

TEST(GraphModelTest, CannotAddSelfDependency) {
    GraphModel model;
    int a = model.AddTask("A");
    EXPECT_THROW(model.AddDependency(a, a), std::invalid_argument);
}

TEST(GraphModelTest, CannotCreateCycle) {
    GraphModel model;
    int a = model.AddTask("A");
    int b = model.AddTask("B");
    int c = model.AddTask("C");
    model.AddDependency(a, b); 
    model.AddDependency(b, c); 
    EXPECT_THROW(model.AddDependency(c, a), std::invalid_argument);
    EXPECT_FALSE(model.HasDependency(c, a));
}

TEST(GraphModelTest, GetPredecessorsAndSuccessors) {
    GraphModel model;
    int a = model.AddTask("A");
    int b = model.AddTask("B");
    int c = model.AddTask("C");
    model.AddDependency(a, b);
    model.AddDependency(a, c);
    auto succA = model.GetSuccessors(a);
    EXPECT_EQ(succA.GetCount(), 2);   
    auto predB = model.GetPredecessors(b);
    EXPECT_EQ(predB.GetCount(), 1);
    EXPECT_EQ(predB.Get(0), a);
}

TEST(GraphModelTest, TaskCompletion) {
    GraphModel model;
    int a = model.AddTask("A");
    int b = model.AddTask("B");
    model.AddDependency(a, b); 
    EXPECT_THROW(model.CompleteTask(b), std::logic_error);
    EXPECT_NO_THROW(model.CompleteTask(a));
    EXPECT_TRUE(model.IsCompleted(a));
    EXPECT_EQ(model.GetCompletedCount(), 1);
    EXPECT_NO_THROW(model.CompleteTask(b));
    EXPECT_EQ(model.GetCompletedCount(), 2);
    EXPECT_DOUBLE_EQ(model.GetProgress(), 100.0);
}

TEST(GraphModelTest, CannotCompleteTaskTwice) {
    GraphModel model;
    int a = model.AddTask("A");
    model.CompleteTask(a);
    EXPECT_NO_THROW(model.CompleteTask(a)); 
    EXPECT_EQ(model.GetCompletedCount(), 1);
}

TEST(GraphModelTest, CannotAddDependencyToCompletedTask) {
    GraphModel model;
    int a = model.AddTask("A");
    int b = model.AddTask("B");
    model.CompleteTask(b); 
    EXPECT_THROW(model.AddDependency(a, b), std::logic_error);
}

TEST(GraphModelTest, IsAvailable) {
    GraphModel model;
    int a = model.AddTask("A");
    int b = model.AddTask("B");
    model.AddDependency(a, b); 
    EXPECT_TRUE(model.IsAvailable(a)); 
    EXPECT_FALSE(model.IsAvailable(b)); 
    model.CompleteTask(a);
    EXPECT_TRUE(model.IsAvailable(b));  
    EXPECT_FALSE(model.IsAvailable(a)); 
}

TEST(GraphModelTest, HasseDiagram) {
    GraphModel model;
    int a = model.AddTask("A");
    int b = model.AddTask("B");
    int c = model.AddTask("C");
    model.AddDependency(a, b);
    model.AddDependency(b, c);
    model.AddDependency(a, c);
    EXPECT_FALSE(model.IsHasseBuilt());
    model.BuildHasse();
    EXPECT_TRUE(model.IsHasseBuilt());
    const auto& hasse = model.GetHasse();
    EXPECT_TRUE(hasse.HasEdge(a, b));
    EXPECT_TRUE(hasse.HasEdge(b, c));
    EXPECT_FALSE(hasse.HasEdge(a, c)); 
}

TEST(GraphModelTest, HasseInvalidatedOnChange) {
    GraphModel model;
    int a = model.AddTask("A");
    model.BuildHasse();
    EXPECT_TRUE(model.IsHasseBuilt());
    model.AddTask("B");
    EXPECT_FALSE(model.IsHasseBuilt());
}