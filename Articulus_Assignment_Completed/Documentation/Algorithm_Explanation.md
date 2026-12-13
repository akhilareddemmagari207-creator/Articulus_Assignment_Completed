# Algorithm Explanation

## Problem 1 – Circle Rasterization
1. On left-button down, save the exact cursor location as the center and clear the previous result.
2. While dragging, calculate the preview radius with `sqrt(dx*dx + dy*dy)`.
3. On release, divide 360 degrees into 72 angular sectors.
4. For each grid point, compute its distance `d` from the center and radial error `abs(d-r)`. Keep the lowest-error point per sector.
5. Highlight a sector's point when its error is no greater than 0.85 grid spacing.
6. The inner boundary radius is the minimum center-to-highlighted-point distance; the outer boundary radius is the maximum.
7. Render the original circle in thick blue, the two bounds in thin red, and representative grid points in blue.

## Problem 2 – Best-Fit Circle
The algebraic circle equation is:
`x² + y² + A*x + B*y + C = 0`.

For each selected point, the least-squares system is accumulated from the sums of powers and products of x and y. The resulting 3 × 3 normal-equation matrix is solved using Gaussian elimination with partial pivoting. Then:
- center x = `-A/2`
- center y = `-B/2`
- radius = `sqrt((A²+B²)/4 - C)`

At least three selected points and a non-singular system are required. Invalid radius values are rejected.

## Implementation decisions
The supplied assignment reference leaves the rasterization tolerance and exact representative-point strategy open. This implementation documents its sector-based approach and tolerance. It follows the reference's min/max interpretation for inner and outer radii.
