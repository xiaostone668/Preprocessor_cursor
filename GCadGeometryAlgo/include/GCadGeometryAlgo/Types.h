#pragma once

#include <cstdint>

namespace gcad::algo {

using FaceId = std::uint64_t;
using EdgeId = std::uint64_t;

struct Vec3d {
  double x{};
  double y{};
  double z{};
};

struct Point3d {
  double x{};
  double y{};
  double z{};
};

} // namespace gcad::algo

