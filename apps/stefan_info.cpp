#include "stefan/verify/mms.hpp"

#include <iostream>

int main() {
  const auto f = stefan::verify::make_steady_sinusoidal(300.0, 10.0, 1.0);
  std::cout << "StefanFEM scaffold\n";
  std::cout << "MMS sample: " << f.name << "\n";
  std::cout << "T(0.5,0.5,0) = " << f.value(0.5, 0.5, 0.0) << "\n";
  std::cout << "laplacian(0.5,0.5,0) = " << f.laplacian(0.5, 0.5, 0.0) << "\n";
  return 0;
}
