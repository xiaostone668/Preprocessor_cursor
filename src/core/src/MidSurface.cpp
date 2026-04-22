#include <ptk/core/MidSurface.h>

#include <Bnd_Box.hxx>
#include <BRepBndLib.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <gp_Pln.hxx>

namespace ptk::midsurface {

ResultT<Shape> planarMidSurfaceApprox(const Shape& s, const MidSurfaceOptions& /*opt*/) {
  if (s.IsNull()) return ResultT<Shape>::error("shape is null");

  // MVP: approximate midsurface as the mid-plane of the bounding box (XY plane).
  // This is NOT a robust midsurface algorithm, but provides a runnable placeholder.
  Bnd_Box box;
  BRepBndLib::Add(s, box);
  if (box.IsVoid()) return ResultT<Shape>::error("bbox is void");

  double xmin, ymin, zmin, xmax, ymax, zmax;
  box.Get(xmin, ymin, zmin, xmax, ymax, zmax);

  const double zmid = 0.5 * (zmin + zmax);
  gp_Pln pln(gp_Pnt(0, 0, zmid), gp_Dir(0, 0, 1));

  // Create a rectangular face spanning the bbox in XY.
  const gp_Pnt p1(xmin, ymin, zmid);
  const gp_Pnt p2(xmax, ymax, zmid);
  BRepBuilderAPI_MakeFace mk(pln, p1.X(), p2.X(), p1.Y(), p2.Y());
  if (!mk.IsDone()) return ResultT<Shape>::error("midsurface face creation failed");
  return ResultT<Shape>::ok(mk.Shape());
}

} // namespace ptk::midsurface
