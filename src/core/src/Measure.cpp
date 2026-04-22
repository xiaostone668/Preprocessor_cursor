#include <ptk/core/Measure.h>

#include <GProp_GProps.hxx>
#include <BRepGProp.hxx>

namespace ptk::measure {

ResultT<double> volume(const Shape& s) {
  if (s.IsNull()) return ResultT<double>::error("shape is null");
  GProp_GProps props;
  BRepGProp::VolumeProperties(s, props);
  return ResultT<double>::ok(props.Mass());
}

ResultT<double> area(const Shape& s) {
  if (s.IsNull()) return ResultT<double>::error("shape is null");
  GProp_GProps props;
  BRepGProp::SurfaceProperties(s, props);
  return ResultT<double>::ok(props.Mass());
}

} // namespace ptk::measure

