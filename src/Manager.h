#ifndef VDSPROJECT_MANAGER_H
#define VDSPROJECT_MANAGER_H

#include "ManagerInterface.h"
#include <vector>
#include <string>
#include <unordered_map>
#include <functional>

namespace ClassProject {

    struct BDDNode {
        BDD_ID high;
        BDD_ID low;
        BDD_ID topVar;
        std::string label;
    };

    // Small triple key used for hashed maps (computed table and unique table)
    struct TripleKey {
        BDD_ID a;
        BDD_ID b;
        BDD_ID c;
        bool operator==(const TripleKey &o) const noexcept {
            return a == o.a && b == o.b && c == o.c;
        }
    };

    // Pair key for cofactor caches: (node, var)
    struct PairKey {
        BDD_ID f;
        BDD_ID x;
        bool operator==(const PairKey &o) const noexcept {
            return f == o.f && x == o.x;
        }
    };

} // namespace ClassProject

namespace std {
    template<>
    struct hash<ClassProject::TripleKey> {
        size_t operator()(const ClassProject::TripleKey &k) const noexcept {
            size_t h = std::hash<ClassProject::BDD_ID>()(k.a);
            h ^= std::hash<ClassProject::BDD_ID>()(k.b) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
            h ^= std::hash<ClassProject::BDD_ID>()(k.c) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
            return h;
        }
    };
    template<>
    struct hash<ClassProject::PairKey> {
        size_t operator()(const ClassProject::PairKey &k) const noexcept {
            size_t h = std::hash<ClassProject::BDD_ID>()(k.f);
            h ^= std::hash<ClassProject::BDD_ID>()(k.x) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
            return h;
        }
    };
}

namespace ClassProject {

    class Manager : public ManagerInterface {
    private:
        std::vector<BDDNode> uniqueTable;
        BDD_ID trueID;
        BDD_ID falseID;

        // Hash maps to speed up node lookup and ITE computed table
        std::unordered_map<TripleKey, BDD_ID> uniqueMap;
        std::unordered_map<TripleKey, BDD_ID> computedTable;
        // Cofactor caches
        std::unordered_map<PairKey, BDD_ID> cofactorTrueCache;
        std::unordered_map<PairKey, BDD_ID> cofactorFalseCache;
        // Negation cache (approx complement-edge optimization)
        std::unordered_map<BDD_ID, BDD_ID> negCache;
        
    public:
        Manager();
        
        // Interface implementation
        BDD_ID createVar(const std::string &label) override;
        const BDD_ID &True() override;
        const BDD_ID &False() override;
        bool isConstant(BDD_ID f) override;
        bool isVariable(BDD_ID x) override;
        BDD_ID topVar(BDD_ID f) override;
        BDD_ID ite(BDD_ID i, BDD_ID t, BDD_ID e) override;
        BDD_ID coFactorTrue(BDD_ID f, BDD_ID x) override;
        BDD_ID coFactorFalse(BDD_ID f, BDD_ID x) override;
        BDD_ID coFactorTrue(BDD_ID f) override;
        BDD_ID coFactorFalse(BDD_ID f) override;
        BDD_ID and2(BDD_ID a, BDD_ID b) override;
        BDD_ID or2(BDD_ID a, BDD_ID b) override;
        BDD_ID xor2(BDD_ID a, BDD_ID b) override;
        BDD_ID neg(BDD_ID a) override;
        BDD_ID nand2(BDD_ID a, BDD_ID b) override;
        BDD_ID nor2(BDD_ID a, BDD_ID b) override;
        BDD_ID xnor2(BDD_ID a, BDD_ID b) override;
        std::string getTopVarName(const BDD_ID &root) override;
        void findNodes(const BDD_ID &root, std::set<BDD_ID> &nodes_of_root) override;
        void findVars(const BDD_ID &root, std::set<BDD_ID> &vars_of_root) override;
        size_t uniqueTableSize() override;
        void visualizeBDD(std::string filepath, BDD_ID &root) override;
        void garbageCollect(const std::vector<BDD_ID> &roots) override;
    };

}

#endif