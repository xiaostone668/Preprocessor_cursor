#include <ptk/core/SplitSurface.h>

namespace ptk::splitsurf {

ResultT<Shape> imprintTwoPoints(
  const Shape& s,
  double /*x0*/,
  double /*y0*/,
  double /*z0*/,
  double /*x1*/,
  double /*y1*/,
  double /*z1*/,
  const TwoPointSplitOptions& /*opt*/
) {
  if (s.IsNull()) return ResultT<Shape>::error("shape is null");
  // MVP placeholder: will be implemented using OCC projection/imprint algorithms.
  // For now, keep compilation green and expose a clear error.
  return ResultT<Shape>::error("imprintTwoPoints not implemented");
}

} // namespace ptk::splitsurf

