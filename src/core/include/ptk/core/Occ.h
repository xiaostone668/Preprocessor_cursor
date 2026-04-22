#pragma once

#include <ptk/core/Result.h>
#include <ptk/core/Types.h>

namespace ptk::occ {

ResultT<Shape> ensureSolidOrCompound(const Shape& s);

} // namespace ptk::occ

