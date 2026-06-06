#include <iostream>
#include "src/Manager.h"

int main() {
    ClassProject::Manager m;
    
    auto a = m.createVar("a");
    auto b = m.createVar("b");
    auto a_and_b = m.and2(a, b);
    
    std::cout << "Debug info:\n";
    std::cout << "a = " << a << "\n";
    std::cout << "b = " << b << "\n";
    std::cout << "a AND b = " << a_and_b << "\n";
    std::cout << "True = " << m.True() << "\n";
    std::cout << "False = " << m.False() << "\n";
    
    // Check node structure
    if (a_and_b < 10) {  // Assuming small ID
        std::cout << "\nNode " << a_and_b << " structure:\n";
        std::cout << "  high = " << m.coFactorTrue(a_and_b) << "\n";
        std::cout << "  low = " << m.coFactorFalse(a_and_b) << "\n";
        std::cout << "  topVar = " << m.topVar(a_and_b) << "\n";
    }
    
    std::cout << "\nisVariable(a AND b) = " << m.isVariable(a_and_b) << "\n";
    
    return 0;
}
