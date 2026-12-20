
#ifndef SIMULATION_H
#define SIMULATION_H

#include "grid2d.h"
#include "initial_values.h"
#include "models/meinhardt_model.h"
#include "simulation_state.h"

#include <cstddef>
#include <memory>
#include <vector>

struct SimulationFrame {
    std::size_t step;
    SimulationState state;
};

class Simulation {
public:
    Simulation(
        Grid2D grid,
        MeinhardtModel model,
        const InitialValues& initial,
        std::size_t displayStep = 10
        );

    ~Simulation();

    Simulation(const Simulation&) = delete;
    Simulation& operator=(const Simulation&) = delete;

    void step();
    void run();
    void reset(const InitialValues& initial);

    const Grid2D& getGrid() const noexcept;
    const SimulationState& getState() const noexcept;

    const std::vector<SimulationFrame>& getFrames() const noexcept;

    std::size_t getStep() const noexcept;
    double getTime() const noexcept;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

#endif // SIMULATION_H
