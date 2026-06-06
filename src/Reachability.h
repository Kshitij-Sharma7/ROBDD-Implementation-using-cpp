#ifndef VDSPROJECT_REACHABILITY_H
#define VDSPROJECT_REACHABILITY_H

#include "Manager.h"
#include "ReachabilityInterface.h"
#include <vector>
#include <memory>

namespace ClassProject {

    class Reachability : public ReachabilityInterface {
    private:
        std::vector<BDD_ID> stateVars;
        std::vector<BDD_ID> nextStateVars;
        std::vector<BDD_ID> inputVars;
        std::vector<BDD_ID> transitionFunctions;
        BDD_ID initialStateBDD;
        BDD_ID reachableStatesBDD;
        bool reachableComputed;
        
        // Helper methods
        BDD_ID buildTransitionRelation();
        BDD_ID buildTransitionRelationWithInputs();  // ADD THIS
        BDD_ID computeImage(BDD_ID currentStates);
        BDD_ID renameToNextState(BDD_ID f);
        BDD_ID renameToCurrentState(BDD_ID f);
        BDD_ID existentialQuantify(BDD_ID f, const std::vector<BDD_ID>& vars);  // ADD THIS
        
    public:
        // Constructor matching the interface
        explicit Reachability(unsigned int stateSize, unsigned int inputSize = 0);
        
        // Implement all pure virtual methods from ReachabilityInterface
        const std::vector<BDD_ID> &getStates() const override;
        const std::vector<BDD_ID> &getInputs() const override;
        bool isReachable(const std::vector<bool> &stateVector) override;
        int stateDistance(const std::vector<bool> &stateVector) override;
        void setTransitionFunctions(const std::vector<BDD_ID> &transitionFunctions) override;
        void setInitState(const std::vector<bool> &stateVector) override;
        
        // Helper for testing (optional)
        void computeReachableStates();
    };

}
#endif