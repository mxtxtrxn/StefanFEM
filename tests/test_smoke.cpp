#include "doctest.h"

#include "stefan/core/types.hpp"
#include "stefan/verify/mms.hpp"

#include <cmath>

TEST_CASE("core types compile and behave as scalar aliases") {
  stefan::Vector v(3);
  v << 1.0, 2.0, 3.0;
  CHECK(v.size() == 3);
  CHECK(v.sum() == doctest::Approx(6.0));

  stefan::Matrix m = stefan::Matrix::Identity(2, 2);
  CHECK(m(0, 0) == doctest::Approx(1.0));
  CHECK(m(0, 1) == doctest::Approx(0.0));
}

TEST_CASE("steady sinusoidal MMS has expected value and laplacian") {
  const auto f = stefan::verify::make_steady_sinusoidal(300.0, 10.0, 1.0);
  const double pi = 3.14159265358979323846;

  CHECK(f.value(0.5, 0.5, 0.0) == doctest::Approx(310.0));
  CHECK(f.value(0.0, 0.5, 0.0) == doctest::Approx(300.0));
  CHECK(f.d_dt(0.2, 0.3, 1.0) == doctest::Approx(0.0));

  const double lap = f.laplacian(0.5, 0.5, 0.0);
  CHECK(lap == doctest::Approx(-2.0 * 10.0 * pi * pi));
}

TEST_CASE("error norms return zero for identical vectors") {
  stefan::Vector a(4);
  a << 1.0, 2.0, 3.0, 4.0;
  CHECK(stefan::verify::l2_error(a, a) == doctest::Approx(0.0));
  CHECK(stefan::verify::linf_error(a, a) == doctest::Approx(0.0));
}
