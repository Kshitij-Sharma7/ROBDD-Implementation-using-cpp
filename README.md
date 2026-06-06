# Verification of Digital Systems Project

This repository contains a complete implementation of a minimal Binary Decision Diagram (BDD) package in C++, together with performance improvements and a symbolic reachability analysis application.

The project is divided into three parts:
1. BDD core library
2. Performance optimization
3. Symbolic state-space reachability

This README documents the repository structure, the implementation goals for each part, and the achieved results.

---

## Project Overview

This repository implements a verified BDD-based toolchain for the Verification of Digital Systems course.

Key capabilities:
- Canonical ROBDD construction with unique-node sharing
- ITE-based Boolean function evaluation
- Common Boolean operations (`and`, `or`, `xor`, `not`, `nand`, `nor`, `xnor`)
- Symbolic reachability analysis for finite-state machines
- Unit testing using Google Test
- Build orchestration via CMake

The implementation allows verification of reachability properties and state distances in symbolic state spaces without explicit state enumeration.

---

## Part 1: BDD Core Implementation

### What was implemented
- A ROBDD manager in `src/Manager.cpp` and `src/Manager.h`
- Public BDD API in `src/ManagerInterface.h`
- Core methods:
  - `createVar`
  - `ite`
  - `and2`, `or2`, `xor2`, `neg`, `nand2`, `nor2`, `xnor2`
  - `topVar`, `isConstant`, `isVariable`
- Canonical BDD behavior through:
  - unique table deduplication
  - ITE memoization
  - zero/one terminal reduction rules

### Why it matters
ROBDDs provide a compact and deterministic representation for Boolean functions, making them a strong foundation for formal verification and symbolic computation.

### Results
- A complete BDD core library with canonical structure and memoization
- Correct handling of recursive BDD operations
- A testable API ready for further optimizations and application use

---

## Part 2: Performance Improvement

### What was optimized
- Critical ITE recursion paths
- Unique-table lookup and deduplication efficiency
- Cache reuse for repeated BDD operations
- Garbage collection of intermediate memoization state

### Goals achieved
- Reduced redundant work in the BDD engine
- Improved runtime behavior for repeated Boolean operations
- Prepared the implementation for benchmark-driven evaluation

### Results
- Performance-focused BDD improvements incorporated into the codebase
- Execution path refined for common symbolic operations

---

## Part 3: Symbolic Reachability Analysis

### What was built
- Reachability engine in `src/Reachability.cpp` and `src/Reachability.h`
- Reachability interface in `src/ReachabilityInterface.h`
- Support for:
  - initial-state encoding
  - transition relation construction
  - reachability fixed-point iteration
  - BDD-based image computation
  - existential quantification over inputs

### Core technique
The reachability analysis uses symbolic model checking with BDDs:
1. Represent initial states symbolically
2. Construct the transition relation over current and next state bits
3. Compute the forward image of the current reachable set
4. Iterate until no new states appear
5. Query reachability by intersecting state BDDs

### What it enables
- Efficient reachability queries on FSMs
- Symbolic handling of input-dependent transitions
- Minimum transition distance computation

### Results
- Working symbolic reachability analysis for bit-vector state machines
- Support for input-aware transition modeling
- Reachability and distance queries implemented and tested

---

## Build and Test

### Prerequisites
- C++ compiler with CMake support
- Google Test is downloaded automatically by CMake
- On Windows/WSL, use a standard developer toolchain with CMake

### Build
```powershell
cd "c:\Users\crksh\OneDrive\Documents\RPTU\VDS\VDS Project\vdscp13"
cmake -B build
cmake --build build
```

### Run tests
```powershell
cmake --build build --target test
```

---

## Repository Structure

- `src/Manager.cpp` / `src/Manager.h` — core ROBDD implementation
- `src/ManagerInterface.h` — public BDD manager API
- `src/Reachability.cpp` / `src/Reachability.h` — symbolic reachability engine
- `src/ReachabilityInterface.h` — reachability API contract
- `src/test/` — Google Test coverage for BDD and reachability
- `CMakeLists.txt` — project build definition
- `README.md` — project summary and usage guide

---

## Summary

This project demonstrates:
- a working **ROBDD implementation in C++**
- **performance-aware optimization** of symbolic operations
- a **symbolic FSM reachability checker** using BDDs
- a complete **CMake + Google Test** development workflow



---

## Contact

Project contributors: Kshitij Sharma, Aditya Manoj Sahu & Karunya 

For details, inspect the source files under `src/` and the test suite under `src/test/`.
