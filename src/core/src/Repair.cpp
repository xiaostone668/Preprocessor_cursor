#include <ptk/core/Repair.h>

#include <ShapeFix_Shape.hxx>
#include <ShapeFix_Shell.hxx>
#include <ShapeFix_Solid.hxx>

namespace ptk::repair {

ResultT<Shape> heal(const Shape& s, const HealOptions& opt) {
  if (s.IsNull()) return ResultT<Shape>::error("shape is null");
  Handle(ShapeFix_Shape) fix = new ShapeFix_Shape(s);
  fix->SetPrecision(opt.tolerance);
  fix->Perform();
  Shape out = fix->Shape();
  if (out.IsNull()) return ResultT<Shape>::error("heal produced null shape");
  return ResultT<Shape>::ok(out);
}

} // namespace ptk::repair

