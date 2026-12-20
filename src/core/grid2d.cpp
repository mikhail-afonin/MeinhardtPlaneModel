#include "grid2d.h"

#include <cmath>
#include <limits>
#include <stdexcept>

Grid2D::Grid2D(std::size_t nx, std::size_t ny, std::size_t m,
               double lx, double ly, double t)
    : nx_ {nx}, ny_ {ny}, m_ {m}, lx_ {lx}, ly_ {ly}, t_ {t} {
    if (nx == 0 || ny == 0 || m == 0 ||
        nx == std::numeric_limits<size_t>::max() ||
        ny == std::numeric_limits<size_t>::max() ||
        m == std::numeric_limits<size_t>::max()) {
        throw std::invalid_argument("Invalid argument");
    }

    if (!std::isfinite(lx) || !std::isfinite(ly) || !std::isfinite(t) ||
        lx <= 0 || ly <= 0 || t <= 0) {
        throw std::invalid_argument("Invalid argument");
    }
}

std::size_t Grid2D::getNx() const noexcept {
    return nx_;
}

std::size_t Grid2D::getNy() const noexcept {
    return ny_;
}

std::size_t Grid2D::getM() const noexcept {
    return m_;
}

double Grid2D::getLx() const noexcept {
    return lx_;
}

double Grid2D::getLy() const noexcept {
    return ly_;
}

double Grid2D::getT() const noexcept {
    return t_;
}

double Grid2D::getHx() const noexcept {
    return lx_ / static_cast<double>(nx_);
}

double Grid2D::getHy() const noexcept {
    return ly_ / static_cast<double>(ny_);
}

double Grid2D::getTau() const noexcept {
    return t_ / static_cast<double>(m_);
}
