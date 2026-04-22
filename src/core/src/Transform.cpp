#include <ptk/core/Transform.h>

#include <gp_Ax1.hxx>
#include <gp_Ax2.hxx>
#include <gp_Dir.hxx>
#include <gp_Pln.hxx>
#include <gp_Trsf.hxx>
#include <gp_Vec.hxx>
#include <BRepBuilderAPI_Transform.hxx>

#include <cmath>

namespace ptk::xform {

static ResultT<Shape> applyTrsf(const Shape& s, const gp_Trsf& tr) {
  if (s.IsNull()) return ResultT<Shape>::error("shape is null");
  BRepBuilderAPI_Transform t(s, tr, true);
  if (!t.IsDone()) return ResultT<Shape>::error("transform failed");
  return ResultT<Shape>::ok(t.Shape());
}

ResultT<Shape> translate(const Shape& s, double dx, double dy, double dz) {
  gp_Trsf tr;
  tr.SetTranslation(gp_Vec(dx, dy, dz));
  return applyTrsf(s, tr);
}

ResultT<Shape> scale(const Shape& s, double sx, double sy, double sz) {
  // OCC supports uniform scaling via SetScale. MVP: use average for uniform.
  const double u = (sx + sy + sz) / 3.0;
  gp_Trsf tr;
  tr.SetScale(gp_Pnt(0, 0, 0), u);
  return applyTrsf(s, tr);
}

ResultT<Shape> rotateAxisAngleDeg(const Shape& s, double ax, double ay, double az, double degrees) {
  const gp_Dir dir(ax, ay, az);
  gp_Trsf tr;
  tr.SetRotation(gp_Ax1(gp_Pnt(0, 0, 0), dir), degrees * std::acos(-1.0) / 180.0);
  return applyTrsf(s, tr);
}

ResultT<Shape> mirrorPlane(const Shape& s, double nx, double ny, double nz, double d) {
  const gp_Dir n(nx, ny, nz);
  const gp_Pln pln(gp_Pnt(n.X() * d, n.Y() * d, n.Z() * d), n);
  gp_Trsf tr;
  // gp_Trsf::SetMirror does not accept gp_Pln directly in OCC 7.7;
  // use gp_Ax2 built from plane location + normal.
  gp_Dir xdir(1, 0, 0);
  if (std::abs(xdir.Dot(n)) > 0.99) {
    xdir = gp_Dir(0, 1, 0);
  }
  const gp_Dir ydir = n.Crossed(xdir);
  const gp_Ax2 ax2(pln.Location(), n, ydir.Crossed(n));
  tr.SetMirror(ax2);
  return applyTrsf(s, tr);
}

} // namespace ptk::xform

