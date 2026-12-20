#include "grid2d.h"
#include "initial_values.h"
#include "models/meinhardt_model.h"
#include "numeric/tridiagonal_solver.h"
#include "simulation.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <string>
#include <stdexcept>
#include <vector>

void requireNear(
    double actual,
    double expected,
    double tolerance = 1e-10
    ) {
    if (!std::isfinite(actual) ||
        std::abs(actual - expected) > tolerance) {
        throw std::runtime_error("Numeric test failed");
    }
}

void testTridiagonal() {
    std::vector<double> lower{0, -1, -1};
    std::vector<double> diagonal{2, 2, 2};
    std::vector<double> upper{-1, -1, 0};
    std::vector<double> rhs{0, 0, 4};

    solveTridiagonal(lower, diagonal, upper, rhs);

    requireNear(rhs[0], 1);
    requireNear(rhs[1], 2);
    requireNear(rhs[2], 3);

    lower = {0};
    diagonal = {2};
    upper = {0};
    rhs = {8};

    solveTridiagonal(lower, diagonal, upper, rhs);

    requireNear(rhs[0], 4);
}

void testConstantDiffusion() {
    Grid2D grid(7, 9, 5, 1, 2, 0.1);

    MeinhardtModel model({
        0.1, 0.2, 0.05,
        0, 0, 0,
        0, 0,
        0, 0
    });

    InitialValues initial;
    initial.aBase = 2;
    initial.bBase = 3;
    initial.cBase = 4;

    Simulation simulation(grid, model, initial);
    simulation.run();

    requireNear(simulation.getTime(), 0.1);

    for (std::size_t j = 0; j <= grid.getNy(); ++j) {
        for (std::size_t i = 0; i <= grid.getNx(); ++i) {
            requireNear(simulation.getState().a(i, j), 2);
            requireNear(simulation.getState().b(i, j), 3);
            requireNear(simulation.getState().c(i, j), 4);
        }
    }
}

void testCosineModeDiffusion() {
    Grid2D grid(8, 10, 1, 1, 1, 0.01);

    MeinhardtModel model({
        0.3, 0.0, 0.0,
        0, 0, 0,
        0, 0,
        0, 0
    });

    InitialValues initial;
    initial.modes.push_back({
        1, 1, 0.1, 0, 0
    });

    Simulation simulation(grid, model, initial);
    simulation.step();

    const double pi = std::acos(-1.0);
    const double tau = grid.getTau();

    const double rx =
        tau * 0.3 / (grid.getHx() * grid.getHx());

    const double ry =
        tau * 0.3 / (grid.getHy() * grid.getHy());

    const double nx = static_cast<double>(grid.getNx());
    const double ny = static_cast<double>(grid.getNy());

    const double gain = 1.0 /
                        ((1 + 4 * rx * std::pow(std::sin(pi / (2 * nx)), 2)) *
                         (1 + 4 * ry * std::pow(std::sin(pi / (2 * ny)), 2)));

    for (std::size_t j = 0; j <= grid.getNy(); ++j) {
        for (std::size_t i = 0; i <= grid.getNx(); ++i) {
            const double shape =
                std::cos(pi * static_cast<double>(i) / nx) *
                std::cos(pi * static_cast<double>(j) / ny);

            requireNear(
                simulation.getState().a(i, j),
                1.0 + 0.1 * gain * shape
                );
        }
    }
}

void testReactionsWithoutDiffusion() {
    Grid2D grid(3, 2, 1, 1, 1, 0.1);

    MeinhardtParams params{
        0, 0, 0,
        1, 2, 3,
        0.5, 0.1,
        0.1, 0.2
    };

    MeinhardtModel model(params);

    InitialValues initial;
    initial.aBase = 1;
    initial.bBase = 2;
    initial.cBase = 3;

    Simulation simulation(grid, model, initial);
    simulation.step();

    const double expectedA =
        (1 + 0.1 * (3.0 / (1.0 + 0.5 * 4.0) + 0.1)) /
        (1 + 0.1 * 1);

    const double expectedB =
        (2 + 0.1 * (2.0 / (1.0 + 0.1 * 1.0 * 3.0) + 0.2)) /
        (1 + 0.1 * 2);

    const double expectedC =
        (3 + 0.1 * 3.0 * 2.0) /
        (1 + 0.1 * 3.0 * 1.0);

    for (std::size_t j = 0; j <= grid.getNy(); ++j) {
        for (std::size_t i = 0; i <= grid.getNx(); ++i) {
            requireNear(simulation.getState().a(i, j), expectedA);
            requireNear(simulation.getState().b(i, j), expectedB);
            requireNear(simulation.getState().c(i, j), expectedC);
        }
    }
}


void testFrameSavingAndReset() {
    Grid2D grid(4, 3, 7, 1, 1, 0.7);
    MeinhardtModel model({
        0.01, 0.02, 0.03,
        0.4, 0.3, 0.2,
        1, 1, 0.05, 0.05
    });
    InitialValues initial;
    initial.modes.push_back({1, 1, 0.05, 0, 0});

    Simulation simulation(grid, model, initial, 3);
    simulation.run();
    const auto& frames = simulation.getFrames();
    const std::vector<std::size_t> expected{0, 3, 6, 7};
    if (frames.size() != expected.size()) {
        throw std::runtime_error("Unexpected saved frame count");
    }
    for (std::size_t i = 0; i < expected.size(); ++i) {
        if (frames[i].step != expected[i]) {
            throw std::runtime_error("Unexpected saved frame index");
        }
    }
    requireNear(frames.front().state.a(0, 0), 1.05);
    requireNear(frames.back().state.a(0, 0),
                simulation.getState().a(0, 0));
    if (std::abs(frames.front().state.a(0, 0) -
                 frames.back().state.a(0, 0)) < 1e-5) {
        throw std::runtime_error("Old frame was overwritten");
    }
    requireNear(simulation.getTime(), grid.getT());

    simulation.reset(initial);
    if (simulation.getFrames().size() != 1 ||
        simulation.getFrames().front().step != 0 ||
        simulation.getStep() != 0) {
        throw std::runtime_error("Reset did not clear history");
    }
    requireNear(simulation.getState().a(0, 0), 1.05);
}

void testInvalidInputAndSingularReaction() {
    Grid2D grid(2, 2, 1, 1, 1, 0.1);
    MeinhardtModel model({
        0, 0, 0,
        1, 1, 1,
        1, 1, 0, 0
    });

    InitialValues invalid;
    invalid.aBase = std::numeric_limits<double>::quiet_NaN();
    bool caught = false;
    try {
        Simulation simulation(grid, model, invalid);
    } catch (const std::invalid_argument&) {
        caught = true;
    }
    if (!caught) {
        throw std::runtime_error("Non-finite initial value accepted");
    }

    InitialValues singular;
    singular.aBase = 1;
    singular.bBase = 1;
    singular.cBase = -1; // 1 + Kb*a*a*c = 0
    caught = false;
    try {
        Simulation simulation(grid, model, singular);
        simulation.step();
    } catch (const std::runtime_error& error) {
        caught = std::string(error.what()).find("time step 1") !=
                 std::string::npos;
    }
    if (!caught) {
        throw std::runtime_error("Invalid reaction denominator accepted");
    }
}

int main() {
    testTridiagonal();
    testConstantDiffusion();
    testCosineModeDiffusion();
    testReactionsWithoutDiffusion();
    testFrameSavingAndReset();
    testInvalidInputAndSingularReaction();

    std::cout << "All core tests passed\n";
}
