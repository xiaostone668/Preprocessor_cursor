#pragma once

#include <ptk/core/Result.h>
#include <ptk/core/Types.h>

namespace ptk::midsurface {

struct MidSurfaceOptions {
  double parallelAngleDeg{2.0};
  double maxThicknessVariation{0.2}; // relative
};

// MVP: for a "regular thin wall" planar part, approximate midsurface by finding two largest parallel planar faces.
ResultT<Shape> planarMidSurfaceApprox(const Shape& s, const MidSurfaceOptions& opt = {});

} // namespace ptk::midsurface

