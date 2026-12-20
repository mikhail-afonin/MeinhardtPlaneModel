#ifndef INITIAL_VALUES_H
#define INITIAL_VALUES_H

#include "grid2d.h"
#include "simulation_state.h"

#include <cstddef>
#include <vector>

struct CosineMode {
    std::size_t k = 0;
    std::size_t l = 0;

    double amplitudeA = 0.;
    double amplitudeB = 0.;
    double amplitudeC = 0.;
};

struct InitialValues {
    double aBase = 1.;
    double bBase = 1.;
    double cBase = 1.;

    std::vector<CosineMode> modes;
};

void initializeState(const Grid2D& grid, SimulationState& state, const InitialValues& initial);

#endif // INITIAL_VALUES_H
