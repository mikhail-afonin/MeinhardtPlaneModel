#ifndef GRID2D_H
#define GRID2D_H

#include <cstddef>

class Grid2D {
public:
    Grid2D(std::size_t nx, std::size_t ny, std::size_t m,
           double lx, double ly, double t);

    std::size_t getNx() const noexcept;
    std::size_t getNy() const noexcept;
    std::size_t getM() const noexcept;

    double getLx() const noexcept;
    double getLy() const noexcept;
    double getT() const noexcept;

    double getHx() const noexcept;
    double getHy() const noexcept;
    double getTau() const noexcept;

private:
    std::size_t nx_;
    std::size_t ny_;
    std::size_t m_;

    double lx_;
    double ly_;
    double t_;
};

#endif // GRID2D_H
