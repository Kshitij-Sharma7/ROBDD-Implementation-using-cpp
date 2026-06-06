#include <gtest/gtest.h>
#include "Manager.h"
#include <fstream>

TEST(VizTest, VariableVisualization) {
    ClassProject::Manager m;
    
    // Create a variable (non-const, so it works)
    ClassProject::BDD_ID var = m.createVar("X");
    
    // This should work fine
    m.visualizeBDD("test_var.dot", var);
    
    std::ifstream file("test_var.dot");
    ASSERT_TRUE(file.good());
    
    std::cout << "✓ Variable visualization works" << std::endl;
}

TEST(VizTest, TrueConstantWorkaround) {
    ClassProject::Manager m;
    
    // Workaround: copy True to non-const variable
    ClassProject::BDD_ID true_id = m.True();
    
    m.visualizeBDD("test_true.dot", true_id);
    
    std::ifstream file("test_true.dot");
    ASSERT_TRUE(file.good());
    
    std::cout << "✓ True constant visualization (with workaround)" << std::endl;
}

TEST(VizTest, ANDVisualization) {
    ClassProject::Manager m;
    
    ClassProject::BDD_ID a = m.createVar("A");
    ClassProject::BDD_ID b = m.createVar("B");
    ClassProject::BDD_ID and_result = m.and2(a, b);
    
    m.visualizeBDD("test_and.dot", and_result);
    
    std::ifstream file("test_and.dot");
    EXPECT_TRUE(file.good());
    
    if (file.good()) {
        std::cout << "✓ AND operation visualization works" << std::endl;
    }
}
