#ifndef TRIDIAGONAL_SOLVER_H
#define TRIDIAGONAL_SOLVER_H

#include <vector>

std::vector<double> TridiagonalSolver(
    const std::vector<double>& lower,
    const std::vector<double>& mid,
    const std::vector<double>& upper,
    const std::vector<double>& rhs);

#endif // TRIDIAGONAL_SOLVER_H
