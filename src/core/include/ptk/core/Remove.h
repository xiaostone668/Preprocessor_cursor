#pragma once

#include <vector>

#include <ptk/core/Result.h>
#include <ptk/core/Types.h>

namespace ptk::removeop {

// MVP: face removal by index in TopExp traversal order.
// Long-term: persistent selection by signature.
ResultT<Shape> removeFacesByIndex(const Shape& s, const std::vector<int>& faceIndices);

} // namespace ptk::removeop

