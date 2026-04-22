#pragma once

namespace gcad::preprocess {

class IGeometryKernel; // TODO: bind to your geometry abstraction
class ILogger;         // TODO: bind to your logger

struct HelperContext {
  IGeometryKernel& kernel;
  ILogger& logger;
};

} // namespace gcad::preprocess

