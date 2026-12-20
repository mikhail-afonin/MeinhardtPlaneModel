
#include "simulation.h"
#include "numeric/semi_implicit_adi.h"

#include <utility>
#include <stdexcept>
#include <string>

struct Simulation::Impl {
    Impl(
        Grid2D grid,
        MeinhardtModel model,
        const InitialValues& initial,
        std::size_t displayStep
        )
        : grid_(std::move(grid)),
        model_(std::move(model)),
        current_(grid_),
        next_(grid_),
        adi_(grid_),
        saveInterval_(displayStep) {

        if (saveInterval_ == 0) {
            throw std::invalid_argument(
                "Display step must be positive"
                );
        }

        initializeState(grid_, current_, initial);
        frames_.push_back({0, current_});
    }

    Grid2D grid_;
    MeinhardtModel model_;

    SimulationState current_;
    SimulationState next_;

    SemiImplicitADI adi_;

    std::vector<SimulationFrame> frames_;

    std::size_t saveInterval_;
    std::size_t step_ = 0;
};

Simulation::Simulation(
    Grid2D grid,
    MeinhardtModel model,
    const InitialValues& initial,
    std::size_t displayStep
    )
    : impl_(std::make_unique<Impl>(
          std::move(grid),
          std::move(model),
          initial,
          displayStep
          )) {}

Simulation::~Simulation() = default;

void Simulation::step() {
    if (impl_->step_ >= impl_->grid_.getM()) {
        return;
    }

    try {
        impl_->adi_.step(
            impl_->model_,
            impl_->current_,
            impl_->next_
            );
    } catch (const std::exception& error) {
        throw std::runtime_error(
            "Error at time step " + std::to_string(impl_->step_ + 1) +
            ": " + error.what()
            );
    }

    std::swap(impl_->current_, impl_->next_);
    ++impl_->step_;

    // Сохраняем промежуточные слои с заданным
    // интервалом и обязательно последний слой.
    if (impl_->step_ % impl_->saveInterval_ == 0 ||
        impl_->step_ == impl_->grid_.getM()) {

        impl_->frames_.push_back({
            impl_->step_,
            impl_->current_
        });
    }
}

void Simulation::run() {
    while (impl_->step_ < impl_->grid_.getM()) {
        step();
    }
}

void Simulation::reset(const InitialValues& initial) {
    initializeState(
        impl_->grid_,
        impl_->current_,
        initial
        );

    impl_->step_ = 0;

    impl_->frames_.clear();
    impl_->frames_.push_back({
        0,
        impl_->current_
    });
}

const Grid2D& Simulation::getGrid() const noexcept {
    return impl_->grid_;
}

const SimulationState& Simulation::getState() const noexcept {
    return impl_->current_;
}

const std::vector<SimulationFrame>&
Simulation::getFrames() const noexcept {
    return impl_->frames_;
}

std::size_t Simulation::getStep() const noexcept {
    return impl_->step_;
}

double Simulation::getTime() const noexcept {
    if (impl_->step_ == impl_->grid_.getM()) {
        return impl_->grid_.getT();
    }

    return static_cast<double>(impl_->step_) *
           impl_->grid_.getTau();
}
