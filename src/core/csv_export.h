#ifndef CSV_EXPORT_H
#define CSV_EXPORT_H

#include "grid2d.h"
#include "simulation_state.h"

#include <string>

void exportStateCsv(const Grid2D& grid, const SimulationState& state, const std::string& filename);

#endif // CSV_EXPORT_H
