#include <ptk/core/Occ.h>

#include <TopAbs_ShapeEnum.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Compound.hxx>
#include <BRep_Builder.hxx>

namespace ptk::occ {

ResultT<Shape> ensureSolidOrCompound(const Shape& s) {
  if (s.IsNull()) return ResultT<Shape>::error("shape is null");

  const auto t = s.ShapeType();
  if (t == TopAbs_SOLID || t == TopAbs_COMPOUND) {
    return ResultT<Shape>::ok(s);
  }

  // Wrap into a compound for permissive handling in MVP CLI.
  BRep_Builder b;
  TopoDS_Compound c;
  b.MakeCompound(c);
  b.Add(c, s);
  return ResultT<Shape>::ok(c);
}

} // namespace ptk::occ

