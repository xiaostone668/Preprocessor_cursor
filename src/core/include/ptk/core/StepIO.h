#pragma once

#include <filesystem>

#include <ptk/core/Result.h>
#include <ptk/core/Types.h>

namespace ptk::stepio {

ResultT<Shape> readStep(const std::filesystem::path& path);
Result writeStep(const Shape& shape, const std::filesystem::path& path);

} // namespace ptk::stepio

