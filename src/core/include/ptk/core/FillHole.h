#pragma once

#include <ptk/core/Result.h>
#include <ptk/core/Types.h>

namespace ptk::fillhole {

// MVP: simple planar fill for a detected boundary wire or by face index.
ResultT<Shape> fillFirstOpenWirePlanar(const Shape& s);

} // namespace ptk::fillhole

