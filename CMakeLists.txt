cmake_minimum_required(VERSION 3.23)

project(PreprocessToolPrototype LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTING "Build tests" OFF)

# Use a local OpenCASCADE installation (e.g. D:/OpenCASCADE-7.7.0)
set(OpenCASCADE_ROOT "" CACHE PATH "OpenCASCADE install root (contains cmake/ or lib/cmake/)")
if (OpenCASCADE_ROOT)
  list(PREPEND CMAKE_PREFIX_PATH "${OpenCASCADE_ROOT}")
  list(PREPEND CMAKE_PREFIX_PATH "${OpenCASCADE_ROOT}/cmake")
  list(PREPEND CMAKE_PREFIX_PATH "${OpenCASCADE_ROOT}/lib/cmake")
endif()

add_subdirectory(src)

