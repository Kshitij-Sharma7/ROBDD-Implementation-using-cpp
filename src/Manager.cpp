#include "Manager.h"
#include <algorithm>
#include <queue>
#include <fstream>

namespace ClassProject
{

    /**
     * @brief Construct a new Manager object and reserve the two constant nodes
     * (False and True) at indices 0 and 1 respectively.
     */
    Manager::Manager()
    {
        // ensure uniqueTable[0] = False, uniqueTable[1] = True
        BDDNode fnode;
        fnode.high = 0;
        fnode.low = 0;
        fnode.topVar = 0;
        fnode.label = "False";
        uniqueTable.push_back(fnode); // index 0 -> False
        falseID = 0;

        BDDNode tnode;
        tnode.high = 1;
        tnode.low = 1;
        tnode.topVar = 1;
        tnode.label = "True";
        uniqueTable.push_back(tnode); // index 1 -> True
        trueID = 1;
    }

    const BDD_ID &Manager::True()
    {
        return trueID;
    }

    const BDD_ID &Manager::False()
    {
        return falseID;
    }

    /**
     * @brief Create a new variable node with the given label.
     */
    BDD_ID Manager::createVar(const std::string &label)
    {
        for (BDD_ID id = 2; id < static_cast<BDD_ID>(uniqueTable.size()); ++id)
        {
            if (uniqueTable[id].label == label)
                return id;
        }

        BDD_ID newId = static_cast<BDD_ID>(uniqueTable.size());
        BDDNode var_node;
        var_node.high = True();
        var_node.low = False();
        var_node.topVar = newId;
        var_node.label = label;

        uniqueTable.push_back(var_node);

        TripleKey k{var_node.topVar, var_node.high, var_node.low};
        uniqueMap.emplace(k, newId);

        return newId;
    }

    bool Manager::isConstant(BDD_ID f)
    {
        return f == falseID || f == trueID;
    }

    bool Manager::isVariable(BDD_ID x)
    {
        if (x < 2 || x >= static_cast<BDD_ID>(uniqueTable.size()))
        {
            return false;
        }
        const BDDNode &node = uniqueTable[x];
        return (node.high == True() && node.low == False() && node.topVar == x);
    }

    BDD_ID Manager::topVar(BDD_ID f)
    {
        if (f < static_cast<BDD_ID>(uniqueTable.size()))
        {
            return uniqueTable[f].topVar;
        }
        return falseID;
    }

    /**
     * @brief If-Then-Else (ITE) core BDD operation.
     */
    BDD_ID Manager::ite(BDD_ID i, BDD_ID t, BDD_ID e)
    {
        // Base-case and reduction rules
        if (i == True())
            return t;
        if (i == False())
            return e;
        if (t == e)
            return t;
        if (t == True() && e == False())
            return i;

        // Check computed table (memoization)
        TripleKey compKey{i, t, e};
        auto cit = computedTable.find(compKey);
        if (cit != computedTable.end())
            return cit->second;

        // Helper to safely query topVar
        auto topVarOf = [&](BDD_ID f) -> BDD_ID {
            if (f < static_cast<BDD_ID>(uniqueTable.size())) 
                return uniqueTable[f].topVar;
            return falseID;
        };

        // Determine top variable among i, t, e (choose smallest variable id >= 2)
        const BDD_ID INF = static_cast<BDD_ID>(-1);
        BDD_ID vi = topVarOf(i);
        BDD_ID vt = topVarOf(t);
        BDD_ID ve = topVarOf(e);
        BDD_ID top = INF;

        if (vi >= 2 && vi < top) top = vi;
        if (vt >= 2 && vt < top) top = vt;
        if (ve >= 2 && ve < top) top = ve;

        // Fallback if no variable found
        if (top == INF)
        {
            computedTable.emplace(compKey, t);
            return t;
        }

        // Shannon expansion on 'top' using memoized cofactor functions
        BDD_ID iT = coFactorTrue(i, top);
        BDD_ID tT = coFactorTrue(t, top);
        BDD_ID eT = coFactorTrue(e, top);
        BDD_ID thenBranch = ite(iT, tT, eT);

        BDD_ID iF = coFactorFalse(i, top);
        BDD_ID tF = coFactorFalse(t, top);
        BDD_ID eF = coFactorFalse(e, top);
        BDD_ID elseBranch = ite(iF, tF, eF);

        // Reduction rule
        if (thenBranch == elseBranch)
        {
            computedTable.emplace(compKey, thenBranch);
            return thenBranch;
        }

        // Unique Table Lookup
        TripleKey uniqKey{top, thenBranch, elseBranch};
        auto uit = uniqueMap.find(uniqKey);
        if (uit != uniqueMap.end())
        {
            computedTable.emplace(compKey, uit->second);
            return uit->second;
        }

        // Create new node
        BDDNode newNode;
        newNode.topVar = top;
        newNode.high = thenBranch;
        newNode.low = elseBranch;
        newNode.label = (top < static_cast<BDD_ID>(uniqueTable.size()) ? uniqueTable[top].label : std::string());

        uniqueTable.push_back(newNode);
        BDD_ID newId = static_cast<BDD_ID>(uniqueTable.size() - 1);

        uniqueMap.emplace(uniqKey, newId);
        computedTable.emplace(compKey, newId);

        return newId;
    }

    BDD_ID Manager::coFactorTrue(BDD_ID f, BDD_ID x)
    {
        if (isConstant(f) || uniqueTable[f].topVar > x)
        {
            return f;
        }

        PairKey pk{f, x};
        auto cit = cofactorTrueCache.find(pk);
        if (cit != cofactorTrueCache.end())
            return cit->second;

        if (uniqueTable[f].topVar == x)
        {
            BDD_ID result = uniqueTable[f].high;
            cofactorTrueCache.emplace(pk, result);
            return result;
        }

        BDD_ID high_cof = coFactorTrue(uniqueTable[f].high, x);
        BDD_ID low_cof = coFactorTrue(uniqueTable[f].low, x);

        if (high_cof == low_cof)
        {
            cofactorTrueCache.emplace(pk, high_cof);
            return high_cof;
        }

        BDD_ID current_top = uniqueTable[f].topVar;
        TripleKey ukey{current_top, high_cof, low_cof};
        auto uit = uniqueMap.find(ukey);
        if (uit != uniqueMap.end())
        {
            cofactorTrueCache.emplace(pk, uit->second);
            return uit->second;
        }

        BDDNode new_node;
        new_node.topVar = current_top;
        new_node.high = high_cof;
        new_node.low = low_cof;
        new_node.label = uniqueTable[current_top].label;

        uniqueTable.push_back(new_node);
        BDD_ID newId = static_cast<BDD_ID>(uniqueTable.size() - 1);

        uniqueMap.emplace(ukey, newId);
        cofactorTrueCache.emplace(pk, newId);
        return newId;
    }

    BDD_ID Manager::coFactorFalse(BDD_ID f, BDD_ID x)
    {
        if (isConstant(f) || uniqueTable[f].topVar > x)
        {
            return f;
        }

        PairKey pk{f, x};
        auto cit = cofactorFalseCache.find(pk);
        if (cit != cofactorFalseCache.end())
            return cit->second;

        if (uniqueTable[f].topVar == x)
        {
            BDD_ID result = uniqueTable[f].low;
            cofactorFalseCache.emplace(pk, result);
            return result;
        }

        BDD_ID high_cof = coFactorFalse(uniqueTable[f].high, x);
        BDD_ID low_cof = coFactorFalse(uniqueTable[f].low, x);

        if (high_cof == low_cof)
        {
            cofactorFalseCache.emplace(pk, high_cof);
            return high_cof;
        }

        BDD_ID current_top = uniqueTable[f].topVar;
        TripleKey ukey{current_top, high_cof, low_cof};
        auto uit = uniqueMap.find(ukey);
        if (uit != uniqueMap.end())
        {
            cofactorFalseCache.emplace(pk, uit->second);
            return uit->second;
        }

        BDDNode new_node;
        new_node.topVar = current_top;
        new_node.high = high_cof;
        new_node.low = low_cof;
        new_node.label = uniqueTable[current_top].label;

        uniqueTable.push_back(new_node);
        BDD_ID newId = static_cast<BDD_ID>(uniqueTable.size() - 1);

        uniqueMap.emplace(ukey, newId);
        cofactorFalseCache.emplace(pk, newId);
        return newId;
    }

    BDD_ID Manager::coFactorTrue(BDD_ID f)
    {
        return isConstant(f) ? f : uniqueTable[f].high;
    }

    BDD_ID Manager::coFactorFalse(BDD_ID f)
    {
        return isConstant(f) ? f : uniqueTable[f].low;
    }

    BDD_ID Manager::and2(BDD_ID a, BDD_ID b) { return ite(a, b, False()); }
    BDD_ID Manager::or2(BDD_ID a, BDD_ID b)  { return ite(a, True(), b); }
    BDD_ID Manager::xor2(BDD_ID a, BDD_ID b) { return ite(a, neg(b), b); }

    BDD_ID Manager::neg(BDD_ID a)
    {
        if (isConstant(a)) return (a == True()) ? False() : True();
        auto nit = negCache.find(a);
        if (nit != negCache.end()) return nit->second;

        BDD_ID result = ite(a, False(), True());
        negCache.emplace(a, result);
        return result;
    }

    BDD_ID Manager::nand2(BDD_ID a, BDD_ID b) { return neg(and2(a, b)); }
    BDD_ID Manager::nor2(BDD_ID a, BDD_ID b)  { return neg(or2(a, b)); }
    BDD_ID Manager::xnor2(BDD_ID a, BDD_ID b) { return neg(xor2(a, b)); }

    std::string Manager::getTopVarName(const BDD_ID &root)
    {
        return (root < uniqueTable.size()) ? uniqueTable[root].label : "";
    }

    void Manager::findNodes(const BDD_ID &root, std::set<BDD_ID> &nodes_of_root)
    {
        nodes_of_root.clear();
        if (root >= uniqueTable.size()) return;

        std::queue<BDD_ID> q;
        q.push(root);

        while (!q.empty())
        {
            BDD_ID cur = q.front();
            q.pop();

            if (!nodes_of_root.insert(cur).second) continue;

            if (!isConstant(cur))
            {
                q.push(uniqueTable[cur].high);
                q.push(uniqueTable[cur].low);
            }
        }
    }

    void Manager::findVars(const BDD_ID &root, std::set<BDD_ID> &vars_of_root)
    {
        vars_of_root.clear();
        std::set<BDD_ID> nodes;
        findNodes(root, nodes);
        for (BDD_ID id : nodes)
        {
            if (isVariable(uniqueTable[id].topVar))
                vars_of_root.insert(uniqueTable[id].topVar);
        }
    }

    size_t Manager::uniqueTableSize() { return uniqueTable.size(); }

    void Manager::visualizeBDD(std::string filepath, BDD_ID &root)
    {
        std::set<BDD_ID> nodes;
        findNodes(root, nodes);
        std::ofstream ofs(filepath);
        if (!ofs.is_open()) return;

        ofs << "digraph BDD {\n  rankdir=TB;\n  node [shape=box];\n";
        for (BDD_ID id : nodes) {
            if (isConstant(id)) 
                ofs << "  n" << id << " [label=\"" << (id == True() ? "True" : "False") << "\", shape=ellipse];\n";
            else 
                ofs << "  n" << id << " [label=\"" << uniqueTable[id].label << "\\n(id=" << id << ")\"];\n";
        }
        for (BDD_ID id : nodes) {
            if (isConstant(id)) continue;
            ofs << "  n" << id << " -> n" << uniqueTable[id].high << " [label=\"1\"];\n";
            ofs << "  n" << id << " -> n" << uniqueTable[id].low << " [label=\"0\", style=dashed];\n";
        }
        ofs << "}\n";
    }

    void Manager::garbageCollect(const std::vector<BDD_ID> &roots)
    {
        std::set<BDD_ID> reachable;
        for (BDD_ID root : roots) findNodes(root, reachable);

        auto prune = [&](auto &cache) {
            for (auto it = cache.begin(); it != cache.end();) {
                if (reachable.find(it->second) == reachable.end()) it = cache.erase(it);
                else ++it;
            }
        };

        prune(computedTable);
        prune(cofactorTrueCache);
        prune(cofactorFalseCache);
        prune(negCache);
        prune(uniqueMap);
    }

} // namespace ClassProject