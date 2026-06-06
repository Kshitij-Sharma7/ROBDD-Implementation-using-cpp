#include <iostream>
#include <fstream>
#include "Manager.h"

int main() {
    std::cout << "===========================================\n";
    std::cout << "   FINAL COMPREHENSIVE VISUALIZATION TEST  \n";
    std::cout << "===========================================\n\n";
    
    ClassProject::Manager m;
    
    // Test 1: Basic setup
    std::cout << "TEST 1: Basic Setup\n";
    std::cout << "--------------------\n";
    std::cout << "True ID: " << m.True() << " (should be 1)\n";
    std::cout << "False ID: " << m.False() << " (should be 0)\n";
    std::cout << "Initial table size: " << m.uniqueTableSize() << "\n\n";
    
    // Test 2: Create variables
    std::cout << "TEST 2: Creating Variables\n";
    std::cout << "--------------------------\n";
    ClassProject::BDD_ID a = m.createVar("A");
    ClassProject::BDD_ID b = m.createVar("B");
    ClassProject::BDD_ID c = m.createVar("C");
    std::cout << "A = " << a << ", B = " << b << ", C = " << c << "\n";
    std::cout << "Table size after 3 vars: " << m.uniqueTableSize() << "\n\n";
    
    // Test 3: Basic operations
    std::cout << "TEST 3: Basic Operations\n";
    std::cout << "------------------------\n";
    ClassProject::BDD_ID not_a = m.neg(a);
    ClassProject::BDD_ID a_and_b = m.and2(a, b);
    ClassProject::BDD_ID a_or_b = m.or2(a, b);
    ClassProject::BDD_ID a_xor_b = m.xor2(a, b);
    
    std::cout << "NOT A = " << not_a << "\n";
    std::cout << "A AND B = " << a_and_b << "\n";
    std::cout << "A OR B = " << a_or_b << "\n";
    std::cout << "A XOR B = " << a_xor_b << "\n\n";
    
    // Test 4: Complex expression
    std::cout << "TEST 4: Complex Expression\n";
    std::cout << "--------------------------\n";
    ClassProject::BDD_ID expr1 = m.and2(a_and_b, c);  // (A AND B) AND C
    ClassProject::BDD_ID expr2 = m.or2(a_or_b, c);    // (A OR B) OR C
    ClassProject::BDD_ID expr3 = m.xor2(a_xor_b, c);  // (A XOR B) XOR C
    
    std::cout << "(A AND B) AND C = " << expr1 << "\n";
    std::cout << "(A OR B) OR C = " << expr2 << "\n";
    std::cout << "(A XOR B) XOR C = " << expr3 << "\n\n";
    
    // Test 5: Visualization
    std::cout << "TEST 5: Visualization\n";
    std::cout << "---------------------\n";
    
    // Create non-const copies for constants
    ClassProject::BDD_ID true_id = m.True();
    ClassProject::BDD_ID false_id = m.False();
    
    // Generate all visualizations
    m.visualizeBDD("final_true.dot", true_id);
    m.visualizeBDD("final_false.dot", false_id);
    m.visualizeBDD("final_var_A.dot", a);
    m.visualizeBDD("final_var_B.dot", b);
    m.visualizeBDD("final_and_AB.dot", a_and_b);
    m.visualizeBDD("final_or_AB.dot", a_or_b);
    m.visualizeBDD("final_xor_AB.dot", a_xor_b);
    m.visualizeBDD("final_complex1.dot", expr1);
    m.visualizeBDD("final_complex2.dot", expr2);
    m.visualizeBDD("final_complex3.dot", expr3);
    
    std::cout << "Generated 10 DOT files:\n";
    std::cout << "1. final_true.dot - True constant\n";
    std::cout << "2. final_false.dot - False constant\n";
    std::cout << "3. final_var_A.dot - Variable A\n";
    std::cout << "4. final_var_B.dot - Variable B\n";
    std::cout << "5. final_and_AB.dot - A AND B\n";
    std::cout << "6. final_or_AB.dot - A OR B\n";
    std::cout << "7. final_xor_AB.dot - A XOR B\n";
    std::cout << "8. final_complex1.dot - (A AND B) AND C\n";
    std::cout << "9. final_complex2.dot - (A OR B) OR C\n";
    std::cout << "10. final_complex3.dot - (A XOR B) XOR C\n\n";
    
    std::cout << "===========================================\n";
    std::cout << "           TEST COMPLETE!                 \n";
    std::cout << "===========================================\n";
    std::cout << "To convert to PNG: dot -Tpng file.dot -o file.png\n";
    std::cout << "Total unique table entries: " << m.uniqueTableSize() << "\n";
    std::cout << "===========================================\n";
    
    return 0;
}
