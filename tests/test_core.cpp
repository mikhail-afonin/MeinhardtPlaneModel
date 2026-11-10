#include "field2d.h"
#include "grid2d.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <stdexcept>

void require(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void test_grid2d() {
    Grid2D grid(4, 2, 5, 1., 0.5, 2.5);

    require(grid.getNx() == 4, "Incorrect nx");
    require(grid.getNy() == 2, "Incorrect ny");

    require(grid.getLx() == 1., "Incorrect lx");
    require(grid.getLy() == 0.5, "Incorrect ly");

    require(std::abs(grid.getHx() - 0.25) <1e-12, "Incorrect hx");
    require(std::abs(grid.getHy() - 0.25) <1e-12, "Incorrect hy");
}

void test_field2d() {
    Field2D field(5, 3, 1.);

    require(field.getColumns() == 5, "Incorrect columns");
    require(field.getRows() == 3, "Incorrect rows");

    field(1, 1) = 7.;

    require(field(1, 1) == 7., "Incorrect value");
    require(field(1, 0) == 1., "Incorrect def value");
    require(field(0, 1) == 1., "Incorrect def value");
}

int main() {
    try {
        test_grid2d();
        test_field2d();

        std::cout << "Well done!\n";
        return 0;
    } catch (const std::exception& error){
        std::cerr << "Smth wrong: " << error.what() << "\n";
        return 1;
    }
}
