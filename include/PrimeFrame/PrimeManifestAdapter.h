#pragma once

#include "PrimeFrame/Flatten.h"

#include <cstdint>
#include <functional>

namespace PrimeManifest {
struct RenderBatch;
}

namespace PrimeFrame {

struct PrimeManifestAdapterOptions {
  bool addClearCommand = false;
  uint32_t clearColorRgba8 = 0u;
  std::function<float(DrawCommand const& command)> rectRadiusResolver;
};

struct PrimeManifestAdapterStats {
  uint32_t rectCommandsConverted = 0;
  uint32_t imageCommandsConverted = 0;
  uint32_t textCommandsSkipped = 0;
};

PrimeManifestAdapterStats appendPrimeFrameRenderBatchToPrimeManifest(
    RenderBatch const& source,
    PrimeManifest::RenderBatch& destination,
    PrimeManifestAdapterOptions const& options = {});

} // namespace PrimeFrame
