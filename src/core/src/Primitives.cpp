#include <ptk/core/Primitives.h>

#include <BRepPrimAPI_MakeBox.hxx>
#include <BRepPrimAPI_MakeCylinder.hxx>
#include <BRepPrimAPI_MakeSphere.hxx>

namespace ptk::prim {

ResultT<Shape> box(double dx, double dy, double dz) {
  if (dx <= 0 || dy <= 0 || dz <= 0) return ResultT<Shape>::error("box dims must be > 0");
  return ResultT<Shape>::ok(BRepPrimAPI_MakeBox(dx, dy, dz).Shape());
}

ResultT<Shape> cylinder(double r, double h) {
  if (r <= 0 || h <= 0) return ResultT<Shape>::error("cylinder dims must be > 0");
  return ResultT<Shape>::ok(BRepPrimAPI_MakeCylinder(r, h).Shape());
}

ResultT<Shape> sphere(double r) {
  if (r <= 0) return ResultT<Shape>::error("sphere r must be > 0");
  return ResultT<Shape>::ok(BRepPrimAPI_MakeSphere(r).Shape());
}

} // namespace ptk::prim

