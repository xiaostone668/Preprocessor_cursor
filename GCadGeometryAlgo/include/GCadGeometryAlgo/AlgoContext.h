#pragma once

namespace gcad::algo {

class IGeometryKernel; // TODO: bind to your geometry abstraction

struct AlgoContext {
  IGeometryKernel& kernel;
  double tolerance{1e-6};
};

} // namespace gcad::algo

