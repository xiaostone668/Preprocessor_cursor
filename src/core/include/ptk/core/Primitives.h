#pragma once

#include <ptk/core/Result.h>
#include <ptk/core/Types.h>

namespace ptk::prim {

ResultT<Shape> box(double dx, double dy, double dz);
ResultT<Shape> cylinder(double r, double h);
ResultT<Shape> sphere(double r);

} // namespace ptk::prim

