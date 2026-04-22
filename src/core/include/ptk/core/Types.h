#pragma once

#include <cstdint>

#include <TopoDS_Shape.hxx>

namespace ptk {

using Shape = TopoDS_Shape;

struct Id {
  std::uint64_t v{0};
};

} // namespace ptk

