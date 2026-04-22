add_library(GCadGeometryAlgo
  src/SplitImprintAlgo.cpp
)

target_include_directories(GCadGeometryAlgo
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(GCadGeometryAlgo
  PUBLIC
    GGP_GSolid_Abstract
)

target_compile_features(GCadGeometryAlgo PUBLIC cxx_std_17)

