# Roadmap

This roadmap defines the intended scope of StefanFEM. It is a plan, not a
status report. A milestone is complete only when its exit criteria in
[`verification.md`](verification.md) pass and the whole suite is green.

## Ground rules

1. A feature lands with a test in the same change.
2. No number is reported before `scripts/verify.sh` or a named test produces it.
3. The baseline suite stays green at every milestone.
4. Tolerances and numeric parameters live in tests, not only in prose.
5. A failed target is reported with the measured value and the reason; it is
   not hidden by tuning.

## Cycle 1: 2D verified core (first deliverable)

### M0 - Scaffold (done)

Repository structure, vendored Eigen/doctest, CMake build, smoke tests, and
verification script skeleton.

Exit criterion: clean configure, build, and `ctest` pass.

### M1 - 2D scalar diffusion

Deliverables:
- `Mesh2D` with Quad4 and Tri3 connectivity.
- Structured rectangular mesh generator.
- Scalar element interface: shape functions, gradients, element matrix/vector.
- Steady diffusion assembly for `-div(k grad T) = Q`.
- Dirichlet and Neumann boundary conditions.
- Linear patch test and manufactured steady solution.

Exit criteria: V1, V2 (constant-k case).

### M2 - Nonlinear stationary heat

Deliverables:
- Temperature-dependent conductivity `k(T)`.
- Nonlinear residual and consistent tangent.
- Newton solver with line search or damping policy, documented.
- MMS cases with smooth nonlinear `k(T)`.

Exit criteria: V2 (nonlinear), V4.

### M3 - Transient smooth problems

Deliverables:
- Mass/capacity matrix for scalar elements.
- Backward Euler.
- Second-order option: BDF2 or Crank-Nicolson, chosen and justified.
- Adaptive time step policy is deferred unless needed; fixed-step convergence
  study comes first.
- Smooth transient MMS with separable spatial/temporal error study.

Exit criteria: V3.

### M4 - Phase change (Stefan 1D)

Deliverables:
- Enthalpy or apparent heat capacity formulation, with the choice documented.
- Regularization interval documented and tested for sensitivity.
- 1D Neumann Stefan analytical benchmark implementation, with its own unit
  tests.
- Global energy balance diagnostic.
- 2D planar-front phase-change case checked against the 1D Neumann reference
  (same material properties, insulated lateral boundaries, profile compared
  along the normal direction), with tolerance fixed in test.

Exit criteria: V5, V6.

## Cycle 2: 3D and scale

### M5 - 3D scalar elements

Deliverables:
- Hex8 and Tet4 scalar elements.
- 3D structured mesh generator.
- 3D patch tests and 3D MMS.

Exit criteria: V1 (3D), V2 (3D).

### M6 - Scalable solve

Deliverables:
- Sparse direct solver baseline kept for correctness.
- PCG with a documented preconditioner (Jacobi minimum; IC0 if feasible).
- Measured scaling report: wall time, peak RSS, iterations, residual.

Exit criteria: V7 (measured target).

### M7 - 3D phase change

Deliverables:
- 3D phase-change case with deterministic output.
- Comparison of at least two time-step sizes / regularization widths, reported.

Exit criteria: V5/V6 on the selected 3D case, V7 determinism.

## Cycle 3: robustness and communication

### M8 - Adaptive time integration

Deliverables:
- Adaptive `dt` controller based on Newton iterations and/or local error
  estimate.
- Explicit behavior near phase-change front.

### M9 - Static report

Deliverables:
- JSON schema for mesh, fields, curves, convergence, provenance.
- Static HTML/CSS/JS report with no CDN.
- Local server through Python standard library.

### M10 - Close-out

Deliverables:
- Input validation and actionable errors.
- Final verification report generated from test outputs.
- Clean-clone instructions and known limitations.

## Risks

| Risk | Mitigation |
| --- | --- |
| Apparent capacity gives oscillatory front | Test energy balance and front position; compare enthalpy formulation |
| MMS source term derived incorrectly | Derive in `docs/mms.md`; verify with symbolic/numeric spot checks in tests |
| Temporal/spatial errors mixed | Run convergence studies with one discretization held fixed |
| 3D direct solve runs out of memory | Add PCG early in cycle 2; keep 500k scalar DOF as committed target |
| Stefan reference implemented incorrectly | Unit-test the Neumann solution evaluator separately from FEM |