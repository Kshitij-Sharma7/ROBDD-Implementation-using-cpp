#ifndef VDSPROJECT_TESTS_H
#define VDSPROJECT_TESTS_H

#include <gtest/gtest.h>
#include "Reachability.h"

using namespace ClassProject;

struct ReachabilityTest : testing::Test {
    std::unique_ptr<ClassProject::ReachabilityInterface> fsm2;
    std::unique_ptr<ClassProject::ReachabilityInterface> fsm3;
    std::vector<BDD_ID> stateVars2;
    std::vector<BDD_ID> stateVars3;
    std::vector<BDD_ID> transitionFunctions;
    
    void SetUp() override {
        fsm2 = std::make_unique<ClassProject::Reachability>(2, 0);
        fsm3 = std::make_unique<ClassProject::Reachability>(3, 0);
        stateVars2 = fsm2->getStates();
        stateVars3 = fsm3->getStates();
        transitionFunctions.clear();
    }
};

#endif