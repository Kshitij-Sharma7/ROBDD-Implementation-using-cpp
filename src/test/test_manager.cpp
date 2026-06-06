/**
 * @file test_manager.cpp
 * @brief GoogleTest unit tests for the ClassProject::Manager implementation.
 *
 * These tests verify the minimal ROBDD manager behaviour required by
 * the course exercises: canonical constant ids and simple variable
 * creation semantics.
 */

#include <gtest/gtest.h>
#include "../Manager.h"  // This is correct for src/test/

using namespace ClassProject;

/**
 * @brief Verify that False and True have canonical ids (0 and 1).
 */
TEST(ManagerSuite, TrueFalseIds) {
    Manager mgr;
    EXPECT_EQ(mgr.False(), 0u);
    EXPECT_EQ(mgr.True(),  1u);
}

/**
 * @brief Check that creating variables assigns increasing ids starting at 2.
 *
 * The test expects the first created variable to receive id 2 and the
 * next to receive 3 (given that 0 and 1 are reserved for False/True).
 */
TEST(ManagerSuite, CreateVarReturnsUniqueIDs) {
    Manager mgr;
    BDD_ID a = mgr.createVar("a");
    BDD_ID b = mgr.createVar("b");
    EXPECT_EQ(a, 2u);   // first var -> ID 2
    EXPECT_EQ(b, 3u);   // second var -> ID 3
    EXPECT_NE(a, b);
}

/**
 * @brief Validate isConstant behavior for canonical constants and variables.
 */
TEST(ManagerSuite, IsConstantWorks) {
    Manager mgr;
    EXPECT_TRUE(mgr.isConstant(mgr.False()));
    EXPECT_TRUE(mgr.isConstant(mgr.True()));
    EXPECT_FALSE(mgr.isConstant(mgr.createVar("x")));
}

/**
 * @brief Validate isVariable for created variables and constants.
 */
TEST(ManagerSuite, IsVariableWorks) {
    Manager mgr;
    BDD_ID x = mgr.createVar("x");
    EXPECT_TRUE(mgr.isVariable(x));
    EXPECT_FALSE(mgr.isVariable(mgr.True()));
    EXPECT_FALSE(mgr.isVariable(mgr.False()));
}

TEST(ManagerSuite, IsVariableOnlyForCreatedVars) {
    Manager mgr;
    BDD_ID x = mgr.createVar("x");
    EXPECT_TRUE(mgr.isVariable(x));
    // A large arbitrary id that was not created should be false if isVariable checks bounds:
    EXPECT_FALSE(mgr.isVariable(9999));
}

TEST(ManagerSuite, UniqueTableInitialContainsConstants) {
    Manager mgr;
    // Expect unique table size to be at least 2 (False and True)
    EXPECT_GE(mgr.uniqueTableSize(), 2u);
    EXPECT_EQ(mgr.False(), 0u);
    EXPECT_EQ(mgr.True(), 1u);
}

TEST(ManagerSuite, CreateMultipleVarsIdsStartAtTwo) {
    Manager mgr;
    BDD_ID a = mgr.createVar("a");
    BDD_ID b = mgr.createVar("b");
    BDD_ID c = mgr.createVar("c");
    EXPECT_GE(a, 2u);
    EXPECT_EQ(b, a + 1);
    EXPECT_EQ(c, b + 1);
}

TEST(ManagerSuite, CreateVarIsIdempotentForSameLabel) {
    Manager mgr;
    BDD_ID a1 = mgr.createVar("a");
    BDD_ID a2 = mgr.createVar("a");
    EXPECT_EQ(a1, a2);
    // unique table size should not increase after creating same label
    EXPECT_EQ(mgr.uniqueTableSize(), static_cast<size_t>(a1 + 1)); // a1 index exists
}

TEST(ManagerSuite, UniqueTableSizeReflectsCreatedVars) {
    Manager mgr;
    size_t before = mgr.uniqueTableSize();
    mgr.createVar("x");
    EXPECT_EQ(mgr.uniqueTableSize(), before + 1);
    mgr.createVar("y");
    EXPECT_EQ(mgr.uniqueTableSize(), before + 2);
}

TEST(ManagerSuite, EmptyLabelAndDuplicate) {
    Manager mgr;
    BDD_ID e = mgr.createVar("");
    EXPECT_GE(e, 2u);
    BDD_ID e2 = mgr.createVar("");
    EXPECT_EQ(e, e2); // if deduplication exists
}

TEST(ManagerSuite, TopVarAndGetTopName) {
    Manager mgr;
    BDD_ID x = mgr.createVar("x");
    EXPECT_EQ(mgr.topVar(x), x); // variable node topVar should be its own ID or as per design
    EXPECT_EQ(mgr.getTopVarName(x), std::string("x"));
}

TEST(ManagerSuite, InvalidIdHandling) {
    Manager mgr;
    // behavior depends on design — expected either return False/throw/guard
    EXPECT_FALSE(mgr.isConstant(9999)); // if out-of-range considered non-constant
}