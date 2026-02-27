#pragma once

#include "PrimeFrame/Flatten.h"

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>

namespace PrimeManifest {
struct RenderBatch;
struct TextRun;
struct Typography;
}

namespace PrimeFrame {

struct FontFamilyMappingPolicy {
  std::string defaultFamily = "default";
  std::unordered_map<FontId, std::string> familyByFontId;
};

struct PrimeManifestAdapterOptions {
  bool addClearCommand = false;
  uint32_t clearColorRgba8 = 0u;
  float textDeviceScale = 1.0f;
  FontFamilyMappingPolicy fontFamilyMapping{};
  std::function<float(DrawCommand const& command)> rectRadiusResolver;
  std::function<std::string(FontId)> fontFamilyResolver;
  std::function<std::shared_ptr<PrimeManifest::TextRun>(
      DrawCommand const& command, PrimeManifest::Typography const& typography, float deviceScale)>
      textLayoutResolver;
};

struct PrimeManifestAdapterStats {
  uint32_t rectCommandsConverted = 0;
  uint32_t imageCommandsConverted = 0;
  uint32_t textCommandsConverted = 0;
  uint32_t textCommandsSkipped = 0;
  uint32_t textCacheHits = 0;
  uint32_t textCacheMisses = 0;
};

PrimeManifestAdapterStats appendPrimeFrameRenderBatchToPrimeManifest(
    RenderBatch const& source,
    PrimeManifest::RenderBatch& destination,
    PrimeManifestAdapterOptions const& options = {});

} // namespace PrimeFrame
