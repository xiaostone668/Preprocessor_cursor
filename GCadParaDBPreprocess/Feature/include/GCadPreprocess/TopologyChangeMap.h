#pragma once

#include <cstdint>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace gcad::preprocess {

using FaceId = std::uint64_t;

struct TopologyChangeMap {
  std::unordered_map<FaceId, std::vector<FaceId>> faceReplacedBy;
  std::unordered_set<FaceId> faceDeleted;
};

} // namespace gcad::preprocess

