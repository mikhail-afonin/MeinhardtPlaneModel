add_library(meinhardt_core STATIC
    grid2d.h
    grid2d.cpp

    field2d.h
    simulation_state.h

    models/meinhardt_model.h
    models/meinhardt_model.cpp

    initial_values.h
    initial_values.cpp

    numeric/tridiagonal_solver.h
    numeric/tridiagonal_solver.cpp

    numeric/semi_implicit_adi.h
    numeric/semi_implicit_adi.cpp

    simulation.h
    simulation.cpp

    csv_export.h
    csv_export.cpp
)

target_include_directories(meinhardt_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
