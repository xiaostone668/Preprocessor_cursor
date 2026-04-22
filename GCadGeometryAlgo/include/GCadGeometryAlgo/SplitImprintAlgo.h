#pragma once

#include <cstdint>

#include "GCadGeometryAlgo/AlgoContext.h"
#include "GCadGeometryAlgo/AlgoResult.h"
#include "GCadGeometryAlgo/Types.h"

namespace gcad::algo {

enum class ProjectionMode {
  Nearest,
  AlongNormal,
  AlongVector,
};

struct TwoPointImprintParams {
  ProjectionMode projectionMode{ProjectionMode::Nearest};
  Vec3d projectionVector{0, 0, 1};
  double tolerance{1e-6};
};

struct ImprintCurveHandle {
  std::uint64_t id{0}; // TODO: replace with your CurveHandle/EdgeHandle
};

struct TwoPointImprintOutput {
  ImprintCurveHandle curveOnFace{};
  bool isThroughCandidate{false};
};

AlgoResult<TwoPointImprintOutput> ImprintCurveByTwoPointsOnFace(
  const AlgoContext& ctx,
  FaceId targetFace,
  Point3d p0,
  Point3d p1,
  const TwoPointImprintParams& params
);

} // namespace gcad::algo

