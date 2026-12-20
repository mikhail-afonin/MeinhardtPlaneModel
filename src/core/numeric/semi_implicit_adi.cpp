#include "semi_implicit_adi.h"
#include "tridiagonal_solver.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

SemiImplicitADI::SemiImplicitADI(const Grid2D& grid) : grid_{grid}, intermediate_{grid.getNx() + 1, grid.getNy() + 1} {
    const std::size_t maxSize = std::max(grid.getNx(), grid.getNy()) + 1;

    lower_.reserve(maxSize);
    diagonal_.reserve(maxSize);
    upper_.reserve(maxSize);
    rhs_.reserve(maxSize);
}

void SemiImplicitADI::resizeWorkspace(std::size_t size) {
    lower_.resize(size);
    diagonal_.resize(size);
    upper_.resize(size);
    rhs_.resize(size);
}

void SemiImplicitADI::step(
    const MeinhardtModel& model,
    const SimulationState& current,
    SimulationState& next
    ) {
    if (&current == &next) {
        throw std::invalid_argument(
            "Current and next state must differ"
            );
    }

    const auto nx = grid_.getNx() + 1;
    const auto ny = grid_.getNy() + 1;

    const auto validSize = [nx, ny](const Field2D<double>& field) {
        return field.getColumns() == nx &&
               field.getRows() == ny;
    };

    if (!validSize(current.a) ||
        !validSize(current.b) ||
        !validSize(current.c) ||
        !validSize(next.a) ||
        !validSize(next.b) ||
        !validSize(next.c)) {
        throw std::invalid_argument(
            "State and ADI grid sizes differ"
            );
    }

    const auto& p = model.getParams();

    stepComponent(
        Component::A, p.da, p,
        current, current.a, next.a
        );

    stepComponent(
        Component::B, p.db, p,
        current, current.b, next.b
        );

    stepComponent(
        Component::C, p.dc, p,
        current, current.c, next.c
        );
}

void SemiImplicitADI::stepComponent(
    Component component,
    double diffusion,
    const MeinhardtParams& p,
    const SimulationState& current,
    const Field2D<double>& oldField,
    Field2D<double>& newField
    ) {
    const std::size_t nx = grid_.getNx();
    const std::size_t ny = grid_.getNy();

    const double tau = grid_.getTau();

    const double rx =
        tau * diffusion /
        (grid_.getHx() * grid_.getHx());

    const double ry =
        tau * diffusion /
        (grid_.getHy() * grid_.getHy());

    if (!std::isfinite(rx) || !std::isfinite(ry)) {
        throw std::runtime_error("Non-finite diffusion coefficient in ADI");
    }

    // ----------------------------------
    // Первый этап: прогонки по X
    // ----------------------------------

    resizeWorkspace(nx + 1);

    for (std::size_t j = 0; j <= ny; ++j) {
        for (std::size_t i = 0; i <= nx; ++i) {
            const double a = current.a(i, j);
            const double b = current.b(i, j);
            const double c = current.c(i, j);

            double source = 0.0;
            double decay = 0.0;

            switch (component) {
            case Component::A:
                source =
                    p.rho_a * c / (1.0 + p.ka * b * b)
                    + p.sigma_a;

                decay = p.rho_a;
                break;

            case Component::B: {
                const double denominator = 1.0 + p.kb * a * a * c;
                if (!std::isfinite(denominator) || denominator <= 0.0) {
                    throw std::domain_error(
                        "Invalid denominator in b reaction (1 + Kb*a*a*c)"
                        );
                }
                source = p.rho_b / denominator + p.sigma_b;

                decay = p.rho_b;
                break;
            }

            case Component::C:
                source = p.rho_c * b;
                decay = p.rho_c * a;
                break;
            }

            if (!std::isfinite(source) || !std::isfinite(decay) ||
                !std::isfinite(oldField(i, j))) {
                throw std::runtime_error("Non-finite reaction or old state");
            }

            // Нижняя диагональ
            lower_[i] =
                (i == 0) ? 0.0 :
                    ((i == nx) ? -2.0 * rx : -rx);

            // Главная диагональ
            diagonal_[i] =
                1.0 + tau * decay + 2.0 * rx;

            // Верхняя диагональ
            upper_[i] =
                (i == nx) ? 0.0 :
                    ((i == 0) ? -2.0 * rx : -rx);

            // Правая часть
            rhs_[i] =
                oldField(i, j) + tau * source;
            if (!std::isfinite(rhs_[i]) || !std::isfinite(diagonal_[i])) {
                throw std::runtime_error("Non-finite ADI X system");
            }
        }

        solveTridiagonal(
            lower_, diagonal_, upper_, rhs_
            );

        for (std::size_t i = 0; i <= nx; ++i) {
            intermediate_(i, j) = rhs_[i];
        }
    }

    // ----------------------------------
    // Второй этап: прогонки по Y
    // ----------------------------------

    resizeWorkspace(ny + 1);

    for (std::size_t i = 0; i <= nx; ++i) {
        for (std::size_t j = 0; j <= ny; ++j) {

            lower_[j] =
                (j == 0) ? 0.0 :
                    ((j == ny) ? -2.0 * ry : -ry);

            diagonal_[j] = 1.0 + 2.0 * ry;

            upper_[j] =
                (j == ny) ? 0.0 :
                    ((j == 0) ? -2.0 * ry : -ry);

            rhs_[j] = intermediate_(i, j);
        }

        solveTridiagonal(
            lower_, diagonal_, upper_, rhs_
            );

        for (std::size_t j = 0; j <= ny; ++j) {
            if (!std::isfinite(rhs_[j])) {
                throw std::runtime_error("Non-finite ADI Y solution");
            }
            newField(i, j) = rhs_[j];
        }
    }
}
