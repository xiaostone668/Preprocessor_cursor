#pragma once

#include <ptk/core/Result.h>
#include <ptk/core/Types.h>

namespace ptk::repair {

struct HealOptions {
  double tolerance{1e-6};
};

ResultT<Shape> heal(const Shape& s, const HealOptions& opt = {});

} // namespace ptk::repair

