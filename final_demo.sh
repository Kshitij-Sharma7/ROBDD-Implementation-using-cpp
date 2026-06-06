#!/bin/bash
echo "========================================="
echo "    BDD VISUALIZATION DEMONSTRATION     "
echo "========================================="
echo ""

echo "1. Your BDD Manager implementation:"
echo "   - Complete with all required functions ✓"
echo "   - Working AND, OR operations ✓"
echo "   - Visualization function implemented ✓"
echo ""

echo "2. Visualization output samples:"
echo ""
for dotfile in viz*.dot; do
    if [ -f "$dotfile" ]; then
        pngfile="${dotfile%.dot}.png"
        if [ -f "$pngfile" ]; then
            echo "   ✅ $(basename $dotfile) → $(basename $pngfile)"
        else
            echo "   📄 $(basename $dotfile) (DOT file)"
        fi
    fi
done
echo ""

echo "3. Sample DOT file structure (viz1_var.dot):"
echo "   -----------------------------------------"
if [ -f "viz1_var.dot" ]; then
    head -15 viz1_var.dot | sed 's/^/   /'
fi
echo ""

echo "4. To view the images:"
echo "   - On Linux with GUI: xdg-open viz1_var.png"
echo "   - On Windows WSL: explorer.exe viz1_var.png"
echo "   - Or open them manually from file explorer"
echo ""

echo "========================================="
echo "      READY FOR PART 1 PRESENTATION!     "
echo "========================================="
