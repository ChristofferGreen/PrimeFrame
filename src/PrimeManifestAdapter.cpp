#include "PrimeFrame/PrimeManifestAdapter.h"

#include "PrimeManifest/renderer/Renderer2D.hpp"

#include <algorithm>
#include <cmath>

namespace PrimeFrame {

namespace {

uint8_t to_u8(float value) {
  float clamped = std::clamp(value, 0.0f, 1.0f);
  return static_cast<uint8_t>(std::lround(clamped * 255.0f));
}

uint32_t pack_color(Color const& color, float opacity) {
  float alpha = color.a * opacity;
  PrimeManifest::Color pmColor{to_u8(color.r), to_u8(color.g), to_u8(color.b), to_u8(alpha)};
  return PrimeManifest::PackRGBA8(pmColor);
}

uint8_t palette_index(PrimeManifest::RenderBatch& batch, uint32_t color) {
  if (!batch.palette.enabled) {
    batch.palette.enabled = true;
    batch.palette.size = 0;
    batch.palette.colorRGBA8.fill(0u);
  }
  for (uint16_t i = 0; i < batch.palette.size; ++i) {
    if (batch.palette.colorRGBA8[i] == color) {
      return static_cast<uint8_t>(i);
    }
  }
  if (batch.palette.size >= batch.palette.colorRGBA8.size()) {
    return 0;
  }
  uint8_t idx = static_cast<uint8_t>(batch.palette.size++);
  batch.palette.colorRGBA8[idx] = color;
  return idx;
}

void add_clear(PrimeManifest::RenderBatch& batch, uint32_t color) {
  uint32_t idx = static_cast<uint32_t>(batch.clear.colorIndex.size());
  batch.clear.colorIndex.push_back(palette_index(batch, color));
  batch.commands.push_back(PrimeManifest::RenderCommand{PrimeManifest::CommandType::Clear, idx});
}

void add_rect(PrimeManifest::RenderBatch& batch, DrawCommand const& cmd, float radiusPx) {
  uint32_t idx = static_cast<uint32_t>(batch.rects.x0.size());
  batch.rects.x0.push_back(static_cast<int16_t>(cmd.x0));
  batch.rects.y0.push_back(static_cast<int16_t>(cmd.y0));
  batch.rects.x1.push_back(static_cast<int16_t>(cmd.x1));
  batch.rects.y1.push_back(static_cast<int16_t>(cmd.y1));

  uint32_t color = pack_color(cmd.rectStyle.fill, cmd.rectStyle.opacity);
  uint8_t colorIndex = palette_index(batch, color);
  batch.rects.colorIndex.push_back(colorIndex);
  float clamped = std::clamp(radiusPx, 0.0f, 255.0f);
  uint16_t radiusQ8_8 = static_cast<uint16_t>(std::lround(clamped * 256.0f));
  batch.rects.radiusQ8_8.push_back(radiusQ8_8);
  batch.rects.rotationQ8_8.push_back(0);
  batch.rects.zQ8_8.push_back(0);
  batch.rects.opacity.push_back(255);

  uint8_t flags = 0;
  if (cmd.clipEnabled) {
    flags |= PrimeManifest::RectFlagClip;
  }
  batch.rects.flags.push_back(flags);
  batch.rects.gradientColor1Index.push_back(colorIndex);
  batch.rects.gradientDirX.push_back(0);
  batch.rects.gradientDirY.push_back(0);

  if (cmd.clipEnabled) {
    batch.rects.clipX0.push_back(static_cast<int16_t>(cmd.clip.x0));
    batch.rects.clipY0.push_back(static_cast<int16_t>(cmd.clip.y0));
    batch.rects.clipX1.push_back(static_cast<int16_t>(cmd.clip.x1));
    batch.rects.clipY1.push_back(static_cast<int16_t>(cmd.clip.y1));
  } else {
    batch.rects.clipX0.push_back(0);
    batch.rects.clipY0.push_back(0);
    batch.rects.clipX1.push_back(0);
    batch.rects.clipY1.push_back(0);
  }

  batch.commands.push_back(PrimeManifest::RenderCommand{PrimeManifest::CommandType::Rect, idx});
}

} // namespace

PrimeManifestAdapterStats appendPrimeFrameRenderBatchToPrimeManifest(
    RenderBatch const& source,
    PrimeManifest::RenderBatch& destination,
    PrimeManifestAdapterOptions const& options) {
  PrimeManifestAdapterStats stats;

  if (options.addClearCommand) {
    add_clear(destination, options.clearColorRgba8);
  }

  for (DrawCommand const& command : source.commands) {
    switch (command.type) {
      case CommandType::Rect: {
        float radius = 0.0f;
        if (options.rectRadiusResolver) {
          radius = options.rectRadiusResolver(command);
        }
        add_rect(destination, command, radius);
        stats.rectCommandsConverted++;
        break;
      }
      case CommandType::ImagePlaceholder: {
        float radius = 0.0f;
        if (options.rectRadiusResolver) {
          radius = options.rectRadiusResolver(command);
        }
        add_rect(destination, command, radius);
        stats.imageCommandsConverted++;
        break;
      }
      case CommandType::Text:
        stats.textCommandsSkipped++;
        break;
    }
  }

  return stats;
}

} // namespace PrimeFrame
