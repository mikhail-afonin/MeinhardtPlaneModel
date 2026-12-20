#include "initial_values.h"

#include <cmath>
#include <numbers>
#include <stdexcept>

void initializeState(const Grid2D& grid, SimulationState& state, const InitialValues& initial) {
    const auto nx = grid.getNx();
    const auto ny = grid.getNy();

    const auto validSize = [nx, ny](const Field2D<double>& field) {
        return field.getColumns() == nx + 1 &&
               field.getRows() == ny + 1;
    };

    if (!validSize(state.a) ||
        !validSize(state.b) ||
        !validSize(state.c)) {
        throw std::invalid_argument("Invalid argument");
    }

    // Don't allow invalid input to silently become NaN/Inf in the solver.
    if (!std::isfinite(initial.aBase) ||
        !std::isfinite(initial.bBase) ||
        !std::isfinite(initial.cBase)) {
        throw std::invalid_argument("Initial concentrations must be finite");
    }
    for (const CosineMode& mode : initial.modes) {
        if (!std::isfinite(mode.amplitudeA) ||
            !std::isfinite(mode.amplitudeB) ||
            !std::isfinite(mode.amplitudeC)) {
            throw std::invalid_argument("Mode amplitudes must be finite");
        }
    }

    for (std::size_t j = 0; j <= ny; ++j) {
        const double y = static_cast<double>(j) / static_cast<double>(ny);

        for (std::size_t i = 0; i <= nx; ++i) {
            const double x = static_cast<double>(i) / static_cast<double>(nx);

            double a = initial.aBase;
            double b = initial.bBase;
            double c = initial.cBase;

            for (const CosineMode& mode : initial.modes) {
                const double shape = std::cos(static_cast<double>(mode.k) * std::numbers::pi * x) *
                                     std::cos(static_cast<double>(mode.l) * std::numbers::pi * y);

                a += mode.amplitudeA * shape;
                b += mode.amplitudeB * shape;
                c += mode.amplitudeC * shape;
            }

            if (!std::isfinite(a) || !std::isfinite(b) ||
                !std::isfinite(c)) {
                throw std::invalid_argument("Non-finite initial field");
            }

            state.a(i, j) = a;
            state.b(i, j) = b;
            state.c(i, j) = c;
        }
    }
}
