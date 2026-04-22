add_library(GCadParaDBPreprocess
  Feature/src/PreprocessFeatureFactory.cpp
  Feature/src/SplitSurfaceHelper.cpp
)

target_include_directories(GCadParaDBPreprocess
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Feature/include
)

target_link_libraries(GCadParaDBPreprocess
  PUBLIC
    GCadGeometryAlgo
    GGP_GSolid_Abstract
)

target_compile_features(GCadParaDBPreprocess PUBLIC cxx_std_17)

