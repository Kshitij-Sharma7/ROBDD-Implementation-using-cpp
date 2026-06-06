# BDD Visualization Guide

## Function Implementation
The `visualizeBDD` function is implemented in `src/Manager.cpp`.

## Usage
```cpp
#include "Manager.h"

// Create manager
ClassProject::Manager manager;

// Visualize a variable (works directly)
BDD_ID var = manager.createVar("x");
manager.visualizeBDD("output.dot", var);

// For constants, need workaround (True() returns const reference)
BDD_ID true_id = manager.True();  // Copy to non-const
manager.visualizeBDD("true.dot", true_id);
```

## Converting to Images
```bash
# Install Graphviz
sudo apt-get install graphviz

# Convert DOT to PNG
dot -Tpng file.dot -o file.png
```
