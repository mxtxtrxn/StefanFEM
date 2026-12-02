# Manufactured solutions (MMS) notes

This file records the manufactured-solution choices and their derivations. No
manufactured case is used in a test until its derivation is written here and
spot-checked numerically.

## Why MMS

For nonlinear transient heat, exact closed-form solutions are rare. MMS lets us
choose a smooth field `T_exact(x,t)`, compute the implied source term and
boundary conditions from the PDE, and then measure the solver error against the
known field.

## PDE form

We solve the scalar heat equation:

```text
rho(T) * cp(T) * dT/dt - div(k(T) * grad(T)) = Q(x,t)
```

with Dirichlet or Neumann boundary conditions as required by the case.

For a manufactured `T_exact`, the source term is:

```text
Q(x,t) = rho(T_exact)*cp(T_exact)*dT_exact/dt - div(k(T_exact)*grad(T_exact))
```

The divergence term must be expanded consistently when `k` depends on `T`.

## M1/M2 candidate: steady nonlinear diffusion

Proposed field (to be finalized in test):

```text
T(x,y) = T0 + A * sin(pi*x/L) * sin(pi*y/L)
k(T)   = k0 * (1 + beta * T)
Q      = -div(k(T) grad(T))
```

Derivation checklist:
- compute `grad(T)`
- compute `k(T)*grad(T)`
- compute divergence
- evaluate boundary values/fluxes from the same `T`
- spot-check `Q` by finite difference of flux in a unit test

## M3 candidate: transient smooth MMS

Proposed field:

```text
T(x,y,t) = T0 + A * exp(-alpha*t) * sin(pi*x/L) * sin(pi*y/L)
```

with either constant `k` or smooth `k(T)`. The temporal term gives a nonzero
`dT/dt` contribution and allows temporal order studies by fixing the mesh.

## M4 reference: Neumann Stefan problem

The 1D two-phase Stefan problem has a classical similarity solution (Neumann
solution). The implementation of that analytical reference will be unit-tested
independently before it is used as an FEM benchmark.

Checklist:
- cite the exact reference used in the test
- implement similarity variable and transcendental condition
- test the reference evaluator against tabulated/known values
- only then compare FEM front position and temperature profile

## Reporting

Each MMS test records:
- manufactured field name and parameters
- mesh sizes / time steps
- observed error norms
- observed rate
- pass/fail tolerance