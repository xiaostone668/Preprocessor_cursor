#include <ptk/core/Stitch.h>

#include <BRepBuilderAPI_Sewing.hxx>

namespace ptk::stitch {

ResultT<Shape> sew(const Shape& s, const StitchOptions& opt) {
  if (s.IsNull()) return ResultT<Shape>::error("shape is null");

  BRepBuilderAPI_Sewing sew(opt.tolerance);
  sew.Add(s);
  sew.Perform();

  Shape out = sew.SewedShape();
  if (out.IsNull()) return ResultT<Shape>::error("sew produced null shape");
  return ResultT<Shape>::ok(out);
}

} // namespace ptk::stitch

