# Testing Report

**Environment:** Windows + MSYS2 UCRT64 + GCC + FreeGLUT  
**Date:** 14 December 2026  
**Important:** The statuses below distinguish behaviours visibly confirmed by the user's run from checks still to be performed. Do not mark an untested case as passed.

| Test | Expected result | Actual result / evidence | Status |
|---|---|---|---|
| Problem 1 application startup | 20 × 20 grid appears | User confirmed Problem 1 runs correctly; initial-grid screenshot still needs to be added here. | Pass (user-confirmed) |
| Problem 1 circle drag | Circle preview follows drag | User confirmed Problem 1 works; retain a screenshot/video as evidence. | Pass (user-confirmed) |
| Problem 1 rasterization | Circumference points highlighted; original/inner/outer circles shown | User confirmed the updated program works; detailed edge-case evidence not supplied. | Pass (user-confirmed) |
| Problem 1 reset | Previous result clears on a new circle / reset control | Not separately demonstrated in the available evidence. | Retest |
| Problem 2 startup | 20 × 20 gray grid appears | Visible in supplied screenshot. | Pass |
| Problem 2 point selection | Click toggles gray/blue state | Blue selected points are visible in supplied screenshot. | Pass |
| Problem 2 best-fit circle | `G` draws a circle through selected samples | Blue fitted circle visible; terminal prints center and radius. | Pass |
| Problem 2 clear command | `C` clears selections and circle | Not demonstrated in supplied screenshot. | Retest |
| Problem 2 insufficient input | Fewer than 3 points rejected without crash | Terminal shows the message “Select at least 3 points before fitting a circle.” | Pass |
| Problem 2 collinear / nearly collinear input | Degenerate fit rejected | Not demonstrated in supplied evidence. | Retest |
| Problem 2 repeated fitting | Re-fitting updates circle using current selected points | Terminal shows several successive fitted-circle outputs, but a controlled repeatability test is still recommended. | Partial |

## Additional manual tests before submission
1. In Problem 1, draw small and large circles, circles near each canvas boundary, and draw a second circle to verify reset.
2. In Problem 2, press `C`, select exactly two points and press `G`.
3. In Problem 2, select three points on one straight line and press `G`; verify the application rejects the fit and remains responsive.
4. Select a set of points distributed around a known circle, press `G`, then deselect/add a point and press `G` again.
5. Close and rebuild both executables from a clean copy of this submission folder.
