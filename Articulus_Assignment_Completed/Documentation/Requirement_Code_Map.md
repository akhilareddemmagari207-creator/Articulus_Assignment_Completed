# Requirement-to-Code Map

| Requirement in supplied reference | Implementation location |
|---|---|
| 20 × 20 / 400 gray points | `makeGrid()` and `display()` in `main.cpp` |
| Exact mouse-down circle center | `mouse()` in `main.cpp` |
| Dragging updates preview radius | `motion()` in `main.cpp` |
| Rasterized circumference points | `rasterizeCircle()` in `main.cpp` |
| Inner and outer circle radii | `display()` in `main.cpp` (minimum/maximum selected-point distance) |
| Reset previous circle on new drag | `resetRaster()` called on mouse-down |
| Select/deselect grid points | `mouse()` in Best-Fit mode |
| G generates best-fit circle | `keyboard()` and `fitCircle()` |
| C resets grid and fitted circle | `keyboard()` and `resetFit()` |
| Least-squares system / Gaussian elimination | `fitCircle()` and `solve3x3()` |
| Invalid/degenerate input checks | `fitCircle()` and `solve3x3()` |

The current implementation keeps the functionality in a single main.cpp file to make the standalone application straightforward to build and run. The supplied reference recommends separating responsibilities into modules and using the existing Canvas framework.