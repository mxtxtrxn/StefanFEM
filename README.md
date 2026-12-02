# StefanFEM

A C++17 finite element workbench for transient nonlinear heat conduction, with
phase change (Stefan problem), verified by manufactured solutions and analytic
benchmarks.

The project is built from the mesh up: scalar finite elements, sparse assembly,
implicit time integration, nonlinear Newton solves, and a verification harness.
Eigen is used only for linear algebra primitives; the finite element, time
integration, and verification machinery are part of this repository.

**Repository:** https://github.com/mxtxtrxn/StefanFEM

## Problem

Heat conduction becomes numerically delicate when material properties depend on
temperature and when latent heat creates a moving phase-change front. A solver
can produce plausible temperature fields while hiding the wrong convergence
rate, a broken energy balance, or a front that moves at the wrong speed.

StefanFEM targets that gap: a small, verifiable implementation where spatial,
temporal, and nonlinear iteration errors can be separated and measured.

## Hard problem

**Capture a moving phase-change front in a transient nonlinear heat finite
element solver, with quantified spatial, temporal, and nonlinear iteration
errors, and verify the result against the classical Neumann Stefan solution and
manufactured solutions.**

## Status

| Part | State |
| --- | --- |
| Repository scaffold, build, vendored dependencies, smoke tests | In place |
| 2D scalar FEM, MMS, transient integrators, Stefan 1D | Planned, not implemented |
| 3D scalar FEM, large measured case, static report | Planned, not implemented |

Nothing in this repository claims that the planned milestones are already done.

## Build and run

The build is offline. Eigen 3.4.0 and doctest 2.4.11 are vendored under
`external/`.

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j4
ctest --test-dir build --output-on-failure
```

Without Ninja, omit `-G Ninja` and use the default generator.

The full local verification pipeline is:

```bash
sh scripts/verify.sh
```

## Repository layout

```text
include/stefan/        Public headers, by layer
  core/                Types and Eigen aliases
  mesh/                Nodes, elements, meshes, generators
  fe/                  Scalar finite elements and quadrature
  material/            k(T), rho*cp(T), enthalpy / apparent capacity
  physics/             Heat residual/tangent, phase change
  time/                Backward Euler, BDF2/Crank-Nicolson, adaptive dt
  linalg/              Sparse direct/iterative solvers
  io/                  CSV/JSON/VTK-lite output
  verify/              Manufactured solutions and error norms
src/                   Implementations, same layout as include/
tests/                 doctest suite
apps/                  Small executables
docs/                  Roadmap, verification criteria, MMS notes
scripts/               Verification pipeline
external/doctest/      Vendored doctest 2.4.11 (MIT)
external/eigen/        Vendored Eigen 3.4.0 (MPL-2.0)
data/                  Synthetic inputs only
results/               Generated outputs (not committed)
```

## Roadmap

The work is organized in cycles. Cycle 1 is the first deliverable; later cycles
scale the same verified core.

| Cycle | Milestone | Deliverable |
| --- | --- | --- |
| 1 | M1 | 2D scalar mesh, Quad4/Tri3, steady diffusion, patch test |
| 1 | M2 | MMS stationary: `k` constant and `k(T)`, Newton, L2/H1 rates |
| 1 | M3 | Transient smooth MMS: Backward Euler, BDF2/Crank-Nicolson, temporal order |
| 1 | M4 | Stefan 1D Neumann benchmark, enthalpy/apparent capacity, energy balance |
| 2 | M5 | Hex8/Tet4 scalar 3D, 3D patch tests and MMS |
| 2 | M6 | PCG/preconditioner, measured 3D scaling case |
| 2 | M7 | 2D/3D phase-change front case, deterministic measured run |
| 3 | M8 | Adaptive time stepping near front, per-phase properties |
| 3 | M9 | Static JSON/HTML report, no CDN |
| 3 | M10 | Robustness, documentation, final verification report |

Details and exit criteria are in [`docs/roadmap.md`](docs/roadmap.md) and
[`docs/verification.md`](docs/verification.md).

## Verification policy

1. Analytic or manufactured solutions first.
2. A published benchmark value second, with the source cited next to the test.
3. Another code may be used only as an independent checker, never as the
   source of truth.
4. Every reported number must be reproducible by a named test or
   `scripts/verify.sh`.

## Scope and limits

- Target: offline Linux desktop, C++17, CMake, GCC or clang, 4 cores, 16 GB.
- No GPU, Docker, network, database, or system package manager required.
- Data is synthetic or analytic only. No real personal, medical, financial, or
  credential data.
- No machine learning component; this is a numerical verification project.
- The committed large-case target is 500k scalar DOF, measured and reported
  honestly. One million scalar DOF is a stretch goal, not a promise.

## License

MIT. See [`LICENSE`](LICENSE). Third-party notices are in
[`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md).