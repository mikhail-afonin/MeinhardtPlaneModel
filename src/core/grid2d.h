#ifndef GRID2D_H
#define GRID2D_H

#include <cstddef>

class Grid2D {
public:
    Grid2D(size_t nx, size_t ny, size_t m, double lx, double ly, double t);

    size_t getNx() const noexcept;
    size_t getNy() const noexcept;
    size_t getM() const noexcept;

    double getLx() const noexcept;
    double getLy() const noexcept;
    double getT() const noexcept;

    double getHx() const noexcept;
    double getHy() const noexcept;
    double getTau() const noexcept;

private:
    size_t nx_;
    size_t ny_;
    size_t m_;

    double lx_;
    double ly_;
    double t_;
};

#endif // GRID2D_H
