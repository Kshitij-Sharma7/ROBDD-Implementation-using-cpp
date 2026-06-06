#include <iostream>
#include <fstream>
#include "Manager.h"

int main() {
    std::cout << "=== Standalone Visualization Test ===\n" << std::endl;
    
    ClassProject::Manager manager;
    
    // Test 1: Create and visualize a variable
    std::cout << "1. Creating variable 'input1'..." << std::endl;
    ClassProject::BDD_ID var1 = manager.createVar("input1");
    std::cout << "   ID: " << var1 << std::endl;
    
    manager.visualizeBDD("viz1_var.dot", var1);
    std::cout << "   File: viz1_var.dot" << std::endl;
    
    // Test 2: Create another variable and AND operation
    std::cout << "\n2. Creating variable 'input2'..." << std::endl;
    ClassProject::BDD_ID var2 = manager.createVar("input2");
    std::cout << "   ID: " << var2 << std::endl;
    
    std::cout << "   Computing input1 AND input2..." << std::endl;
    ClassProject::BDD_ID and_result = manager.and2(var1, var2);
    std::cout << "   Result ID: " << and_result << std::endl;
    
    manager.visualizeBDD("viz2_and.dot", and_result);
    std::cout << "   File: viz2_and.dot" << std::endl;
    
    // Test 3: Constants (with workaround)
    std::cout << "\n3. Visualizing constants..." << std::endl;
    ClassProject::BDD_ID true_copy = manager.True();
    ClassProject::BDD_ID false_copy = manager.False();
    
    manager.visualizeBDD("viz3_true.dot", true_copy);
    manager.visualizeBDD("viz3_false.dot", false_copy);
    std::cout << "   Files: viz3_true.dot, viz3_false.dot" << std::endl;
    
    // Test 4: Complex expression
    std::cout << "\n4. Creating complex expression..." << std::endl;
    ClassProject::BDD_ID a = manager.createVar("A");
    ClassProject::BDD_ID b = manager.createVar("B");
    ClassProject::BDD_ID c = manager.createVar("C");
    
    ClassProject::BDD_ID and_ab = manager.and2(a, b);
    ClassProject::BDD_ID or_abc = manager.or2(and_ab, c);
    
    manager.visualizeBDD("viz4_complex.dot", or_abc);
    std::cout << "   File: viz4_complex.dot" << std::endl;
    
    std::cout << "\n=== Test Complete ===" << std::endl;
    std::cout << "Check current directory for .dot files" << std::endl;
    
    return 0;
}
