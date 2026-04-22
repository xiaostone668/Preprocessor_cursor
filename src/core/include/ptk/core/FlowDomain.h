#pragma once

#include <ptk/core/Result.h>
#include <ptk/core/Types.h>

namespace ptk::flow {

struct FarfieldBoxOptions {
  double scale{3.0};   // bbox scale
  double padding{0.0}; // absolute padding
};

// MVP: outer flow domain = farfield box minus solid.
ResultT<Shape> extractOuterDomainBox(const Shape& solid, const FarfieldBoxOptions& opt = {});

} // namespace ptk::flow

