#include "tridiagonal_solver.h"

std::vector<double> TridiagonalSolver(
    const std::vector<double>& lower,
    const std::vector<double>& mid,
    const std::vector<double>& upper,
    const std::vector<double>& rhs) {

    size_t n = lower.size() - 1;

    std::vector<double> alpha(n + 1);
    std::vector<double> beta(n + 1);
    std::vector<double> y(n + 1);

    alpha[1] = upper[0] / mid[0];
    beta[1] = rhs[0] / mid[0];
    //Прямой ход
    for (size_t i = 1; i < n; i++){
        double znam = (mid[i] - lower[i] * alpha[i]);
        alpha[i + 1] = upper[i] / znam;
        beta[i + 1] = (rhs[i] + lower[i] * beta[i]) / znam;
    }
    //Обратный ход
    y[n] = (rhs[n] + lower[n] * beta[n]) / ( mid[n] - lower[n] * alpha[n]);
    for (size_t i = n - 1; i >= 0; i--){
        y[i] = alpha[i + 1] * y[i + 1] + beta[i + 1];
    }

    return y;
}
