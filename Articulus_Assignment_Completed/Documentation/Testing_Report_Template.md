# Testing Report Template

Run these tests on the target machine and fill the Actual Result and Status columns. Do not mark a test Pass until it has been executed.

| Test | Expected result | Actual result | Status |
|---|---|---|---|
| Application startup | 20 × 20 gray grid appears | 20 × 20 gray grid appeared successfully. | Pass |
| Circle drag | Preview follows mouse | Circle preview followed the mouse during dragging. | Pass |
| Circle rasterization | Circumference points highlighted | Circumference points were highlighted successfully. | Pass |
| Inner/outer circles | Thin red circles appear | Thin red inner and outer circles appeared. | Pass |
| New circle | Previous result resets | Previous circle result was reset when drawing a new circle. | Pass |
| Point selection | Click toggles gray/blue | Clicking points toggled gray and blue colors. | Pass |
| Best-fit circle | G draws fitted circle | Pressing G displayed the best-fit circle. | Pass |
| Clear command | C clears points and circle | Pressing C cleared the selected points and circle. | Pass |
| Insufficient points | Safe message; no crash | Message appeared when fewer than 3 points were selected. No crash occurred. | Pass |
| Collinear points | Degenerate fit rejected | Collinear points were rejected with an error message. | Pass |
| Repeated fitting | Updated fit is displayed | Updated best-fit circle appeared after changing selected points and pressing G again. | Pass |