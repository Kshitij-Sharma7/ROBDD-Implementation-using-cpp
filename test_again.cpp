#include <iostream>
#include "src/Manager.h"

int main() {
    ClassProject::Manager m;
    
    auto a = m.createVar("a");
    auto b = m.createVar("b");
    auto c = m.createVar("c");
    auto d = m.createVar("d");
    
    auto a_and_b = m.and2(a, b);
    auto c_or_d = m.or2(c, d);
    
    std::cout << "=== Current test ===\n\n";
    
    std::cout << "1. isVariable():\n";
    std::cout << "   isVariable(a) = " << m.isVariable(a) << "\n";
    std::cout << "   isVariable(b) = " << m.isVariable(b) << "\n";
    std::cout << "   isVariable(a AND b) = " << m.isVariable(a_and_b) << "\n\n";
    
    std::cout << "2. coFactorFalse(c OR d, d) = c:\n";
    std::cout << "   c = " << c << ", d = " << d << "\n";
    std::cout << "   c OR d = " << c_or_d << "\n";
    auto result = m.coFactorFalse(c_or_d, d);
    std::cout << "   coFactorFalse(c OR d, d) = " << result << "\n";
    std::cout << "   Equal to c? " << (result == c ? "YES" : "NO") << "\n\n";
    
    std::cout << "3. coFactorFalse(a AND b, b) = False:\n";
    result = m.coFactorFalse(a_and_b, b);
    std::cout << "   coFactorFalse(a AND b, b) = " << result << "\n";
    std::cout << "   False = " << m.False() << "\n";
    std::cout << "   Equal to False? " << (result == m.False() ? "YES" : "NO") << "\n";
    
    return 0;
}
