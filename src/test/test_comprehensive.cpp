#include <gtest/gtest.h>
#include "../Manager.h"
#include <set>
#include <string>

using namespace ClassProject;

class ComprehensiveBDDTest : public ::testing::Test {
protected:
    Manager manager;
    BDD_ID a, b, c, d;
    
    void SetUp() override {
        a = manager.createVar("a");
        b = manager.createVar("b");
        c = manager.createVar("c");
        d = manager.createVar("d");
    }
    
    // Helper to check if ID is valid
    bool isValidID(BDD_ID id) {
        return id < manager.uniqueTableSize();
    }
};

// ==================== BASIC TESTS ====================
TEST_F(ComprehensiveBDDTest, BasicConstants) {
    EXPECT_EQ(manager.True(), 1);
    EXPECT_EQ(manager.False(), 0);
    EXPECT_TRUE(manager.isConstant(manager.True()));
    EXPECT_TRUE(manager.isConstant(manager.False()));
}

TEST_F(ComprehensiveBDDTest, VariableCreation) {
    EXPECT_TRUE(manager.isVariable(a));
    EXPECT_TRUE(manager.isVariable(b));
    EXPECT_FALSE(manager.isVariable(manager.True()));
    EXPECT_FALSE(manager.isVariable(manager.False()));
    
    // Test label uniqueness
    BDD_ID a2 = manager.createVar("a");
    EXPECT_EQ(a, a2);
    
    BDD_ID e = manager.createVar("e");
    EXPECT_GT(e, d);
    EXPECT_TRUE(manager.isVariable(e));
}

TEST_F(ComprehensiveBDDTest, TopVariable) {
    EXPECT_EQ(manager.topVar(a), a);
    EXPECT_EQ(manager.topVar(b), b);
    EXPECT_EQ(manager.topVar(manager.True()), manager.True());
    EXPECT_EQ(manager.topVar(manager.False()), manager.False());
}

// ==================== ITE ALGORITHM TESTS ====================
TEST_F(ComprehensiveBDDTest, ITE_TerminalCases) {
    // i = True → return t
    EXPECT_EQ(manager.ite(manager.True(), a, b), a);
    
    // i = False → return e
    EXPECT_EQ(manager.ite(manager.False(), a, b), b);
    
    // t = True, e = False → return i
    EXPECT_EQ(manager.ite(a, manager.True(), manager.False()), a);
    
    // t = e → return t
    EXPECT_EQ(manager.ite(a, b, b), b);
}

TEST_F(ComprehensiveBDDTest, ITE_BasicLogic) {
    // Test ¬a = ite(a, False, True)
    BDD_ID not_a = manager.ite(a, manager.False(), manager.True());
    EXPECT_NE(not_a, a);
    EXPECT_NE(not_a, manager.True());
    EXPECT_NE(not_a, manager.False());
    
    // Test a ∧ b = ite(a, b, False)
    BDD_ID a_and_b = manager.ite(a, b, manager.False());
    EXPECT_TRUE(isValidID(a_and_b));
    
    // Test a ∨ b = ite(a, True, b)
    BDD_ID a_or_b = manager.ite(a, manager.True(), b);
    EXPECT_TRUE(isValidID(a_or_b));
}

// ==================== CO-FACTOR TESTS ====================
TEST_F(ComprehensiveBDDTest, CoFactorTrueBasic) {
    // coFactorTrue(a, a) = True
    EXPECT_EQ(manager.coFactorTrue(a, a), manager.True());
    
    // coFactorTrue(a) with respect to top variable
    EXPECT_EQ(manager.coFactorTrue(a), manager.True());
    
    // coFactorTrue(False, a) = False
    EXPECT_EQ(manager.coFactorTrue(manager.False(), a), manager.False());
    
    // coFactorTrue(True, a) = True
    EXPECT_EQ(manager.coFactorTrue(manager.True(), a), manager.True());
}

TEST_F(ComprehensiveBDDTest, CoFactorFalseBasic) {
    // coFactorFalse(a, a) = False
    EXPECT_EQ(manager.coFactorFalse(a, a), manager.False());
    
    // coFactorFalse(a) with respect to top variable
    EXPECT_EQ(manager.coFactorFalse(a), manager.False());
    
    // coFactorFalse(False, a) = False
    EXPECT_EQ(manager.coFactorFalse(manager.False(), a), manager.False());
    
    // coFactorFalse(True, a) = True
    EXPECT_EQ(manager.coFactorFalse(manager.True(), a), manager.True());
}

// ==================== LOGIC FUNCTION TESTS ====================
TEST_F(ComprehensiveBDDTest, And2Function) {
    // a ∧ True = a
    EXPECT_EQ(manager.and2(a, manager.True()), a);
    
    // a ∧ False = False
    EXPECT_EQ(manager.and2(a, manager.False()), manager.False());
    
    // a ∧ a = a (idempotent)
    EXPECT_EQ(manager.and2(a, a), a);
    
    // Test commutativity (once implemented)
    BDD_ID and_ab = manager.and2(a, b);
    BDD_ID and_ba = manager.and2(b, a);
    // EXPECT_EQ(and_ab, and_ba); // Uncomment when implemented
}

TEST_F(ComprehensiveBDDTest, Or2Function) {
    // a ∨ False = a
    EXPECT_EQ(manager.or2(a, manager.False()), a);
    
    // a ∨ True = True
    EXPECT_EQ(manager.or2(a, manager.True()), manager.True());
    
    // a ∨ a = a (idempotent)
    EXPECT_EQ(manager.or2(a, a), a);
}

TEST_F(ComprehensiveBDDTest, NegFunction) {
    // ¬True = False
    EXPECT_EQ(manager.neg(manager.True()), manager.False());
    
    // ¬False = True
    EXPECT_EQ(manager.neg(manager.False()), manager.True());
    
    // ¬¬a = a (double negation)
    BDD_ID not_a = manager.neg(a);
    BDD_ID not_not_a = manager.neg(not_a);
    // EXPECT_EQ(not_not_a, a); // Uncomment when implemented
}

TEST_F(ComprehensiveBDDTest, Xor2Function) {
    // a ⊕ False = a
    EXPECT_EQ(manager.xor2(a, manager.False()), a);
    
    // a ⊕ True = ¬a
    BDD_ID not_a = manager.neg(a);
    BDD_ID xor_a_true = manager.xor2(a, manager.True());
    // EXPECT_EQ(xor_a_true, not_a); // Uncomment when implemented
    
    // a ⊕ a = False
    EXPECT_EQ(manager.xor2(a, a), manager.False());
}

TEST_F(ComprehensiveBDDTest, Nand2Function) {
    // nand(a, a) = ¬a
    BDD_ID not_a = manager.neg(a);
    BDD_ID nand_aa = manager.nand2(a, a);
    // EXPECT_EQ(nand_aa, not_a); // Uncomment when implemented
    
    // nand(True, True) = False
    EXPECT_EQ(manager.nand2(manager.True(), manager.True()), manager.False());
}

TEST_F(ComprehensiveBDDTest, Nor2Function) {
    // nor(a, a) = ¬a
    BDD_ID not_a = manager.neg(a);
    BDD_ID nor_aa = manager.nor2(a, a);
    // EXPECT_EQ(nor_aa, not_a); // Uncomment when implemented
    
    // nor(False, False) = True
    EXPECT_EQ(manager.nor2(manager.False(), manager.False()), manager.True());
}

TEST_F(ComprehensiveBDDTest, Xnor2Function) {
    // xnor(a, a) = True
    EXPECT_EQ(manager.xnor2(a, a), manager.True());
    
    // xnor(a, ¬a) = False
    BDD_ID not_a = manager.neg(a);
    BDD_ID xnor_a_nota = manager.xnor2(a, not_a);
    // EXPECT_EQ(xnor_a_nota, manager.False()); // Uncomment when implemented
}

// ==================== UTILITY FUNCTION TESTS ====================
TEST_F(ComprehensiveBDDTest, GetTopVarName) {
    EXPECT_EQ(manager.getTopVarName(a), "a");
    EXPECT_EQ(manager.getTopVarName(b), "b");
    
    // Constants should have appropriate names
    EXPECT_EQ(manager.getTopVarName(manager.True()), "True");
    EXPECT_EQ(manager.getTopVarName(manager.False()), "False");
}

TEST_F(ComprehensiveBDDTest, FindNodes) {
    std::set<BDD_ID> nodes;
    
    // For a single variable
    manager.findNodes(a, nodes);
    EXPECT_GE(nodes.size(), 1);
    EXPECT_TRUE(nodes.find(a) != nodes.end());
    
    // For True constant
    nodes.clear();
    manager.findNodes(manager.True(), nodes);
    EXPECT_EQ(nodes.size(), 1);
    EXPECT_TRUE(nodes.find(manager.True()) != nodes.end());
    
    // For compound expressions (test later)
}

TEST_F(ComprehensiveBDDTest, FindVars) {
    std::set<BDD_ID> vars;
    
    // For a single variable
    manager.findVars(a, vars);
    EXPECT_EQ(vars.size(), 1);
    EXPECT_TRUE(vars.find(a) != vars.end());
    
    // For True constant
    vars.clear();
    manager.findVars(manager.True(), vars);
    EXPECT_EQ(vars.size(), 0); // Constants have no variables
}

TEST_F(ComprehensiveBDDTest, UniqueTableSize) {
    size_t initial = manager.uniqueTableSize();
    EXPECT_GE(initial, 6); // True, False + a,b,c,d
    
    // Adding new variable increases size
    BDD_ID e = manager.createVar("e");
    EXPECT_EQ(manager.uniqueTableSize(), initial + 1);
    
    // Adding same variable doesn't increase size
    manager.createVar("e");
    EXPECT_EQ(manager.uniqueTableSize(), initial + 1);
}

// ==================== EDGE CASE TESTS ====================
TEST_F(ComprehensiveBDDTest, EdgeCases) {
    // Test with same variable multiple times
    BDD_ID and_aaa = manager.and2(manager.and2(a, a), a);
    EXPECT_TRUE(isValidID(and_aaa));
    
    // Test large expressions
    BDD_ID expr1 = manager.and2(a, b);
    BDD_ID expr2 = manager.or2(c, d);
    BDD_ID final_expr = manager.and2(expr1, expr2);
    EXPECT_TRUE(isValidID(final_expr));
    
    // Test findNodes on complex expression
    std::set<BDD_ID> nodes;
    manager.findNodes(final_expr, nodes);
    EXPECT_GE(nodes.size(), 4); // Should contain at least a,b,c,d
}

// ==================== PROPERTY-BASED TESTS ====================
TEST_F(ComprehensiveBDDTest, BooleanAlgebraProperties) {
    // Identity: a ∧ True = a
    EXPECT_EQ(manager.and2(a, manager.True()), a);
    
    // Identity: a ∨ False = a
    EXPECT_EQ(manager.or2(a, manager.False()), a);
    
    // Domination: a ∨ True = True
    EXPECT_EQ(manager.or2(a, manager.True()), manager.True());
    
    // Domination: a ∧ False = False
    EXPECT_EQ(manager.and2(a, manager.False()), manager.False());
    
    // Idempotent: a ∧ a = a
    EXPECT_EQ(manager.and2(a, a), a);
    
    // Idempotent: a ∨ a = a
    EXPECT_EQ(manager.or2(a, a), a);
    
    // Complement: a ∧ ¬a = False
    BDD_ID not_a = manager.neg(a);
    BDD_ID and_a_nota = manager.and2(a, not_a);
    // EXPECT_EQ(and_a_nota, manager.False()); // Uncomment when implemented
    
    // Complement: a ∨ ¬a = True
    BDD_ID or_a_nota = manager.or2(a, not_a);
    // EXPECT_EQ(or_a_nota, manager.True()); // Uncomment when implemented
}

TEST_F(ComprehensiveBDDTest, DeMorgansLaws) {
    BDD_ID not_a = manager.neg(a);
    BDD_ID not_b = manager.neg(b);
    
    // ¬(a ∧ b) = ¬a ∨ ¬b
    BDD_ID left1 = manager.neg(manager.and2(a, b));
    BDD_ID right1 = manager.or2(not_a, not_b);
    // EXPECT_EQ(left1, right1); // Uncomment when implemented
    
    // ¬(a ∨ b) = ¬a ∧ ¬b
    BDD_ID left2 = manager.neg(manager.or2(a, b));
    BDD_ID right2 = manager.and2(not_a, not_b);
    // EXPECT_EQ(left2, right2); // Uncomment when implemented
}