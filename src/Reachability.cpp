#include "Reachability.h"
#include <stdexcept>
#include <iostream>
#include <unordered_set>

namespace ClassProject {

Reachability::Reachability(unsigned int stateSize, unsigned int inputSize) 
    : ReachabilityInterface(stateSize, inputSize)
    , initialStateBDD(0)
    , reachableStatesBDD(0)
    , reachableComputed(false) {
    
    if (stateSize == 0) {
        throw std::runtime_error("stateSize must be greater than 0");
    }
    
    // Create state variables
    for (unsigned int i = 0; i < stateSize; i++) {
        std::string label = "s" + std::to_string(i);
        stateVars.push_back(createVar(label));
    }
    
    // Create next-state variables (s0', s1', etc.)
    for (unsigned int i = 0; i < stateSize; i++) {
        std::string label = "s" + std::to_string(i) + "'";
        nextStateVars.push_back(createVar(label));
    }
    
    // Create input variables
    for (unsigned int i = 0; i < inputSize; i++) {
        std::string label = "i" + std::to_string(i);
        inputVars.push_back(createVar(label));
    }
    
    // Default: identity transition functions (s0' = s0, s1' = s1, etc.)
    transitionFunctions = stateVars;
    
    // Default initial state: all bits false
    initialStateBDD = True();
    for (auto var : stateVars) {
        initialStateBDD = and2(initialStateBDD, neg(var));
    }
    
    reachableStatesBDD = initialStateBDD;
    reachableComputed = true;
}

const std::vector<BDD_ID> &Reachability::getStates() const {
    return stateVars;
}

const std::vector<BDD_ID> &Reachability::getInputs() const {
    return inputVars;
}

bool Reachability::isReachable(const std::vector<bool> &stateVector) {
    if (stateVector.size() != stateVars.size()) {
        throw std::runtime_error("State vector size must match number of state bits");
    }
    
    if (!reachableComputed) {
        computeReachableStates();
    }
    
    // Build query state BDD
    BDD_ID queryState = True();
    for (size_t i = 0; i < stateVector.size(); i++) {
        if (stateVector[i]) {
            queryState = and2(queryState, stateVars[i]);
        } else {
            queryState = and2(queryState, neg(stateVars[i]));
        }
    }
    
    // Check if queryState ∧ reachableStatesBDD is not False
    BDD_ID intersection = and2(queryState, reachableStatesBDD);
    return intersection != False();
}

int Reachability::stateDistance(const std::vector<bool> &stateVector) {
    
    if (stateVector.size() != stateVars.size()) {
        throw std::runtime_error("State vector size must match number of state bits");
    }
    
    if (!isReachable(stateVector)) {
        return -1;
    }
    
    // Build query state BDD
    BDD_ID queryState = True();
    for (size_t i = 0; i < stateVector.size(); i++) {
        if (stateVector[i]) {
            queryState = and2(queryState, stateVars[i]);
        } else {
            queryState = and2(queryState, neg(stateVars[i]));
        }
    }
    
    if (queryState == initialStateBDD) {
        return 0;
    }
    
    // Simple BFS-like distance computation
    BDD_ID current = initialStateBDD;
    int distance = 0;
    const int MAX_DISTANCE = 100;  // Safety limit
    
    while (distance < MAX_DISTANCE) {
        // Compute image of current state set
        BDD_ID image = computeImage(current);
        
        // Check if query state is in the image
        BDD_ID intersection = and2(image, queryState);
        if (intersection != False()) {
            return distance + 1;
        }
        
        // Move to next frontier: union of current and image
        BDD_ID next = or2(current, image);
        
        // If we haven't found new states, break
        if (next == current) {
            break;
        }
        
        current = next;
        distance++;
    }
    
    // If we get here, query state should not be reachable
    // But isReachable() said it is, so return a default value
    return distance + 1;
}

void Reachability::setTransitionFunctions(const std::vector<BDD_ID> &functions) {
    if (functions.size() != stateVars.size()) {
        throw std::runtime_error("Number of transition functions must match number of state bits");
    }
    
    // TODO: Could add validation that functions only use stateVars, nextStateVars, and inputVars
    
    transitionFunctions = functions;
    reachableComputed = false;
}

void Reachability::setInitState(const std::vector<bool> &stateVector) {
    if (stateVector.size() != stateVars.size()) {
        throw std::runtime_error("Initial state size must match number of state bits");
    }
    
    // Build BDD for initial state
    initialStateBDD = True();
    for (size_t i = 0; i < stateVector.size(); i++) {
        if (stateVector[i]) {
            initialStateBDD = and2(initialStateBDD, stateVars[i]);
        } else {
            initialStateBDD = and2(initialStateBDD, neg(stateVars[i]));
        }
    }
    
    reachableStatesBDD = initialStateBDD;
    reachableComputed = false;
}

// Helper: existential quantification
BDD_ID Reachability::existentialQuantify(BDD_ID f, const std::vector<BDD_ID>& vars) {
    BDD_ID result = f;
    for (auto var : vars) {
        BDD_ID coTrue = coFactorTrue(result, var);
        BDD_ID coFalse = coFactorFalse(result, var);
        result = or2(coTrue, coFalse);
    }
    return result;
}

// Build transition relation without inputs (for backward compatibility)
BDD_ID Reachability::buildTransitionRelation() {
    BDD_ID tau = True();
    for (size_t i = 0; i < stateVars.size(); i++) {
        // Create equivalence: s_i' ↔ transitionFunctions[i]
        BDD_ID equiv = xnor2(nextStateVars[i], transitionFunctions[i]);
        tau = and2(tau, equiv);
    }
    return tau;
}

// Build transition relation WITH inputs
BDD_ID Reachability::buildTransitionRelationWithInputs() {
    BDD_ID tau = True();
    for (size_t i = 0; i < stateVars.size(); i++) {
        // Create equivalence: s_i' ↔ transitionFunctions[i]
        // transitionFunctions[i] can depend on stateVars AND inputVars
        BDD_ID equiv = xnor2(nextStateVars[i], transitionFunctions[i]);
        tau = and2(tau, equiv);
    }
    return tau;
}

void Reachability::computeReachableStates() {
    BDD_ID R = initialStateBDD;
    BDD_ID R_new;
    int iteration = 0;
    
    do {
        iteration++;
        
        // Compute image of current reachable states
        BDD_ID img = computeImage(R);
        
        R_new = or2(R, img);
        
        // Check for fixed point
        if (R_new == R) {
            break;
        }
        
        R = R_new;
        
        // Safety: prevent infinite loop
        if (iteration > 100) {
            break;
        }
        
    } while (true);
    
    reachableStatesBDD = R;
    reachableComputed = true;
}

BDD_ID Reachability::computeImage(BDD_ID currentStates) {
    // Special case handling
    if (currentStates == False()) {
        return False();
    }
    
    // Build transition relation
    BDD_ID tau = buildTransitionRelationWithInputs();
    
    // currentStates ∧ τ
    BDD_ID temp1 = and2(currentStates, tau);
    
    // Existentially quantify current state variables AND input variables
    // First create a list of all vars to quantify
    std::vector<BDD_ID> varsToQuantify = stateVars;
    varsToQuantify.insert(varsToQuantify.end(), inputVars.begin(), inputVars.end());
    
    // Existentially quantify state and input variables
    // This gives us a BDD over next-state variables only
    BDD_ID imageNext = existentialQuantify(temp1, varsToQuantify);
    
    // Rename next-state vars to current-state vars
    // We do this by adding equalities and quantifying out next-state vars
    BDD_ID imageCurrent = imageNext;
    for (size_t i = 0; i < stateVars.size(); i++) {
        // Add equality: s_i == s_i'
        BDD_ID eq = xnor2(stateVars[i], nextStateVars[i]);
        imageCurrent = and2(imageCurrent, eq);
        
        // Quantify out s_i'
        BDD_ID coTrue = coFactorTrue(imageCurrent, nextStateVars[i]);
        BDD_ID coFalse = coFactorFalse(imageCurrent, nextStateVars[i]);
        imageCurrent = or2(coTrue, coFalse);
    }

    return imageCurrent;
}

// Helper method implementations (keep these for backward compatibility)
BDD_ID Reachability::renameToNextState(BDD_ID f) {
    return f;
}

BDD_ID Reachability::renameToCurrentState(BDD_ID f) {
    return f;
}

} // namespace ClassProject