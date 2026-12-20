#include "csv_export.h"

#include <fstream>
#include <iomanip>
#include <stdexcept>

void exportStateCsv(
    const Grid2D& grid,
    const SimulationState& state,
    const std::string& filename
    ) {
    const std::size_t nx = grid.getNx();
    const std::size_t ny = grid.getNy();

    const auto validSize = [nx, ny](const Field2D<double>& field) {
        return field.getColumns() == nx + 1 &&
               field.getRows() == ny + 1;
    };

    if (!validSize(state.a) ||
        !validSize(state.b) ||
        !validSize(state.c)) {
        throw std::invalid_argument(
            "State and grid sizes differ"
            );
    }

    std::ofstream out(filename);

    if (!out) {
        throw std::runtime_error(
            "Cannot open CSV file"
            );
    }

    out << std::setprecision(17);
    out << "x,y,a,b,c\n";

    for (std::size_t j = 0; j <= ny; ++j) {
        for (std::size_t i = 0; i <= nx; ++i) {

            out << static_cast<double>(i) * grid.getHx() << ','
                << static_cast<double>(j) * grid.getHy() << ','
                << state.a(i, j) << ','
                << state.b(i, j) << ','
                << state.c(i, j) << '\n';
        }
    }

    if (!out) {
        throw std::runtime_error(
            "Failed to write CSV file"
            );
    }
}
