#ifndef SEMI_IMPLICIT_ADI_H
#define SEMI_IMPLICIT_ADI_H

#include "grid2d.h"
#include "models/meinhardt_model.h"
#include "simulation_state.h"

#include <vector>

class SemiImplicitADI {
public:
    explicit SemiImplicitADI(const Grid2D& grid);

    void step(const MeinhardtModel& model, const SimulationState& current, SimulationState& next);

private:
    enum class Component {
        A, B, C
    };

    void stepComponent(Component component,
                       double diffusion,
                       const MeinhardtParams& params,
                       const SimulationState& current,
                       const Field2D<double>& oldfield,
                       Field2D<double>& newField);

    void resizeWorkspace(std::size_t size);

    Grid2D grid_;
    Field2D<double> intermediate_;

    std::vector<double> lower_;
    std::vector<double> diagonal_;
    std::vector<double> upper_;
    std::vector<double> rhs_;
};

#endif // SEMI_IMPLICIT_ADI_H
