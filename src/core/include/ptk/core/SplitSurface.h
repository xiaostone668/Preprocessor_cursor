#pragma once

#include <ptk/core/Result.h>
#include <ptk/core/Types.h>

namespace ptk::splitsurf {

struct TwoPointSplitOptions {
  double tolerance{1e-6};
};

// MVP: create an imprint edge on nearest face using two 3D points.
// If it produces a splitting edge, it will be inserted; otherwise it returns the imprint curve as an edge in a compound.
ResultT<Shape> imprintTwoPoints(const Shape& s, double x0, double y0, double z0, double x1, double y1, double z1, const TwoPointSplitOptions& opt = {});

} // namespace ptk::splitsurf

