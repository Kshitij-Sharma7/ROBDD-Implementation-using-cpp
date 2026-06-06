#!/bin/bash
# Fix isVariable()
sed -i '/bool Manager::isVariable/,/^}/c\
bool Manager::isVariable(BDD_ID x) {\
    if (x < 2 || x >= static_cast<BDD_ID>(uniqueTable.size())) {\
        return false;\
    }\
    \
    const BDDNode\& node = uniqueTable[x];\
    return (node.high == True() \&\& node.low == False() \&\& node.topVar == x);\
}' src/Manager.cpp

# Fix coFactorTrue(f, x)
sed -i '/BDD_ID Manager::coFactorTrue(BDD_ID f, BDD_ID x)/,/^}/c\
BDD_ID Manager::coFactorTrue(BDD_ID f, BDD_ID x) {\
    if (isConstant(f)) {\
        return f;\
    }\
    \
    if (uniqueTable[f].topVar == x) {\
        return uniqueTable[f].high;\
    }\
    \
    if (uniqueTable[f].topVar > x) {\
        return f;\
    }\
    \
    BDD_ID high_cof = coFactorTrue(uniqueTable[f].high, x);\
    BDD_ID low_cof = coFactorTrue(uniqueTable[f].low, x);\
    \
    if (high_cof == low_cof) {\
        return high_cof;\
    }\
    \
    BDD_ID current_top = uniqueTable[f].topVar;\
    for (BDD_ID id = 2; id < static_cast<BDD_ID>(uniqueTable.size()); ++id) {\
        const BDDNode\& node = uniqueTable[id];\
        if (node.topVar == current_top \&\& node.high == high_cof \&\& node.low == low_cof) {\
            return id;\
        }\
    }\
    \
    BDDNode new_node;\
    new_node.topVar = current_top;\
    new_node.high = high_cof;\
    new_node.low = low_cof;\
    new_node.label = uniqueTable[current_top].label;\
    \
    uniqueTable.push_back(new_node);\
    return static_cast<BDD_ID>(uniqueTable.size() - 1);\
}' src/Manager.cpp

# Fix coFactorFalse(f, x)
sed -i '/BDD_ID Manager::coFactorFalse(BDD_ID f, BDD_ID x)/,/^}/c\
BDD_ID Manager::coFactorFalse(BDD_ID f, BDD_ID x) {\
    if (isConstant(f)) {\
        return f;\
    }\
    \
    if (uniqueTable[f].topVar == x) {\
        return uniqueTable[f].low;\
    }\
    \
    if (uniqueTable[f].topVar > x) {\
        return f;\
    }\
    \
    BDD_ID high_cof = coFactorFalse(uniqueTable[f].high, x);\
    BDD_ID low_cof = coFactorFalse(uniqueTable[f].low, x);\
    \
    if (high_cof == low_cof) {\
        return high_cof;\
    }\
    \
    BDD_ID current_top = uniqueTable[f].topVar;\
    for (BDD_ID id = 2; id < static_cast<BDD_ID>(uniqueTable.size()); ++id) {\
        const BDDNode\& node = uniqueTable[id];\
        if (node.topVar == current_top \&\& node.high == high_cof \&\& node.low == low_cof) {\
            return id;\
        }\
    }\
    \
    BDDNode new_node;\
    new_node.topVar = current_top;\
    new_node.high = high_cof;\
    new_node.low = low_cof;\
    new_node.label = uniqueTable[current_top].label;\
    \
    uniqueTable.push_back(new_node);\
    return static_cast<BDD_ID>(uniqueTable.size() - 1);\
}' src/Manager.cpp
