#include <ptk/core/StepIO.h>

#include <STEPControl_Reader.hxx>
#include <STEPControl_Writer.hxx>
#include <IFSelect_ReturnStatus.hxx>
#include <Interface_Static.hxx>

namespace ptk::stepio {

ResultT<Shape> readStep(const std::filesystem::path& path) {
  STEPControl_Reader reader;
  const IFSelect_ReturnStatus st = reader.ReadFile(path.string().c_str());
  if (st != IFSelect_RetDone) {
    return ResultT<Shape>::error("STEP read failed: " + path.string());
  }

  reader.TransferRoots();
  Shape shape = reader.OneShape();
  if (shape.IsNull()) return ResultT<Shape>::error("STEP has no shape: " + path.string());
  return ResultT<Shape>::ok(shape);
}

Result writeStep(const Shape& shape, const std::filesystem::path& path) {
  STEPControl_Writer writer;
  // Use AP242 when possible.
  Interface_Static::SetCVal("write.step.schema", "AP242");
  writer.Transfer(shape, STEPControl_AsIs);
  const IFSelect_ReturnStatus st = writer.Write(path.string().c_str());
  if (st != IFSelect_RetDone) {
    return Result::error("STEP write failed: " + path.string());
  }
  return Result::ok();
}

} // namespace ptk::stepio

