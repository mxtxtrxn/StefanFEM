#include "stefan/verify/mms.hpp"

#include <cmath>
#include <stdexcept>

namespace stefan::verify {

ManufacturedScalarField make_steady_sinusoidal(Scalar T0, Scalar A, Scalar L) {
  if (L <= 0.0) throw std::invalid_argument("L must be positive");
  const Scalar k = 3.14159265358979323846 / L;
  ManufacturedScalarField f;
  f.name = "steady_sinusoidal";
  f.value = [=](Scalar x, Scalar y, Scalar /*t*/) {
    return T0 + A * std::sin(k * x) * std::sin(k * y);
  };
  f.d_dt = [](Scalar, Scalar, Scalar) { return 0.0; };
  f.laplacian = [=](Scalar x, Scalar y, Scalar /*t*/) {
    return -2.0 * A * k * k * std::sin(k * x) * std::sin(k * y);
  };
  return f;
}

Scalar l2_error(const Vector& numeric, const Vector& reference) {
  if (numeric.size() != reference.size()) {
    throw std::invalid_argument("size mismatch");
  }
  return (numeric - reference).norm() / std::sqrt(static_cast<Scalar>(numeric.size()));
}

Scalar linf_error(const Vector& numeric, const Vector& reference) {
  if (numeric.size() != reference.size()) {
    throw std::invalid_argument("size mismatch");
  }
  return (numeric - reference).cwiseAbs().maxCoeff();
}

} // namespace stefan::verify
