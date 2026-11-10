#ifndef INITIAL_VALUES_H
#define INITIAL_VALUES_H

#include "grid2d.h"
#include "simulation_state.h"

struct InitialValues {
    double a_0;
    double a_1;
    double a_2;
    double a_3;

    double b_0;
    double b_1;
    double b_2;
    double b_3;

    double c_0;
    double c_1;
    double c_2;
    double c_3;

    double k_1;
    double k_2;
    double k_3;

    double l_1;
    double l_2;
    double l_3;
};

void InitialState(const Grid2D& grid, SimulationState& state, const InitialValues& val);

#endif // INITIAL_VALUES_H
