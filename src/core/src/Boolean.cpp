#include <ptk/core/Boolean.h>

#include <BRepAlgoAPI_Common.hxx>
#include <BRepAlgoAPI_Cut.hxx>
#include <BRepAlgoAPI_Fuse.hxx>

namespace ptk::boolean {

static ResultT<Shape> run(BRepAlgoAPI_BooleanOperation& op) {
  op.Build();
  if (!op.IsDone()) return ResultT<Shape>::error("boolean op failed");
  return ResultT<Shape>::ok(op.Shape());
}

ResultT<Shape> fuse(const Shape& a, const Shape& b) {
  BRepAlgoAPI_Fuse op(a, b);
  return run(op);
}

ResultT<Shape> cut(const Shape& a, const Shape& b) {
  BRepAlgoAPI_Cut op(a, b);
  return run(op);
}

ResultT<Shape> common(const Shape& a, const Shape& b) {
  BRepAlgoAPI_Common op(a, b);
  return run(op);
}

} // namespace ptk::boolean

