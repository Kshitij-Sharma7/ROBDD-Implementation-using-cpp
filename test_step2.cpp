#include <iostream>
#include "Manager.h"

int main() {
    ClassProject::Manager m;
    
    std::cout << "Step 2: Testing with constants..." << std::endl;
    
    // Workaround for True - copy to non-const variable
    ClassProject::BDD_ID true_copy = m.True();
    std::cout << "True ID (copy): " << true_copy << std::endl;
    
    m.visualizeBDD("step2_true.dot", true_copy);
    std::cout << "Visualized True constant" << std::endl;
    
    // Same for False
    ClassProject::BDD_ID false_copy = m.False();
    m.visualizeBDD("step2_false.dot", false_copy);
    std::cout << "Visualized False constant" << std::endl;
    
    return 0;
}
