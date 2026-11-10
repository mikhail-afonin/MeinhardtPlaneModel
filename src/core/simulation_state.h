#ifndef SIMULATION_STATE_H
#define SIMULATION_STATE_H

#include "grid2d.h"
#include "field2d.h"

struct SimulationState {
    explicit SimulationState(const Grid2D& grid)
        : a(grid.getNx() + 1, grid.getNy() + 1),
          b(grid.getNx() + 1, grid.getNy() + 1),
          c(grid.getNx() + 1, grid.getNy() + 1) {
    }

    Field2D<double> a;
    Field2D<double> b;
    Field2D<double> c;
};

#endif // SIMULATION_STATE_H
