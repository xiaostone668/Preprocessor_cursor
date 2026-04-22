#pragma once

#include <ptk/core/Result.h>
#include <ptk/core/Types.h>

namespace ptk::xform {

ResultT<Shape> translate(const Shape& s, double dx, double dy, double dz);
ResultT<Shape> scale(const Shape& s, double sx, double sy, double sz);
ResultT<Shape> rotateAxisAngleDeg(const Shape& s, double ax, double ay, double az, double degrees);
ResultT<Shape> mirrorPlane(const Shape& s, double nx, double ny, double nz, double d);

} // namespace ptk::xform

