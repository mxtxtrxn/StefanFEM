# Verification criteria

This file states what "done" means. Tolerances marked *proposed* are frozen in
the test that enforces them before the milestone is claimed.

## Reference policy

1. Closed-form or manufactured solution first.
2. Published benchmark second, cited next to the expected values in the test.
3. Another code may be used only as an independent checker.
4. Every reported number must be reproducible by `scripts/verify.sh` or a named
   test.

## Scaffold baseline

| Item | Evidence |
| --- | --- |
| CMake configure and build offline with vendored Eigen/doctest | `scripts/verify.sh` |
| doctest suite green | `ctest --test-dir build --output-on-failure` |

## Acceptance criteria

| ID | Case | Reference | Tolerance | Milestone |
| --- | --- | --- | --- | --- |
| V1 | Scalar patch test (2D, then 3D) | Linear field with exact boundary flux | machine precision to 1e-10, fixed in test | M1, M5 |
| V2 | Steady MMS, constant and nonlinear `k(T)` | Manufactured solution | L2/H1 rate within 5% of theoretical order | M1, M2, M5 |
| V3 | Smooth transient MMS | Manufactured solution | BE order ~1; BDF2/CN order ~2; rate band fixed in test | M3 |
| V4 | Nonlinear tangent | Finite difference of residual | 1e-6 relative, or value fixed in test | M2 |
| V5 | Neumann Stefan benchmark (1D and 2D planar front) | Classical analytical solution (source cited in test) | front and profile error fixed in test after reference validation; 2D planar-front case checked against 1D reference | M4, M7 |
| V6 | Energy balance | Integrated source/boundary/enthalpy | relative imbalance under tolerance fixed in test | M4, M7 |
| V7 | Large scalar case | Measured on target desktop | 500k scalar DOF, time and peak RSS reported; deterministic hash | M6, M7 |

## What does not count

- A screenshot without the JSON or CSV that produced it.
- A convergence rate without refinement levels and observed values.
- A front position that looks right without energy balance diagnostic.
- A benchmark number produced on hardware other than the stated target.
- A large-case claim without measured time, memory, and result hash.

## Reproduce

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j4
ctest --test-dir build --output-on-failure
```

or:

```bash
sh scripts/verify.sh
```