# Articulus – Software Engineer (C++) Assignment

## Scope completed
This package implements the two mandatory problems described in the supplied reference material.

### Problem 1 – Circle Rasterization
- Creates a 20 × 20 grid (400 points), initially gray.
- Uses the exact mouse-down location as the circle center.
- Updates a preview circle while the left mouse button is held and dragged.
- On release, rasterizes the circumference using a documented angular-sector strategy.
- Highlights representative grid points in blue.
- Draws the user-defined circle with a thick blue line.
- Draws inner and outer circles with thin red lines, using the minimum and maximum distances of highlighted points from the original center.
- Starting a new circle clears the previous result.

### Problem 2 – Best-Fit Circle
- Reuses the 20 × 20 grid.
- A click near a grid point toggles it between gray and blue.
- `G` calculates and displays an algebraic least-squares best-fit circle.
- `C` clears all selected points and removes the fitted circle.
- Rejects insufficient points, singular/collinear inputs, invalid radius-squared values and non-finite results.

## Controls
- `1`: switch to Circle Rasterization.
- `2`: switch to Best-Fit Circle.
- Problem 1: hold the left mouse button, drag, and release.
- Problem 2: click points to select/deselect; press `G` to fit; press `C` to clear.
- `Esc`: exit.

## Implementation details
The circle rasterizer evaluates the 400 grid points, assigns them to 72 angular sectors, and keeps the closest candidate per sector. A candidate is highlighted only when its radial error is within 0.85 grid spacing. This is one consistent strategy permitted by the reference material; the brief explicitly says the exact tolerance/selection strategy is left to the candidate and should be documented.

The best-fit circle uses the expanded equation:

`x² + y² + A*x + B*y + C = 0`

The 3 × 3 least-squares normal-equation system is solved using Gaussian elimination with partial pivoting. The center and radius are recovered from the fitted coefficients.

## Important limitation about the starter project
The supplied reference describes the company's existing `Canvas.h/.cpp`, `MyCanvas.h/.cpp`, `main.cpp`, and GLUT files, but those actual source files were not included in the material supplied here. Therefore this package is a standalone GLUT/OpenGL implementation of the required behavior. It cannot honestly be described as a modification of the company's starter code. If the company requires its exact framework, the implementation must be integrated into those original files.

## Build

Requirements:
- GCC C++ compiler
- MSYS2 UCRT64 environment
- FreeGLUT
- OpenGL and GLU libraries

Open the MSYS2 UCRT64 terminal and run:

```bash
cd /d/Articulus_Assignment_Completed/build
g++ ../main.cpp -o ArticulusAssignment.exe -lfreeglut -lopengl32 -lglu32
./ArticulusAssignment.exe


## Submission checklist

Before sending this assignment:
1. Build and run the application on the target Windows environment using MSYS2 UCRT64 and the installed FreeGLUT/OpenGL libraries.
2. Verify every item in `Documentation/Testing_Report.md`.
3. Capture real screenshots from the running application.
4. Confirm whether the employer accepts the standalone implementation or requires integration into its starter framework.
5. Do not include fabricated screenshots or untested results.