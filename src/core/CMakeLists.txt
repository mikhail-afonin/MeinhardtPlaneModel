add_library(meinhardt_core STATIC
    grid2d.h
    grid2d.cpp
    field2d.h
    models/meinhardt_model.h models/meinhardt_model.cpp
    simulation_state.h
    initial_values.h
    initial_values.cpp
    tridiagonal_solver.h
    tridiagonal_solver.cpp
)

target_include_directories(meinhardt_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
