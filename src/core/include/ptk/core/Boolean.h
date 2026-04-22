#pragma once

#include <ptk/core/Result.h>
#include <ptk/core/Types.h>

namespace ptk::boolean {

ResultT<Shape> fuse(const Shape& a, const Shape& b);
ResultT<Shape> cut(const Shape& a, const Shape& b);
ResultT<Shape> common(const Shape& a, const Shape& b);

} // namespace ptk::boolean

