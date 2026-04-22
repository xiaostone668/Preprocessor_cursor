add_library(ptk_core
  core/include/ptk/core/Result.h
  core/include/ptk/core/Types.h
  core/include/ptk/core/Occ.h
  core/include/ptk/core/StepIO.h
  core/include/ptk/core/Measure.h
  core/include/ptk/core/Transform.h
  core/include/ptk/core/Primitives.h
  core/include/ptk/core/Boolean.h
  core/include/ptk/core/Repair.h
  core/include/ptk/core/Stitch.h
  core/include/ptk/core/Remove.h
  core/include/ptk/core/FillHole.h
  core/include/ptk/core/SplitSurface.h
  core/include/ptk/core/MidSurface.h
  core/include/ptk/core/FlowDomain.h

  core/src/Occ.cpp
  core/src/StepIO.cpp
  core/src/Measure.cpp
  core/src/Transform.cpp
  core/src/Primitives.cpp
  core/src/Boolean.cpp
  core/src/Repair.cpp
  core/src/Stitch.cpp
  core/src/Remove.cpp
  core/src/FillHole.cpp
  core/src/SplitSurface.cpp
  core/src/MidSurface.cpp
  core/src/FlowDomain.cpp
)

find_package(OpenCASCADE CONFIG REQUIRED)

target_include_directories(ptk_core
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/core/include
    ${OpenCASCADE_INCLUDE_DIR}
)

# OpenCASCADE 7.7.0 CMake package provides variables and per-module targets.
# Some distributions do not define namespaced imported targets (OpenCASCADE::TKernel),
# so we link using OpenCASCADE_LIBRARIES and library directory.
target_link_directories(ptk_core PUBLIC ${OpenCASCADE_LIBRARY_DIR})

target_link_libraries(ptk_core
  PUBLIC
    ${OpenCASCADE_LIBRARIES}
)

add_executable(ptk_cli
  cli/main.cpp
)

target_link_libraries(ptk_cli PRIVATE ptk_core)

