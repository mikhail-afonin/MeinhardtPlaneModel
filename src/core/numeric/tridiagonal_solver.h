#ifndef TRIDIAGONAL_SOLVER_H
#define TRIDIAGONAL_SOLVER_H

#include <vector>

void solveTridiagonal(const std::vector<double>& lower,
                      std::vector<double>& diagonal,
                      const std::vector<double>& upper,
                      std::vector<double>& rhs);

#endif // TRIDIAGONAL_SOLVER_H
