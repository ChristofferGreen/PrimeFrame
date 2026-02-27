#include "PrimeFrame/Flatten.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace PrimeFrame {

namespace {

constexpr DirtyFlags FlattenDirtyMask = DirtyFlags::Structure | DirtyFlags::Layout | DirtyFlags::Visual;

struct RangeEntry {
  NodeId id{};
  NodeCommandRange range{};
};

struct SubtreePatch {
  std::vector<DrawCommand> commands;
  std::vector<RangeEntry> ranges;
  uint32_t imagesSkipped = 0;
};

Theme const& resolve_theme(Frame const& frame, ThemeId id) {
  Theme const* theme = frame.getTheme(id);
  if (!theme) {
    theme = frame.getTheme(DefaultThemeId);
  }
  if (!theme) {
    static Theme fallback;
    return fallback;
  }
  return *theme;
}

void push_rect(std::vector<DrawCommand>& commands, LayoutOut const& out, Primitive const& prim,
               Theme const& theme) {
  float px = out.absX + prim.offsetX;
  float py = out.absY + prim.offsetY;
  float pw = prim.width > 0.0f ? prim.width : out.absW;
  float ph = prim.height > 0.0f ? prim.height : out.absH;
  if (pw <= 0.0f || ph <= 0.0f) {
    return;
  }

  RoundedRect rect = roundRect(px, py, pw, ph);
  DrawCommand cmd;
  cmd.type = CommandType::Rect;
  cmd.x0 = rect.x0;
  cmd.y0 = rect.y0;
  cmd.x1 = rect.x1;
  cmd.y1 = rect.y1;
  if (out.clipEnabled) {
    cmd.clipEnabled = true;
    cmd.clip = roundRect(out.clipX0, out.clipY0, out.clipX1, out.clipY1, true);
  }
  cmd.rectStyle = resolveRectStyle(theme, prim.rect.token, prim.rect.overrideStyle);
  commands.push_back(std::move(cmd));
}

void push_text(std::vector<DrawCommand>& commands, LayoutOut const& out, Primitive const& prim,
               Theme const& theme) {
  float px = out.absX + prim.offsetX;
  float py = out.absY + prim.offsetY;
  float pw = prim.width > 0.0f ? prim.width : out.absW;
  float ph = prim.height > 0.0f ? prim.height : out.absH;
  if (pw <= 0.0f || ph <= 0.0f) {
    return;
  }

  RoundedRect rect = roundRect(px, py, pw, ph);
  DrawCommand cmd;
  cmd.type = CommandType::Text;
  cmd.x0 = rect.x0;
  cmd.y0 = rect.y0;
  cmd.x1 = rect.x1;
  cmd.y1 = rect.y1;
  if (out.clipEnabled) {
    cmd.clipEnabled = true;
    cmd.clip = roundRect(out.clipX0, out.clipY0, out.clipX1, out.clipY1, true);
  }
  cmd.text = prim.textBlock.text;
  cmd.textStyle = resolveTextStyle(theme, prim.textStyle.token, prim.textStyle.overrideStyle);
  cmd.textWrap = prim.textBlock.wrap;
  cmd.textMaxWidth = prim.textBlock.maxWidth;
  commands.push_back(std::move(cmd));
}

void push_image_placeholder(std::vector<DrawCommand>& commands, LayoutOut const& out, Primitive const& prim) {
  float px = out.absX + prim.offsetX;
  float py = out.absY + prim.offsetY;
  float pw = prim.width > 0.0f ? prim.width : out.absW;
  float ph = prim.height > 0.0f ? prim.height : out.absH;
  if (pw <= 0.0f || ph <= 0.0f) {
    return;
  }

  RoundedRect rect = roundRect(px, py, pw, ph);
  DrawCommand cmd;
  cmd.type = CommandType::ImagePlaceholder;
  cmd.x0 = rect.x0;
  cmd.y0 = rect.y0;
  cmd.x1 = rect.x1;
  cmd.y1 = rect.y1;
  if (out.clipEnabled) {
    cmd.clipEnabled = true;
    cmd.clip = roundRect(out.clipX0, out.clipY0, out.clipX1, out.clipY1, true);
  }
  cmd.rectStyle.fill = Color{1.0f, 0.0f, 1.0f, 1.0f};
  cmd.rectStyle.opacity = 0.4f;
  commands.push_back(std::move(cmd));
}

void build_subtree_patch(Frame const& frame, LayoutOutput const& layout, NodeId nodeId,
                         FlattenOptions const& options, SubtreePatch& patch) {
  Node const* node = frame.getNode(nodeId);
  LayoutOut const* out = layout.get(nodeId);
  if (!node || !out) {
    return;
  }

  uint32_t start = static_cast<uint32_t>(patch.commands.size());
  uint32_t skippedStart = patch.imagesSkipped;

  if (out->visible && out->absW > 0.0f && out->absH > 0.0f) {
    Theme const& theme = resolve_theme(frame, out->theme);

    for (PrimitiveId pid : node->primitives) {
      Primitive const* prim = frame.getPrimitive(pid);
      if (!prim) {
        continue;
      }

      switch (prim->type) {
        case PrimitiveType::Rect:
          push_rect(patch.commands, *out, *prim, theme);
          break;
        case PrimitiveType::Text:
          push_text(patch.commands, *out, *prim, theme);
          break;
        case PrimitiveType::Image:
          if (options.emitImagePlaceholder) {
            push_image_placeholder(patch.commands, *out, *prim);
          } else {
            patch.imagesSkipped++;
          }
          break;
      }
    }

    for (NodeId child : node->children) {
      build_subtree_patch(frame, layout, child, options, patch);
    }
  }

  NodeCommandRange range;
  range.generation = nodeId.generation;
  range.start = start;
  range.count = static_cast<uint32_t>(patch.commands.size()) - start;
  range.imagesSkipped = patch.imagesSkipped - skippedStart;
  range.valid = true;

  patch.ranges.push_back(RangeEntry{nodeId, range});
}

void clear_subtree_ranges(Frame const& frame, NodeId nodeId, std::vector<NodeCommandRange>& ranges) {
  if (!nodeId.isValid() || nodeId.index >= ranges.size()) {
    return;
  }

  ranges[nodeId.index] = NodeCommandRange{};

  Node const* node = frame.getNode(nodeId);
  if (!node) {
    return;
  }

  for (NodeId child : node->children) {
    clear_subtree_ranges(frame, child, ranges);
  }
}

void shift_ranges_after(std::vector<NodeCommandRange>& ranges, uint32_t start, int32_t delta) {
  if (delta == 0) {
    return;
  }

  for (NodeCommandRange& range : ranges) {
    if (!range.valid) {
      continue;
    }
    if (range.start > start) {
      range.start = static_cast<uint32_t>(static_cast<int64_t>(range.start) + static_cast<int64_t>(delta));
    }
  }
}

bool roots_match(Frame const& frame, RenderBatch const& batch) {
  std::span<NodeId const> roots = frame.roots();
  if (batch.cachedRoots.size() != roots.size()) {
    return false;
  }

  for (size_t i = 0; i < roots.size(); ++i) {
    if (batch.cachedRoots[i] != roots[i]) {
      return false;
    }
  }
  return true;
}

bool node_is_flatten_dirty(Frame const& frame, Node const& node, NodeId id) {
  if (anyDirty(frame.nodeDirtyFlags(id), FlattenDirtyMask)) {
    return true;
  }

  for (PrimitiveId pid : node.primitives) {
    if (anyDirty(frame.primitiveDirtyFlags(pid), FlattenDirtyMask)) {
      return true;
    }
  }

  return false;
}

void collect_dirty_roots(Frame const& frame, NodeId nodeId, bool parentDirty, std::vector<NodeId>& dirtyRoots) {
  Node const* node = frame.getNode(nodeId);
  if (!node) {
    return;
  }

  bool selfDirty = node_is_flatten_dirty(frame, *node, nodeId);
  if (selfDirty && !parentDirty) {
    dirtyRoots.push_back(nodeId);
  }

  bool nextParentDirty = parentDirty || selfDirty;
  for (NodeId child : node->children) {
    collect_dirty_roots(frame, child, nextParentDirty, dirtyRoots);
  }
}

void rebuild_full_batch(Frame const& frame, LayoutOutput const& layout, RenderBatch& batch,
                        FlattenOptions const& options) {
  batch.commands.clear();
  batch.nodeRanges.assign(frame.nodeCount(), NodeCommandRange{});
  batch.imagesSkipped = 0;

  SubtreePatch patch;
  for (NodeId root : frame.roots()) {
    build_subtree_patch(frame, layout, root, options, patch);
  }

  batch.commands = std::move(patch.commands);
  batch.imagesSkipped = patch.imagesSkipped;

  for (RangeEntry const& entry : patch.ranges) {
    if (!entry.id.isValid() || entry.id.index >= batch.nodeRanges.size()) {
      continue;
    }
    batch.nodeRanges[entry.id.index] = entry.range;
  }

  batch.cachedRoots.assign(frame.roots().begin(), frame.roots().end());
  batch.emitImagePlaceholder = options.emitImagePlaceholder;
  batch.hasRangeCache = true;
  batch.usedCommandRangePatch = false;
  batch.patchedSubtreeCount = 0;
}

bool patch_dirty_subtrees(Frame const& frame, LayoutOutput const& layout, RenderBatch& batch,
                          FlattenOptions const& options, bool& didChange, uint32_t& commandUpdates) {
  commandUpdates = 0;
  if (!batch.hasRangeCache) {
    return false;
  }
  if (batch.emitImagePlaceholder != options.emitImagePlaceholder) {
    return false;
  }
  if (!roots_match(frame, batch)) {
    return false;
  }
  if (batch.nodeRanges.size() != frame.nodeCount()) {
    return false;
  }

  struct DirtyRoot {
    NodeId id{};
    NodeCommandRange range{};
  };

  std::vector<DirtyRoot> dirtyRoots;
  for (NodeId root : frame.roots()) {
    std::vector<NodeId> collected;
    collect_dirty_roots(frame, root, false, collected);
    for (NodeId id : collected) {
      if (!id.isValid() || id.index >= batch.nodeRanges.size()) {
        return false;
      }
      NodeCommandRange const& range = batch.nodeRanges[id.index];
      if (!range.valid || range.generation != id.generation) {
        return false;
      }
      if (static_cast<size_t>(range.start + range.count) > batch.commands.size()) {
        return false;
      }
      dirtyRoots.push_back(DirtyRoot{id, range});
    }
  }

  if (dirtyRoots.empty()) {
    batch.usedCommandRangePatch = true;
    batch.patchedSubtreeCount = 0;
    didChange = false;
    return true;
  }

  std::sort(dirtyRoots.begin(), dirtyRoots.end(), [](DirtyRoot const& lhs, DirtyRoot const& rhs) {
    return lhs.range.start > rhs.range.start;
  });

  uint32_t patchedCount = 0;
  for (DirtyRoot const& dirtyRoot : dirtyRoots) {
    NodeCommandRange oldRange = dirtyRoot.range;

    clear_subtree_ranges(frame, dirtyRoot.id, batch.nodeRanges);

    SubtreePatch patch;
    build_subtree_patch(frame, layout, dirtyRoot.id, options, patch);

    auto eraseBegin = batch.commands.begin() + static_cast<std::ptrdiff_t>(oldRange.start);
    auto eraseEnd = eraseBegin + static_cast<std::ptrdiff_t>(oldRange.count);
    eraseBegin = batch.commands.erase(eraseBegin, eraseEnd);
    batch.commands.insert(eraseBegin, patch.commands.begin(), patch.commands.end());

    int32_t delta = static_cast<int32_t>(patch.commands.size()) - static_cast<int32_t>(oldRange.count);
    shift_ranges_after(batch.nodeRanges, oldRange.start, delta);

    for (RangeEntry const& entry : patch.ranges) {
      if (!entry.id.isValid() || entry.id.index >= batch.nodeRanges.size()) {
        continue;
      }
      NodeCommandRange mapped = entry.range;
      mapped.start = oldRange.start + mapped.start;
      batch.nodeRanges[entry.id.index] = mapped;
    }

    int64_t imageDelta = static_cast<int64_t>(batch.imagesSkipped) -
                         static_cast<int64_t>(oldRange.imagesSkipped) +
                         static_cast<int64_t>(patch.imagesSkipped);
    batch.imagesSkipped = imageDelta > 0 ? static_cast<uint32_t>(imageDelta) : 0u;
    uint32_t updatedCount = std::max(oldRange.count, static_cast<uint32_t>(patch.commands.size()));
    commandUpdates += updatedCount;
    patchedCount++;
  }

  batch.usedCommandRangePatch = true;
  batch.patchedSubtreeCount = patchedCount;
  didChange = patchedCount > 0;
  return true;
}

} // namespace

void flattenToRenderBatch(Frame const& frame, LayoutOutput const& layout, RenderBatch& batch,
                          FlattenOptions const& options) {
  batch.reuseOptimized = options.reuseOptimized;
  batch.usedCommandRangePatch = false;
  batch.patchedSubtreeCount = 0;
  uint32_t commandUpdatesThisRun = 0;
  if (options.reuseOptimized) {
    batch.diagnostics.optimizedReuseAttempts++;
  }

  bool didChange = true;
  if (!patch_dirty_subtrees(frame, layout, batch, options, didChange, commandUpdatesThisRun)) {
    uint32_t previousCommands = static_cast<uint32_t>(batch.commands.size());
    rebuild_full_batch(frame, layout, batch, options);
    commandUpdatesThisRun = std::max(previousCommands, static_cast<uint32_t>(batch.commands.size()));
    didChange = true;
  } else if (options.reuseOptimized) {
    batch.diagnostics.optimizedReuseHits++;
  }

  batch.diagnostics.lastCommandUpdates = commandUpdatesThisRun;
  batch.diagnostics.commandUpdates += commandUpdatesThisRun;

  if (didChange) {
    batch.revision++;
  }
}

} // namespace PrimeFrame
