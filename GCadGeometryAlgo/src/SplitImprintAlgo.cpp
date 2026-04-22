#include "GCadGeometryAlgo/SplitImprintAlgo.h"

namespace gcad::algo {

AlgoResult<TwoPointImprintOutput> ImprintCurveByTwoPointsOnFace(
  const AlgoContext& /*ctx*/,
  FaceId /*targetFace*/,
  Point3d /*p0*/,
  Point3d /*p1*/,
  const TwoPointImprintParams& /*params*/
) {
  // Skeleton implementation: real geometry logic will be added later.
  return AlgoResult<TwoPointImprintOutput>::Failed(
    1001,
    "ImprintCurveByTwoPointsOnFace not implemented"
  );
}

} // namespace gcad::algo

