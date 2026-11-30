# Matrix Determinant — Laplace Expansion (C++)

Two implementations of Laplace expansion for square integer matrices using `vector<vector<int>>`, `erase()` and recursion.

## Implementations

- `laplace_loop.cpp`: iterates over columns with a `for` loop and recursively calculates minors.
- `laplace_recursive.cpp`: recursively traverses columns and recursively calculates minors (the generalized version of my original approach).

## Mathematical background

Expanding along row `r = 0`:

$$\det(A)=\sum_{c=0}^{n-1}(-1)^{r+c}a_{rc}\det(M_{rc})$$

`M` is the minor matrix obtained by deleting row `r` and column `c`. Each minor is created from a fresh copy, so the current matrix remains unchanged. The base cases are a 1×1 matrix (its only element) and a 2×2 matrix (`ad - bc`).

## Complexity analysis

Copying an n×n matrix costs Θ(n²). Deleting a row costs O(n), and deleting a column costs O(n²) in the worst case. The copy ensures Θ(n²) non-recursive work per column.

### Loop-based implementation

There are n columns, each producing a recursive problem of size n−1:

$$T(n)=nT(n-1)+\Theta(n^3)$$

### Fully recursive implementation

For n > 2 and 0 ≤ c < n, the first recursive call reduces the dimensions; the second advances the column:

$$T(n,c)=T(n-1,0)+T(n,c+1)+\Theta(n^2)$$

After expanding k times from column zero:

$$T(n,0)=kT(n-1,0)+T(n,k)+\Theta(kn^2)$$

Set k = n. The terminal call costs Θ(n²) because the matrix is passed by value (the return itself costs Θ(1)). Thus:

$$T(n,0)=nT(n-1,0)+\Theta(n^3)$$

### Solving the recurrence

Dividing by n! and expanding down to n = 2 gives:

$$\frac{T(n)}{n!}=\frac{T(2)}{2!}+\sum_{j=3}^{n}\Theta\left(\frac{j^3}{j!}\right)$$

The series converges (by the ratio test), and the positive base cost gives a constant lower bound. Therefore T(n) = Θ(n!).

| Property | Loop + recursion | Two recursive calls |
|---|---|---|
| Time | Θ(n!) | Θ(n!) |
| Peak auxiliary space (as written, by value) | Θ(n³) | Θ(n⁴) |
| Maximum stack depth | Θ(n) | Θ(n²) |

The recursive column traversal retains additional frames and their matrix copies. Both implementations are educational rather than efficient for large matrices. Gaussian elimination uses O(n³) arithmetic operations.

## Build and run

Compile each program separately (each has its own `main`):

```bash
g++ -std=c++17 -O2 laplace_loop.cpp -o laplace_loop
g++ -std=c++17 -O2 laplace_recursive.cpp -o laplace_recursive
./laplace_loop
./laplace_recursive
```

Example input:

```text
3
1 2 3
4 5 6
7 8 10
```

Expected determinant: `-3`.

## Limitations

Both programs accept positive dimensions and integer entries. `long long` reduces but does not eliminate overflow risk: all intermediate arithmetic must fit in that type. Factorial running time limits practical matrix sizes.
