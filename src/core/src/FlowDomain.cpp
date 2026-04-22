#include <ptk/core/FlowDomain.h>

#include <Bnd_Box.hxx>
#include <BRepBndLib.hxx>
#include <BRepPrimAPI_MakeBox.hxx>
#include <BRepAlgoAPI_Cut.hxx>

namespace ptk::flow {

ResultT<Shape> extractOuterDomainBox(const Shape& solid, const FarfieldBoxOptions& opt) {
  if (solid.IsNull()) return ResultT<Shape>::error("solid is null");

  Bnd_Box box;
  BRepBndLib::Add(solid, box);
  if (box.IsVoid()) return ResultT<Shape>::error("bbox is void");

  double xmin, ymin, zmin, xmax, ymax, zmax;
  box.Get(xmin, ymin, zmin, xmax, ymax, zmax);

  const double cx = 0.5 * (xmin + xmax);
  const double cy = 0.5 * (ymin + ymax);
  const double cz = 0.5 * (zmin + zmax);

  const double dx = (xmax - xmin) * opt.scale + 2.0 * opt.padding;
  const double dy = (ymax - ymin) * opt.scale + 2.0 * opt.padding;
  const double dz = (zmax - zmin) * opt.scale + 2.0 * opt.padding;

  const gp_Pnt pmin(cx - dx * 0.5, cy - dy * 0.5, cz - dz * 0.5);
  const gp_Pnt pmax(cx + dx * 0.5, cy + dy * 0.5, cz + dz * 0.5);

  Shape farfield = BRepPrimAPI_MakeBox(pmin, pmax).Shape();
  BRepAlgoAPI_Cut cut(farfield, solid);
  cut.Build();
  if (!cut.IsDone()) return ResultT<Shape>::error("outer domain cut failed");
  return ResultT<Shape>::ok(cut.Shape());
}

} // namespace ptk::flow

