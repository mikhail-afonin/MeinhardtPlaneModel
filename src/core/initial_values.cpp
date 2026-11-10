#include "initial_values.h"

#include <cmath>
#include <numbers>

void InitialState(const Grid2D& grid, SimulationState& state, const InitialValues& val) {
    for (size_t i = 0; i != state.a.getColumns(); ++i) {


        for (size_t j = 0; j != state.a.getRows(); ++j) {
            const double x = static_cast<double>(i) / grid.getNx();
            const double y = static_cast<double>(j) / grid.getNy();

            state.a(i, j) = val.a_0 +
                            val.a_1 * std::cos(val.k_1 * std::numbers::pi * x) * std::cos(val.l_1 * std::numbers::pi * y) +
                            val.a_2 * std::cos(val.k_2 * std::numbers::pi * x) * std::cos(val.l_2 * std::numbers::pi * y) +
                            val.a_3 * std::cos(val.k_3 * std::numbers::pi * x) * std::cos(val.l_3 * std::numbers::pi * y);

            state.b(i, j) = val.b_0 +
                            val.b_1 * std::cos(val.k_1 * std::numbers::pi * x) * std::cos(val.l_1 * std::numbers::pi * y) +
                            val.b_2 * std::cos(val.k_2 * std::numbers::pi * x) * std::cos(val.l_2 * std::numbers::pi * y) +
                            val.b_3 * std::cos(val.k_3 * std::numbers::pi * x) * std::cos(val.l_3 * std::numbers::pi * y);

            state.c(i, j) = val.c_0 +
                            val.c_1 * std::cos(val.k_1 * std::numbers::pi * x) * std::cos(val.l_1 * std::numbers::pi * y) +
                            val.c_2 * std::cos(val.k_2 * std::numbers::pi * x) * std::cos(val.l_2 * std::numbers::pi * y) +
                            val.c_3 * std::cos(val.k_3 * std::numbers::pi * x) * std::cos(val.l_3 * std::numbers::pi * y);
        }
    }
}
