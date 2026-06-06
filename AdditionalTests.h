//
// Created by tobias on 21.11.16.
//

#ifndef VDSPROJECT_TESTS_H
#define VDSPROJECT_TESTS_H

#include <gtest/gtest.h>
#include "../Manager.h"

struct ManagerTest : testing::Test {
    std::unique_ptr<ClassProject::Manager> manager = std::make_unique<ClassProject::Manager>();

    ClassProject::BDD_ID false_id = manager->False();
    ClassProject::BDD_ID true_id = manager->True();

    ClassProject::BDD_ID a_id = manager->createVar("a");
    ClassProject::BDD_ID b_id = manager->createVar("b");
    ClassProject::BDD_ID c_id = manager->createVar("c");
    ClassProject::BDD_ID d_id = manager->createVar("d");

    ClassProject::BDD_ID a_and_b_id = manager->and2(a_id, b_id);

    ClassProject::BDD_ID c_or_d_id = manager->or2(c_id, d_id);
};



TEST_F(ManagerTest, IsVariableTest) /* NOLINT */
{
    EXPECT_TRUE(manager->isVariable(b_id));
    EXPECT_FALSE(manager->isVariable(a_and_b_id));
}



TEST_F(ManagerTest, CoFactorTrueTest) /* NOLINT */
{

    EXPECT_EQ(manager->coFactorTrue(c_or_d_id, d_id), c_id);

}

TEST_F(ManagerTest, CoFactorFalseTest) /* NOLINT */
{

    EXPECT_EQ(manager->coFactorFalse(a_and_b_id, b_id), false_id);



}


#endif
