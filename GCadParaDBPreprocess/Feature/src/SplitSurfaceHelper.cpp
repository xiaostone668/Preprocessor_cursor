#include "GCadPreprocess/SplitSurfaceHelper.h"

#include "GCadGeometryAlgo/AlgoContext.h"
#include "GCadGeometryAlgo/SplitImprintAlgo.h"

namespace gcad::preprocess {

SplitSurfaceOutput SplitSurfaceHelper::Run(const HelperContext& /*ctx*/, const SplitSurfaceInput& /*in*/) {
  // Skeleton implementation: will call gcad::algo algorithms and map results
  // into preprocess outputs (imprintCurves/changeMap/report) in later iterations.
  SplitSurfaceOutput out;
  out.success = false;
  out.error = 2001;
  out.errorMessage = "SplitSurfaceHelper::Run not implemented";
  return out;
}

} // namespace gcad::preprocess

