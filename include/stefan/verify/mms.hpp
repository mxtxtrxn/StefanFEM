#pragma once

#include "stefan/core/types.hpp"

#include <functional>
#include <string>

namespace stefan::verify {

struct ManufacturedScalarField {
  std::string name;
  std::function<Scalar(Scalar x, Scalar y, Scalar t)> value;
  std::function<Scalar(Scalar x, Scalar y, Scalar t)> d_dt;
  std::function<Scalar(Scalar x, Scalar y, Scalar t)> laplacian;
};

// Steady 2D manufactured field:
//   T(x,y) = T0 + A * sin(pi*x/L) * sin(pi*y/L)
//   -laplacian(T) = 2*A*(pi/L)^2 * sin(pi*x/L) * sin(pi*y/L)
ManufacturedScalarField make_steady_sinusoidal(Scalar T0, Scalar A, Scalar L);

Scalar l2_error(const Vector& numeric, const Vector& reference);
Scalar linf_error(const Vector& numeric, const Vector& reference);

} // namespace stefan::verify
