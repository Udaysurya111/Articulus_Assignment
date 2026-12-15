# Algorithm Explanation

## Problem 1 – Circle Rasterization

### Grid generation
The application creates a 20 × 20 set of evenly spaced sample points (400 points total). Each point has a canvas position and a visual state. The initial state is gray.

### Coordinate mapping
Mouse coordinates arrive in window coordinates with the origin at the top-left. The Canvas drawing helpers convert the vertical coordinate for OpenGL's bottom-left-oriented projection. Keeping this conversion in the drawing layer lets the interaction and grid logic use a consistent top-left coordinate system.

### Circle radius
The mouse-down position is the circle center. While the left button is dragged, the radius is the Euclidean distance from the center to the current mouse position:

`r = sqrt((x - cx)^2 + (y - cy)^2)`

### Grid-point rasterization
For each grid point `(px, py)`, calculate its distance from the circle center:

`d = sqrt((px - cx)^2 + (py - cy)^2)`

The radial error is `e = abs(d - r)`. A point close to the ideal circumference is highlighted according to the selection strategy and tolerance implemented in `MyCanvas.cpp`. The original circle is drawn thick blue; inner and outer bounds are drawn thin red. Starting a new circle clears the previous result.

## Problem 2 – Best-Fit Circle

### Point selection
The application checks the distance between a click and every grid point. If the nearest point is within the click tolerance, its selected state is toggled. Selected points are blue; unselected points are gray.

### Least-squares model
The circle equation is:

`(x - a)^2 + (y - b)^2 = r^2`

Expanding gives:

`x^2 + y^2 + A*x + B*y + C = 0`

where `A = -2a`, `B = -2b`, and `C = a^2 + b^2 - r^2`.

For each selected point, let `z = -(x^2 + y^2)`. The linear model is:

`A*x + B*y + C = z`

The implementation accumulates the sums needed to form the 3 × 3 normal-equation system:

```text
[ Σx²   Σxy   Σx  ] [A]   [Σxz]
[ Σxy   Σy²   Σy  ] [B] = [Σyz]
[ Σx    Σy     n  ] [C]   [Σz ]
```

The points are translated by their mean before the sums are formed to improve numerical conditioning.

### Gaussian elimination
`CircleFitter.cpp` solves the 3 × 3 system using Gaussian elimination with partial pivoting. At each column, it selects the remaining row with the largest absolute pivot, swaps rows when needed, eliminates entries below the pivot, and uses back-substitution to recover `A`, `B`, and `C`.

### Recovering the circle
For coordinates in the translated frame:

`a = -A/2`
`b = -B/2`
`r = sqrt((A² + B²)/4 - C)`

The mean translation is then added back to the center.

### Invalid-input handling
- Fewer than three selected points: report insufficient points.
- Singular or nearly singular system: reject the fit.
- Non-positive or non-finite radius squared: reject the fit.
- Non-finite center or radius: reject the fit.

The fitting module returns circle parameters and does not call OpenGL drawing functions. Rendering remains the responsibility of `MyCanvas`.
