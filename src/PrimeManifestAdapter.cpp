#include "PrimeFrame/PrimeManifestAdapter.h"
#include "PrimeFrame/TextShaping.h"

#include "PrimeManifest/renderer/Renderer2D.hpp"
#include "PrimeManifest/text/TextBake.hpp"
#include "PrimeManifest/text/Typography.hpp"

#include <algorithm>
#include <cmath>
#include <unordered_map>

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

PrimeManifest::FontSlant map_slant(float slant) {
  if (slant >= 0.5f) {
    return PrimeManifest::FontSlant::Italic;
  }
  if (slant <= -0.5f) {
    return PrimeManifest::FontSlant::Oblique;
  }
  return PrimeManifest::FontSlant::Upright;
}

PrimeManifest::Typography typography_from_command(DrawCommand const& command,
                                                  PrimeManifestAdapterOptions const& options) {
  PrimeManifest::Typography typography;
  std::string resolvedFamily;
  if (options.fontFamilyResolver) {
    resolvedFamily = options.fontFamilyResolver(command.textStyle.font);
  }
  if (resolvedFamily.empty()) {
    auto policyIt = options.fontFamilyMapping.familyByFontId.find(command.textStyle.font);
    if (policyIt != options.fontFamilyMapping.familyByFontId.end() && !policyIt->second.empty()) {
      resolvedFamily = policyIt->second;
    } else {
      resolvedFamily = options.fontFamilyMapping.defaultFamily;
    }
  }
  typography.family = std::move(resolvedFamily);
  typography.size = command.textStyle.size;
  typography.weight = static_cast<uint16_t>(std::clamp(std::lround(command.textStyle.weight), 1l, 1000l));
  typography.slant = map_slant(command.textStyle.slant);
  typography.lineHeight = command.textStyle.lineHeight;
  typography.letterSpacing = command.textStyle.tracking;
  return typography;
}

void apply_text_clip(PrimeManifest::RenderBatch& batch, uint32_t textIndex, DrawCommand const& command) {
  if (textIndex >= batch.text.flags.size()) {
    return;
  }
  batch.text.flags[textIndex] |= PrimeManifest::TextFlagClip;
  batch.text.clipX0[textIndex] = static_cast<int16_t>(command.clip.x0);
  batch.text.clipY0[textIndex] = static_cast<int16_t>(command.clip.y0);
  batch.text.clipX1[textIndex] = static_cast<int16_t>(command.clip.x1);
  batch.text.clipY1[textIndex] = static_cast<int16_t>(command.clip.y1);
}

} // namespace

PrimeManifestAdapterStats appendPrimeFrameRenderBatchToPrimeManifest(
    RenderBatch const& source,
    PrimeManifest::RenderBatch& destination,
    PrimeManifestAdapterOptions const& options) {
  PrimeManifestAdapterStats stats;
  std::unordered_map<TextShapeCacheKey, std::shared_ptr<PrimeManifest::TextRun>, TextShapeCacheKeyHash> textRunCache;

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
        {
          TextShapeRequest request;
          request.text = command.text;
          request.style = command.textStyle;
          request.wrap = command.textWrap;
          request.maxWidth = command.textMaxWidth;
          TextShapeCacheKey key = makeTextShapeCacheKey(request);

          std::shared_ptr<PrimeManifest::TextRun> run;
          auto cacheIt = textRunCache.find(key);
          if (cacheIt != textRunCache.end()) {
            run = cacheIt->second;
            stats.textCacheHits++;
          } else {
            PrimeManifest::Typography typography = typography_from_command(command, options);
            if (options.textLayoutResolver) {
              run = options.textLayoutResolver(command, typography, options.textDeviceScale);
            } else {
              run = PrimeManifest::LayoutText(command.text, typography, options.textDeviceScale, true);
            }
            textRunCache.emplace(std::move(key), run);
            stats.textCacheMisses++;
          }

          if (!run) {
            stats.textCommandsSkipped++;
            break;
          }

          uint32_t color = pack_color(command.textStyle.color, 1.0f);
          uint8_t colorIndex = palette_index(destination, color);
          uint8_t textFlags = command.clipEnabled ? PrimeManifest::TextFlagClip : 0u;
          auto baked = PrimeManifest::AppendTextRun(destination, *run,
                                                    command.x0, command.y0,
                                                    colorIndex, 255u, textFlags);
          if (!baked.has_value()) {
            stats.textCommandsSkipped++;
            break;
          }
          if (command.clipEnabled) {
            apply_text_clip(destination, baked->textIndex, command);
          }
          stats.textCommandsConverted++;
        }
        break;
    }
  }

  return stats;
}

} // namespace PrimeFrame
