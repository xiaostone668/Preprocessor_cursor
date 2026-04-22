#pragma once

#include <ptk/core/Result.h>
#include <ptk/core/Types.h>

namespace ptk::measure {

ResultT<double> volume(const Shape& s);
ResultT<double> area(const Shape& s);

} // namespace ptk::measure

