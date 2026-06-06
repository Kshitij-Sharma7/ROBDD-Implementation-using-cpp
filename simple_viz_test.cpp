#include <iostream>
#include "Manager.h"

int main() {
    ClassProject::Manager m;
    
    std::cout << "=== Testing BDD Visualization ===\n" << std::endl;
    
    // Test 1: Visualize True
    std::cout << "1. Visualizing True..." << std::endl;
    m.visualizeBDD("output_true.dot", m.True());
    std::cout << "   Created: output_true.dot" << std::endl;
    
    // Test 2: Create and visualize a variable
    std::cout << "\n2. Creating variable 'a'..." << std::endl;
    auto a = m.createVar("a");
    m.visualizeBDD("output_var_a.dot", a);
    std::cout << "   Created: output_var_a.dot" << std::endl;
    
    // Test 3: Create AND operation
    std::cout << "\n3. Creating variable 'b' and computing a AND b..." << std::endl;
    auto b = m.createVar("b");
    auto and_ab = m.and2(a, b);
    m.visualizeBDD("output_and_ab.dot", and_ab);
    std::cout << "   Created: output_and_ab.dot" << std::endl;
    
    std::cout << "\n=== Test Complete ===" << std::endl;
    std::cout << "Check the current directory for .dot files" << std::endl;
    
    return 0;
}
