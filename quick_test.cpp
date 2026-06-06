#include <iostream>
#include "Manager.h"

int main() {
    ClassProject::Manager m;
    
    std::cout << "Testing BDD implementation from commit 14e6c01..." << std::endl;
    std::cout << "False: " << m.False() << std::endl;
    std::cout << "True: " << m.True() << std::endl;
    
    auto a = m.createVar("a");
    std::cout << "Created var a: " << a << std::endl;
    
    auto b = m.createVar("b");
    std::cout << "Created var b: " << b << std::endl;
    
    auto and_ab = m.and2(a, b);
    std::cout << "a AND b = " << and_ab << std::endl;
    
    auto or_ab = m.or2(a, b);
    std::cout << "a OR b = " << or_ab << std::endl;
    
    std::cout << "Unique table size: " << m.uniqueTableSize() << std::endl;
    
    return 0;
}
