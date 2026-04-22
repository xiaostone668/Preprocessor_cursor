#pragma once

namespace gcad::preprocess {

class FeatureRegistry; // TODO: bind to your GCadParaDB registry type

// Explicit registration entry point; call this from App initialization.
void RegisterPreprocessFeatures(FeatureRegistry& registry);

} // namespace gcad::preprocess

