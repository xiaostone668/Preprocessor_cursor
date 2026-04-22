#pragma once

#include <string>
#include <vector>

namespace gcad::preprocess {

enum class SelectionKind {
  Body,
  Face,
  Edge,
  Loop,
};

struct BoundingBox {
  double minX{}, minY{}, minZ{};
  double maxX{}, maxY{}, maxZ{};
};

struct PersistentSelection {
  SelectionKind kind{SelectionKind::Face};
  std::string signature;
  BoundingBox hintBBox{};
  std::vector<std::string> adjacencyHints;
};

} // namespace gcad::preprocess

