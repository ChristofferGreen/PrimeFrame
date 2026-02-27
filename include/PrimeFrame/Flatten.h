#pragma once

#include "PrimeFrame/Frame.h"
#include "PrimeFrame/Layout.h"
#include "PrimeFrame/Theme.h"

#include <cstdint>
#include <string>
#include <vector>

namespace PrimeFrame {

enum class CommandType : uint8_t { Rect, Text, ImagePlaceholder };

struct NodeCommandRange {
  uint32_t generation = 0;
  uint32_t start = 0;
  uint32_t count = 0;
  uint32_t imagesSkipped = 0;
  bool valid = false;
};

struct DrawCommand {
  CommandType type = CommandType::Rect;
  int x0 = 0;
  int y0 = 0;
  int x1 = 0;
  int y1 = 0;
  bool clipEnabled = false;
  RoundedRect clip;
  ResolvedRectStyle rectStyle;
  ResolvedTextStyle textStyle;
  std::string text;
};

struct RenderBatch {
  std::vector<DrawCommand> commands;
  std::vector<NodeCommandRange> nodeRanges;
  std::vector<NodeId> cachedRoots;
  uint64_t revision = 0;
  bool reuseOptimized = false;
  bool emitImagePlaceholder = false;
  bool hasRangeCache = false;
  bool usedCommandRangePatch = false;
  uint32_t patchedSubtreeCount = 0;
  uint16_t tileSize = 32;
  uint32_t targetWidth = 0;
  uint32_t targetHeight = 0;
  uint32_t imagesSkipped = 0;

  void clear() {
    commands.clear();
    nodeRanges.clear();
    cachedRoots.clear();
    emitImagePlaceholder = false;
    hasRangeCache = false;
    usedCommandRangePatch = false;
    patchedSubtreeCount = 0;
    imagesSkipped = 0;
  }
};

struct FlattenOptions {
  bool emitImagePlaceholder = false;
  // Deprecated: revision is derived from internal dirty state.
  bool bumpRevision = true;
  bool reuseOptimized = false;
};

void flattenToRenderBatch(Frame const& frame, LayoutOutput const& layout, RenderBatch& batch,
                          FlattenOptions const& options = {});

} // namespace PrimeFrame
