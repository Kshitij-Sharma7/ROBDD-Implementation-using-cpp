# VDS BDD Project - Copilot Instructions

## Project Overview
This is a C++17 Binary Decision Diagram (BDD) library implementing ROBDD (Reduced Ordered BDD) manipulation as taught in RPTU's "Verification of Digital Systems" course. The project follows **Test-Driven Development (TDD)** methodology and uses CMake with Google Test for verification.

**Key Architecture**: Interface-based design with `ManagerInterface.h` defining the contract (ITE-based operations, cofactoring, Boolean operations) and `Manager.cpp` implementing the core BDD logic.

## Build & Test Workflow

### CMake Build System
- **Root config**: `CMakeLists.txt` (auto-downloads Google Test, sets C++17 flags, configures include paths)
- **Source build**: `src/CMakeLists.txt` (builds `Manager` library)
- **Test build**: `src/test/CMakeLists.txt` (links `Manager` library + gtest)
- **Build command**: `cmake --build .` from build directory (CMake auto-generates platform-specific build files)

### Running Tests
- Test framework: **Google Test (gtest)** initialized in `src/test/main_test.cpp`
- Test file: `src/test/Tests.h` (add test cases here using `TEST(SuiteName, TestName)`)
- Entry point: `src/test/main_test.cpp` calls `RUN_ALL_TESTS()`
- All tests link against the `Manager` library

## Code Organization & Patterns

### Interface-Implementation Split
- **ManagerInterface.h**: Abstract base with virtual methods defining BDD operations (never modify signatures without discussion)
  - Core operations: `createVar`, `True()`, `False()`, `isConstant`, `topVar`, `ite`
  - Cofactoring: `coFactorTrue`, `coFactorFalse` (with/without variable argument)
  - Boolean ops: `and2`, `or2`, `xor2`, `neg`, `nand2`, `nor2`, `xnor2`
  - Utilities: `getTopVarName`, `findNodes`, `findVars`, `uniqueTableSize`, `visualizeBDD`

- **Manager.h/cpp**: Concrete implementation (inherits `ManagerInterface`)
  - Current state: Header only declares `ClassProject` namespace
  - Must implement all virtual methods from interface
  - Internal data structure for ROBDD nodes should use unique table + computed table pattern

### Namespace Convention
All code lives in `namespace ClassProject`—maintain this convention for consistency.

## TDD Development Guidelines

1. **Write tests first**: Add test cases in `Tests.h` before implementing
2. **Test naming**: Use descriptive test names like `TEST(Manager, CreateVariableReturnsValidID)` 
3. **Link order**: Tests must link `Manager` library first, then gtest
4. **Incremental implementation**: Implement one method at a time per TDD cycle

## BDD-Specific Concepts

- **BDD_ID**: Type alias for `size_t` node identifiers; used as opaque handles to BDD nodes
- **ITE (If-Then-Else)**: Core recursive operation—other Boolean operations typically reduce to ITE calls
- **Cofactoring**: Shannon expansion (set variable true/false and simplify)
- **Unique Table**: Should maintain node uniqueness to ensure canonical form and sharing
- **Variable Ordering**: Assumption: variables ordered by creation time or explicit ordering

## External Dependencies
- **Boost**: Installed as Ubuntu package (`libboost-all-dev`)—available if needed for utilities
- **Google Test**: Auto-downloaded during CMake configuration; no manual installation required
- **Doxygen**: Optional for documentation generation (mentioned in README)

## Important Notes
- Code uses C++17 (set in root `CMakeLists.txt`)
- Project split across 3 parts: (1) Basic BDD, (2) Performance optimization, (3) Application (state-space)
- CI pipeline integration is mandatory (Part 1 requirement)
- Use consistent naming: `createVar` (camelCase), not C-style or snake_case
