#include <iostream>
#include "Manager.h"

int main() {
    ClassProject::Manager m;
    
    std::cout << "Step 1: Testing with non-const variable..." << std::endl;
    
    // Create a non-const variable
    ClassProject::BDD_ID my_var = m.createVar("test");
    std::cout << "Created variable with ID: " << my_var << std::endl;
    
    // This should work - my_var is non-const
    m.visualizeBDD("step1.dot", my_var);
    std::cout << "Called visualizeBDD with variable" << std::endl;
    
    return 0;
}
