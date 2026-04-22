#pragma once

#include <ptk/core/Result.h>
#include <ptk/core/Types.h>

namespace ptk::stitch {

struct StitchOptions {
  double tolerance{1e-4};
  bool tryMakeSolid{true};
};

ResultT<Shape> sew(const Shape& s, const StitchOptions& opt = {});

} // namespace ptk::stitch

