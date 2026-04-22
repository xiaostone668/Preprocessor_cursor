#include <ptk/core/Remove.h>

#include <TopExp_Explorer.hxx>
#include <TopAbs_ShapeEnum.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Face.hxx>
#include <TopoDS_Shape.hxx>
#include <BRepTools_ReShape.hxx>
#include <algorithm>

namespace ptk::removeop {

ResultT<Shape> removeFacesByIndex(const Shape& s, const std::vector<int>& faceIndices) {
  if (s.IsNull()) return ResultT<Shape>::error("shape is null");

  Handle(BRepTools_ReShape) resh = new BRepTools_ReShape();

  int idx = 0;
  for (TopExp_Explorer ex(s, TopAbs_FACE); ex.More(); ex.Next()) {
    const TopoDS_Face f = TopoDS::Face(ex.Current());
    const bool toRemove = std::find(faceIndices.begin(), faceIndices.end(), idx) != faceIndices.end();
    if (toRemove) {
      resh->Remove(f);
    }
    idx++;
  }

  Shape out = resh->Apply(s);
  if (out.IsNull()) return ResultT<Shape>::error("remove produced null shape");
  return ResultT<Shape>::ok(out);
}

} // namespace ptk::removeop
