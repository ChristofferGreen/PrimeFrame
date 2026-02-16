# UI Render Pipeline Plan (PrimeFrame)

## Scope
- This document describes PrimeFrame: layout, rect hierarchy, event routing, focus, and integration with PrimeManifest.
- It excludes PrimeStage application logic and PrimeManifest renderer internals.

## Library Layers
- `PrimeManifest`: low-level renderer that draws SDF shapes and text to a framebuffer.
- `PrimeFrame`: layout + rect hierarchy system that builds `RenderBatch`, runs layout, and produces optimized render data.
- `PrimeStage`: ground-truth UI system (window manager, widget data, state) that emits initial rect hierarchies for `PrimeFrame`.
  - `PrimeStage` is not yet implemented.
  - These live in separate git repos to enforce separation of concerns (helps both humans and AI agents).
- `PrimeStage` stores its ground truth in `PathSpace`, a hierarchical, thread-safe data store that supports insert/take/wait operations and lambda-based multithreaded execution.
  - `PathSpace` can mount filesystems or other PathSpace instances (including distributed clients) under the same API surface.
  - Enables unified access patterns for assets and multiplayer/shared state.
- `PrimeHost`: operating system integration (window creation, IO) that feeds input into PrimeStage's ground truth.

### Responsibilities
- `PrimeManifest`
  - Render SDF shapes and text to a framebuffer.
  - Optimize render batches and execute optimized draws.
- `PrimeFrame`
  - Maintain rect hierarchy and layout passes.
  - Handle event propagation, focus, hit testing.
  - Produce `RenderBatch` + `OptimizedBatch` for `PrimeManifest`.
- `PrimeStage`
  - Own ground-truth state, widget data, and window management.
  - Emit rect hierarchies for `PrimeFrame` and handle business logic/state updates.
- `PrimeHost`
  - Handle OS IO, window creation, and input dispatch into PrimeStage's ground truth.

## Goals
- Provide a low-latency path for UI and large dynamic scenes using the existing 2D renderer + optimizer.
- Keep data ownership clear and avoid shared mutable state across threads.
- Allow reuse of cached optimized data when UI does not change.
- Support large dynamic scenes (e.g., ~250k items) with predictable per-frame costs.

## Non-Goals (for now)
- Incremental optimizer updates (partial re-binning).
- Renderer consuming only optimized output with no access to batch data.
- Cross-process or serialized render packets.

## Current Renderer Constraints
- `RenderOptimized` still needs `RenderBatch` for geometry, glyphs, palette, and clear data.
- `OptimizedBatch` is a derived cache + tile binning, not a full render payload.
- Tile binning/streaming is required for rendering.

## Proposed High-Level Flow
1. Build or update a `RenderBatch` from UI/widget tree + dynamic scene sources.
2. Run `OptimizeRenderBatch` to produce/update `OptimizedBatch`.
3. Call `RenderOptimized` with both `RenderBatch` and `OptimizedBatch`.
4. If no changes since last frame, skip optimization and reuse cached `OptimizedBatch`.

## Ownership Model
- The renderer uses read-only data for the duration of a frame.
- Avoid shared mutable ownership of live simulation/UI data.
- Prefer a single-thread frame build or double-buffered SoA if multi-threaded.

## Data Preparation Strategy
- Pre-allocate `RenderBatch` stores to worst-case sizes to avoid per-frame allocations.
- Keep stable indices for items whenever possible.
- Update only the fields that change (e.g., positions, opacity), leave static fields untouched.
- UI state is owned by ground-truth data; tree view rows are rebuilt from ground truth.
- Ephemeral UI state (e.g., live edit buffers, hover/drag) may live in callbacks; essential state must be committed to ground truth.
- Edit buffers may be temporary while focused; on commit (blur/Enter/accept), callbacks push updates to ground truth.

## Data Model Notes
- Nodes are stored as AoS with a stable `NodeId` handle (index + generation).
- Roots are `std::vector<NodeId>` to allow reordering without invalidating IDs.
- Callbacks are stored out-of-line; nodes hold a callback handle or index into a callback table.
- Each node may own multiple render primitives (rect + optional text or image per primitive).
- Layout outputs are stored separately per node (absolute rect, clip rect, visibility, local order).
- Layout uses float positions for animation, then snaps/rounds to int for rendering and hit testing.

### Simplified Layout Output Example
```cpp
using NodeId = uint32_t;

struct Node {
  NodeId id;
  std::vector<NodeId> children;
  float localX = 0.0f;
  float localY = 0.0f;
  float hintedW = 0.0f;
  float hintedH = 0.0f;
};

struct LayoutOut {
  float absX = 0.0f;
  float absY = 0.0f;
  float absW = 0.0f;
  float absH = 0.0f;
  bool visible = true;
};

std::vector<Node> nodes;
std::vector<LayoutOut> layoutOut; // index by NodeId

void layout(NodeId id, float parentX, float parentY) {
  Node const& n = nodes[id];
  LayoutOut& out = layoutOut[id];
  out.absX = parentX + n.localX;
  out.absY = parentY + n.localY;
  out.absW = n.hintedW;
  out.absH = n.hintedH;
  out.visible = true;

  for (NodeId child : n.children) {
    layout(child, out.absX, out.absY);
  }
}
```

## PrimeFrame Data Model (Draft)
- `NodeId`: stable handle (index + generation).
- `Frame`: owns nodes, primitives, roots, callbacks, and theme tables.
- Nodes stored as AoS; callbacks live in a separate table and are referenced by `CallbackId`.
- Nodes own a list of primitive indices; primitives can be rects, text, or images.
- Themes resolve style tokens to palette/typography.

### Frame (Authoring)
```cpp
struct Frame {
  std::vector<Node> nodes;
  std::vector<Primitive> primitives;
  std::vector<NodeId> roots;
  std::vector<Callback> callbacks;
  std::vector<Theme> themes;
};
```

### Node (Authoring)
```cpp
struct Node {
  NodeId id{};
  NodeId parent{};
  std::vector<NodeId> children;

  LayoutType layout = LayoutType::None;
  SizeHint sizeHint;
  Insets padding;
  float gap = 0.0f;

  bool visible = true;
  bool focusable = false;
  bool clipChildren = true;
  bool isViewport = false;
  int32_t tabIndex = -1;
  ThemeId theme = 0;
  CallbackId callbacks = 0;

  float localX = 0.0f;
  float localY = 0.0f;
  float scrollX = 0.0f;
  float scrollY = 0.0f;

  std::vector<uint32_t> primitives; // indices into PrimitiveStore
};
```

### Primitive (Authoring)
```cpp
enum class PrimitiveType : uint8_t { Rect, Text, Image };

struct Primitive {
  PrimitiveType type = PrimitiveType::Rect;
  float offsetX = 0.0f;
  float offsetY = 0.0f;
  float width = 0.0f;   // if 0, use node width
  float height = 0.0f;  // if 0, use node height

  RectStyle rect;
  std::string text;
  TextStyle textStyle;
  ImageId image = 0;
  ImageStyle imageStyle;
};
```

### Layout Output (Computed)
```cpp
struct LayoutOut {
  float absX = 0.0f;
  float absY = 0.0f;
  float absW = 0.0f;
  float absH = 0.0f;
  bool visible = true;

  bool clipEnabled = false;
  float clipX0 = 0.0f;
  float clipY0 = 0.0f;
  float clipX1 = 0.0f;
  float clipY1 = 0.0f;

  float contentW = 0.0f;
  float contentH = 0.0f;

  uint32_t localOrder = 0;
  ThemeId theme = 0;
};
```

## PrimeFrame API Surface (Draft)
- `Types.h`: ids, enums, layout structs.
- `Frame.h`: `Frame`, `Node`, `Primitive` data + CRUD helpers.
- `Layout.h`: `LayoutEngine::layout(Frame const&, LayoutOutput&, LayoutOptions const&)`.
- `Events.h`: `EventRouter::dispatch(Event const&, Frame const&, LayoutOutput const&)`.
- `Flatten.h`: `flattenToRenderBatch(Frame const&, LayoutOutput const&, PrimeManifest::RenderBatch&, ...)`.
- `Theme.h`: `Theme` + tokenized `RectStyle`/`TextStyle`.

## Flattening Contract (PrimeFrame -> RenderBatch)
- Traversal order:
  - Roots are visited in root stack order (vector order).
  - Nodes are visited in pre-order within each root.
  - Primitives are emitted in stored list order.
- Visibility:
  - If `LayoutOut.visible` is false, skip node and its primitives.
  - If final width/height <= 0, skip that primitive.
- Positioning:
  - `px = LayoutOut.absX + Primitive.offsetX`
  - `py = LayoutOut.absY + Primitive.offsetY`
  - `pw = Primitive.width` (if 0, use `LayoutOut.absW`)
  - `ph = Primitive.height` (if 0, use `LayoutOut.absH`)
  - Convert to int by rounding endpoints:
    - `x0 = round(px)`, `y0 = round(py)`
    - `x1 = round(px + pw)`, `y1 = round(py + ph)`
- Clipping (default on):
  - Nodes default to `clipChildren = true`; node primitives are clipped to node bounds.
  - If clipping is enabled, set `RectFlagClip` / `TextFlagClip` and write clip rect.
  - Clip rect is the node bounds (or explicit clip) rounded to int.
- Rect primitives:
  - Resolve `RectStyle` via theme to palette indices, gradients, opacity.
  - Emit `RectStore` + `CommandType::Rect`.
- Text primitives:
  - Resolve `TextStyle` via theme to typography + palette.
  - Bake glyph runs, emit `TextStore` + `TextRunStore` + `GlyphStore` + `CommandType::Text`.
- Image primitives:
  - Not yet supported in `PrimeManifest`.
  - For now, skip or emit a placeholder rect; later extend RenderBatch with an image store.

## Text Pipeline (Draft)
- PrimeFrame owns text content, wrapping, alignment, and line breaking.
- PrimeManifest owns font registry, shaping, glyph rasterization, and glyph cache.
- `TextStyle` fields: `FontId`, `size`, `weight`, `slant`, `lineHeight`, `tracking`, `ColorToken`.
- `TextBlock` fields: `text`, `align`, `wrap`, `maxWidth` (0 = unbounded).
- Measure pass computes intrinsic text size using shaping + line breaking.
- Arrange pass reflows text when width constraints change.
- Flatten emits `TextStore` + `TextRunStore` + `GlyphStore` for `RenderBatch`.
- Shaping call: `ShapeText(text, style, maxWidth, wrapMode)` returning glyph IDs + positions.
- Fallback path when `PRIMEMANIFEST_ENABLE_FONTS=OFF` uses bitmap font metrics.
- Cache key: `(text, fontId, size, weight, slant, wrapMode, maxWidth, tracking, lineHeight)`.
- Color-only changes re-resolve without reshaping; font/layout changes invalidate shaping cache.
- Line breaking: word wrap by spaces, char wrap if a word exceeds `maxWidth`, newline forces break.
- Layout keeps float glyph positions; flatten rounds to int endpoints.

## Image Handling (Draft)
- PrimeFrame can attach `ImageId` + `ImageStyle` to a primitive.
- PrimeManifest does not yet render images, so flattening does one of:
  - Skip image primitives (default).
  - Emit a placeholder rect (debug mode).
- `ImageId` is an opaque handle; `ImageStyle` supports `fit` (Contain/Cover/Stretch), `tintColor`, and `opacity`.
- Future path: once PrimeManifest adds `ImageStore`, flatten emits image commands alongside rect/text.

## Event Model Edge Cases (Draft)
- Capture starts on `pointerDown` when a node accepts the event.
- Captured node receives subsequent `move`/`up` even if the cursor leaves bounds.
- Capture ends on `pointerUp`, explicit `cancel`, or node deletion.
- Hit testing uses the same rounded int rects as rendering.
- Clipping is respected; children outside clipped parents are not eligible.
- Overlaps at same z/order resolve to the later `localOrder` (stable).
- Optional `dragThresholdPx` (default 4) gates `pointerDrag` after capture.
- Multi-pointer events include `pointerId`; capture is tracked per pointer.
- Event bubbling: deepest hit node first; stop if callback returns `true`.
- Scroll wheel routes to the deepest viewport under the cursor; otherwise bubble.
- Keyboard events route only to the focused node; no bubbling on reject.

## Precision & Rounding (Draft)
- Layout computes and stores float positions/sizes in `LayoutOut`.
- Rendering and hit testing use the same rounded int rects for consistency.
- Round endpoints (not width/height):
  - `x0 = round(px)`, `y0 = round(py)`
  - `x1 = round(px + pw)`, `y1 = round(py + ph)`
- Clip rects use the same endpoint rounding.
- Glyph positions remain float in layout and are rounded on emission to `RenderBatch`.

## Threading & Ownership (Draft)
- Design target: minimize frame lag; prefer same-frame build + optimize + render.
- `Frame` is owned by the UI system and treated as immutable during a frame build.
- PrimeFrame owns `LayoutOutput` and the `RenderBatch` it emits.
- Renderer consumes `RenderBatch`/`OptimizedBatch` read-only for the duration of a frame.
- Preferred parallelism is *within a frame* (task graph + barrier) rather than pipelining frames.
- Optional pipelined mode (1-frame latency) is allowed for extreme workloads, but not the default.

### Parallelization Points (Same-Frame)
- Layout: parallelize measure/arrange across independent subtrees; merge results deterministically.
- Text shaping: batch shaping jobs in parallel; reflow after width constraints are known.
- Flattening: build per-root command buffers in parallel; concatenate in root order.
- Optimizer: parallel binning per tile/region, then merge (aligns with PrimeManifest design).
- Hit-test prep: rebuild acceleration structures after layout in parallel.

## Testing Plan (Draft)
- Layout: measure/arrange for `None`, `VerticalStack`, `HorizontalStack`, `Overlay`.
- Constraints: min/max/preferred/stretch distribution and overfull clipping behavior.
- Viewport: content size computation, scroll offset application, and clip behavior.
- Flattening: traversal order, visibility skipping, and clip rect emission.
- Hit testing: z-order, clipping exclusion, and endpoint rounding consistency.
- Event routing: capture, bubbling stop/continue, multi-pointer isolation.
- Focus: tab order, focus retention after rebuild, and root activation changes.
- Text: wrapping, newline handling, cache hit/miss rules, and width reflow.

## Invariants & Error Handling (Draft)
- `NodeId` must be valid (index + generation) before access; invalid IDs are ignored.
- Roots must reference valid nodes; invalid roots are skipped.
- Parent/child links are kept consistent; reparent updates both sides.
- Cycles are prohibited; attempts to create cycles are rejected.
- Primitives referenced by nodes must exist; missing primitives are skipped.
- Layout assumes tree structure; if corruption is detected, layout skips the offending subtree.
- Callbacks are optional; missing callbacks are treated as no-op.
- Scroll offsets are clamped to `[0, maxScroll]`.
- Sizes are clamped to non-negative; negative sizes are treated as zero.
- Release builds avoid throwing; debug builds may assert on invariant violations.

### UI (Mostly Static)
- Build once and cache `RenderBatch` + `OptimizedBatch`.
- On change:
  - Update changed rectangles/text runs.
  - Increment `RenderBatch::revision`.
  - Re-run `OptimizeRenderBatch`.
  - Structural changes rebuild the affected root only; local visual tweaks patch existing rects.

### Large Dynamic Scene (~250k items)
- Maintain pre-allocated SoA buffers for rects/text.
- Each frame:
  - Copy or write positions directly into the pre-allocated arrays.
  - Update any per-item fields that changed (opacity, clip, z).
  - Increment `RenderBatch::revision`.
  - Re-run `OptimizeRenderBatch`.

## Cache/Reuse Rules
- `OptimizedBatch` can be reused only when all are unchanged:
  - `RenderBatch::revision`
  - Target width/height
  - Tile size
- Use `RenderBatch::reuseOptimized = true` and only bump `revision` on changes.

## Latency Considerations
- Lowest latency is a single-frame pipeline: build -> optimize -> render in one frame.
- Prefer parallel work *within* a frame (task graph + barrier) over pipelined frames.
- If pipelining is enabled, it is an explicit opt-in and incurs ~1 frame of latency.

## Risks / Tradeoffs
- Full re-optimization each frame for large scenes is O(N) but predictable.
- Binning and cache building cost grows with visible primitives.
- Shared mutable ownership would reduce copies but risks stalls or tearing.

## Open Questions
- Is 1-frame latency acceptable for any multi-threaded path?
- Do we need a hard "render packet" boundary for future serialization or GPU handoff?
- Are there constraints on maximum item counts for UI vs. dynamic scenes?
- Should we formalize a minimal UI-to-RenderBatch mapping (rect/text/clip/gradient)?

## Layout Model: Two-Pass Measure + Arrange
- Bottom-up "measure" pass computes intrinsic sizes from content and children.
- Top-down "arrange" pass assigns final sizes/positions from parent constraints.

### Layout Types (MVP)
- `None`: absolute local position + hinted size.
- `VerticalStack`: stack children top-to-bottom, with gap + padding.
- `HorizontalStack`: stack children left-to-right, with gap + padding.
- `Overlay`: children positioned at (0,0) inside parent and keep their own sizes.

### Size Hints (Min/Max/Preferred/Stretch)
- Each rect can specify optional min/max per axis and a preferred size.
- Sizing rule per axis:
  - `measured = clamp(contentSize, min, max)`
  - `arranged = clamp(allocatedSize, min, max)`
- For stack layouts, remaining space is distributed by `stretchWeight` on the primary axis.
- If constraints are impossible (sum of mins > available), keep mins and overflow; clipping is the default fallback.

### Stack Layout Rules
- Primary axis uses preferred sizes, then distributes remaining space by `stretchWeight`.
- Cross-axis defaults to stretch to parent unless a preferred size is set.
- If overfull, clamp to min and allow overflow; clipping is the default fallback.

## Viewport Nodes (Scroll)
- Any node can act as a viewport via `isViewport = true`.
- Viewport nodes compute `contentW/contentH` during layout.
- Children are clipped to the viewport and rendered with `-scrollOffset`.
- Scrollbars do not affect layout; they are drawn as overlay rectangles using viewport data.
- Visibility is auto:
  - `showH = contentW > viewportW`
  - `showV = contentH > viewportH`

### Scrollbar Geometry
- `maxScrollX = max(0, contentW - viewportW)`
- `maxScrollY = max(0, contentH - viewportH)`
- Thumb size:
  - Horizontal: `thumbW = max(minThumb, viewportW * viewportW / contentW)`
  - Vertical: `thumbH = max(minThumb, viewportH * viewportH / contentH)`
- Thumb position:
  - Horizontal: `thumbX = viewportX + (scrollOffsetX / maxScrollX) * (viewportW - thumbW)`
  - Vertical: `thumbY = viewportY + (scrollOffsetY / maxScrollY) * (viewportH - thumbH)`

## Callback-Enabled Rectangle Hierarchy
- Each node has a rect, optional text, style, and callbacks (click/drag/hover/text input).
- Layout produces absolute rects for hit testing and flattening to `RenderBatch`.
- Rendering remains rect/text based; events are handled in the UI layer.

## Clipping Defaults
- `clipChildren` defaults to true for all nodes.
- Nodes that intentionally draw outside their bounds (e.g., focus outline, shadows) should set `clipChildren = false` or draw in an overlay layer.

### Event Propagation (Hit Test + Bubble Up)
- Find the highest-z root rect under the cursor.
- Descend into children to find the deepest rect under the cursor.
- Respect parent clipping: children outside a clipped parent are not eligible.
- Invoke the callback on the deepest rect first.
- If the callback returns `true`, the event is accepted and propagation stops.
- If the callback returns `false`, move one level up and try the parent callback.
- Continue bubbling up until a callback accepts the event or the root is reached.
- Pointer capture: if a node accepts a pointer-down/drag, it receives subsequent move/up events until release.

## Focus Model
- Single focused node at a time (`focusedNodeId`), only if it is focusable.
- Tab/Shift-Tab moves focus in a defined traversal order (stable per root).
- Keyboard/text input is routed directly to the focused node first; if it accepts, no other widgets are checked.
- Focus is rendered as a top-level overlay (drawn last) so it is always on top.
  - Focus outline may extend beyond the focused widget bounds.
  - Visual: Nintendo Switch-style pulsating outline between two colors.
  - On focus changes, the outline animates/morphs from old bounds to new bounds.
- On rebuilds: keep focus if the focused ID still exists; otherwise blur and clear focus.
- When the active root changes, focus moves to the first focusable widget in that root.
- It is valid for no widget to be focused (e.g., at startup).
- Blur callbacks are optional; focus changes can be handled entirely via focus assignment if preferred.

### Active Root Policy
- Click-to-front: any pointer down inside a root makes it active and moves it to the front of the root list.
- Active root changes drive focus handoff to the first focusable widget in that root.

### Tab Order (Best-Effort Spatial)
- Prefer ground-truth `tabIndex` when provided.
  - `tabIndex >= 0` participates; negative means skip.
- Otherwise compute a best-effort spatial order after layout:
  - Primary: active root only (first in root list).
  - Then: `y` (top to bottom), then `x` (left to right).
  - Ties: stable local order as a fallback.
- Only include visible, focusable nodes; clipped-out children are excluded.

## Z Ordering Model
- Top-level rects are stored as `std::vector<Rect>`; root stack order is the vector order.
  - Changing root z order is done by moving a root within the vector.
  - Target scale is small (<= ~100 roots), so vector moves are acceptable.
- Within each root, children use stable local order (pre-order traversal).
- Composite order for rendering/hit testing is `(rootOrder, localOrder)`.
  - Render: back-to-front roots, then local order.
  - Hit test: front-to-back roots, then descend to deepest child.

## Tree List Widget (Composite)
- Built from a viewport node + vertical list.
- Prefer virtualization (only visible rows).
- Fixed row height (decision) for simplicity and latency.
- Expand/collapse updates visible rows; rendering stays rect + text.

## Themes
### Token Model (Draft)
- Tokens are indices into theme tables (no raw colors on nodes).
- `ColorToken`, `TextToken`, and `RectStyle`/`TextStyle` token tables live in each theme.
- `ThemeId` is stored per node and can be inherited from parents.

### Token Roles (Draft)
- `Background`, `Surface`, `SurfaceAlt`.
- `Primary`, `Accent`, `Warning`.
- `TextPrimary`, `TextMuted`, `TextInverse`.
- `Border`, `Focus`.

### Style Overrides (Optional)
- Nodes may override a resolved style token for small tweaks without rebuilding themes.
- Overrides are applied at flatten time and should be rare.

### Theme Catalog (Draft)
- `Sunset` (default): dark charcoal base, warm orange highlights, copper accents, off-white text.
- `Slate`: cool gray-blue base, cyan accents, soft white text.
- `Paper`: warm off-white base, graphite text, muted teal accents.
- `Terminal`: near-black base, phosphor green primary, amber warning.
- `Aurora`: deep navy base, teal + magenta gradients, silver text.
- `Clay`: earthy dark brown base, terracotta highlights, cream text.

### Theme Usage
- A theme struct is provided when creating a root rect hierarchy.
- Different roots may use different themes.
- Nodes store style tokens; themes resolve tokens to palette/typography on flatten.
- Theme switches can re-resolve tokens in place without a full rebuild; rebuild remains an acceptable fallback.
