# BDD Implementation Notes

## Core Algorithm: ite()
- Implements if-then-else with Shannon expansion
- Uses unique table to avoid duplicate nodes
- Handles all terminal cases correctly
- Recursive co-factoring for variable ordering

## Data Structures:
- `BDDNode`: {high, low, topVar, label}
- `uniqueTable`: vector of BDDNode
- Variable IDs start at 2

## Performance Characteristics:
- Time: O(unique table size) for node lookup
- Space: O(nodes) in unique table
- No computed table (memoization) yet - for Part 2 optimization

## Test Coverage:
- 33 tests covering all interface functions
- All tests pass (100% coverage)
