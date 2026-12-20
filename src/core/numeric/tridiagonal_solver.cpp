#include "tridiagonal_solver.h"

#include <cmath>
#include <stdexcept>

void solveTridiagonal(const std::vector<double>& lower, std::vector<double>& diagonal, const std::vector<double>& upper, std::vector<double>& rhs) {
    const std::size_t n = diagonal.size();

    if (n == 0 || lower.size() != n || upper.size() != n || rhs.size() != n) {
        throw std::invalid_argument("Error");
    }

    for (std::size_t i = 0; i < n; ++i) {
        if (!std::isfinite(diagonal[i]) || !std::isfinite(rhs[i]) ||
            (i > 0 && !std::isfinite(lower[i])) ||
            (i + 1 < n && !std::isfinite(upper[i]))) {
            throw std::runtime_error("Non-finite tridiagonal system");
        }
    }

    // Прямой ход
    for (std::size_t i = 1; i < n; ++i) {
        if (!std::isfinite(diagonal[i - 1]) ||
            diagonal[i - 1] == 0.0) {
            throw std::runtime_error("Error");
        }

        const double multiplier = lower[i] / diagonal[i - 1];

        diagonal[i] -= multiplier * upper[i - 1];
        rhs[i] -= multiplier * rhs[i - 1];
        if (!std::isfinite(diagonal[i]) || !std::isfinite(rhs[i])) {
            throw std::runtime_error("Non-finite tridiagonal elimination");
        }
    }

    if (!std::isfinite(diagonal[n - 1]) || diagonal[n - 1] == 0.0) {
        throw std::runtime_error("Error");
    }

    // Обратный ход
    rhs[n - 1] /= diagonal[n - 1];
    if (!std::isfinite(rhs[n - 1])) {
        throw std::runtime_error("Non-finite tridiagonal solution");
    }

    for (std::size_t i = n - 1; i > 0; --i) {
        rhs[i - 1] =
            (rhs[i - 1] - upper[i - 1] * rhs[i]) / diagonal[i - 1];
        if (!std::isfinite(rhs[i - 1])) {
            throw std::runtime_error("Non-finite tridiagonal solution");
        }
    }
}
