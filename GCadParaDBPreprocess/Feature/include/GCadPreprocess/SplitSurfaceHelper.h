#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "GCadPreprocess/HelperContext.h"
#include "GCadPreprocess/PersistentSelection.h"
#include "GCadPreprocess/TopologyChangeMap.h"

namespace gcad::preprocess {

struct BodyHandle {
  std::uint64_t id{0}; // TODO: replace
};

struct CurveHandle {
  std::uint64_t id{0}; // TODO: replace
};

enum class SplitDefinitionKind {
  TwoPoints,
  PointLine,
  FaceFaceIntersection,
};

struct SplitSurfaceParams {
  SplitDefinitionKind kind{SplitDefinitionKind::TwoPoints};
  double tolerance{1e-6};
};

struct SplitSurfaceInput {
  BodyHandle body;
  SplitSurfaceParams params;
  std::vector<PersistentSelection> selections;
};

struct SplitSurfaceOutput {
  BodyHandle body;
  TopologyChangeMap changeMap;
  std::vector<CurveHandle> imprintCurves;
  bool success{false};
  int error{0};
  std::string errorMessage;
};

class SplitSurfaceHelper {
public:
  static SplitSurfaceOutput Run(const HelperContext& ctx, const SplitSurfaceInput& in);
};

} // namespace gcad::preprocess

