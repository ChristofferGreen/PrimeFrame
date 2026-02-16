#include "PrimeFrame/Flatten.h"

#include <algorithm>

namespace PrimeFrame {

static Theme const& resolve_theme(Frame const& frame, ThemeId id) {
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

static void push_rect(RenderBatch& batch, LayoutOut const& out, Primitive const& prim,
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
  batch.commands.push_back(std::move(cmd));
}

static void push_text(RenderBatch& batch, LayoutOut const& out, Primitive const& prim,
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
  batch.commands.push_back(std::move(cmd));
}

static void push_image_placeholder(RenderBatch& batch, LayoutOut const& out, Primitive const& prim) {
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
  batch.commands.push_back(std::move(cmd));
}

static void traverse(Frame const& frame, LayoutOutput const& layout, NodeId nodeId,
                     RenderBatch& batch, FlattenOptions const& options) {
  Node const* node = frame.getNode(nodeId);
  LayoutOut const* out = layout.get(nodeId);
  if (!node || !out) {
    return;
  }
  if (!out->visible) {
    return;
  }

  if (out->absW <= 0.0f || out->absH <= 0.0f) {
    return;
  }

  Theme const& theme = resolve_theme(frame, out->theme);

  for (PrimitiveId pid : node->primitives) {
    Primitive const* prim = frame.getPrimitive(pid);
    if (!prim) {
      continue;
    }
    switch (prim->type) {
      case PrimitiveType::Rect:
        push_rect(batch, *out, *prim, theme);
        break;
      case PrimitiveType::Text:
        push_text(batch, *out, *prim, theme);
        break;
      case PrimitiveType::Image:
        if (options.emitImagePlaceholder) {
          push_image_placeholder(batch, *out, *prim);
        } else {
          batch.imagesSkipped++;
        }
        break;
    }
  }

  for (NodeId child : node->children) {
    traverse(frame, layout, child, batch, options);
  }
}

void flattenToRenderBatch(Frame const& frame, LayoutOutput const& layout, RenderBatch& batch,
                          FlattenOptions const& options) {
  if (options.bumpRevision) {
    batch.revision++;
  }
  batch.reuseOptimized = options.reuseOptimized;
  batch.clear();

  for (NodeId root : frame.roots()) {
    traverse(frame, layout, root, batch, options);
  }
}

} // namespace PrimeFrame
