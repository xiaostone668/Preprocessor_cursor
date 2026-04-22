#include <ptk/core/FillHole.h>

namespace ptk::fillhole {

ResultT<Shape> fillFirstOpenWirePlanar(const Shape& s) {
  if (s.IsNull()) return ResultT<Shape>::error("shape is null");
  // MVP placeholder: robust hole detection + planar face fill will be added later.
  return ResultT<Shape>::error("fillFirstOpenWirePlanar not implemented");
}

} // namespace ptk::fillhole

