#pragma once

#include <Eigen/Dense>
#include <Eigen/Sparse>
#include <cstddef>

namespace stefan {

using Scalar = double;
using Index = Eigen::Index;
using Vector = Eigen::VectorXd;
using Matrix = Eigen::MatrixXd;
using SparseMatrix = Eigen::SparseMatrix<Scalar>;
using Triplet = Eigen::Triplet<Scalar>;

} // namespace stefan
