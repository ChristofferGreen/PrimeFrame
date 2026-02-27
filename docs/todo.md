# PrimeFrame Implementation Plan

Legend:
☐ Not started
◐ Started
☑ Complete

1. ☑ Establish core types: ids, enums, layout structs, and style tokens in `Types.h`.
2. ☑ Implement `Frame` data model: `Node`, `Primitive`, `Theme`, and CRUD helpers in `Frame.h/.cpp`.
3. ☑ Add `LayoutOut` and `LayoutOutput` storage, including clip and content size fields.
4. ☑ Build layout engine skeleton with two-pass measure + arrange entrypoints in `Layout.h/.cpp`.
5. ☑ Implement `LayoutType::None` measure/arrange and absolute positioning rules.
6. ☑ Implement `VerticalStack` layout rules (gap, padding, stretch, overflow behavior).
7. ☑ Implement `HorizontalStack` layout rules (gap, padding, stretch, overflow behavior).
8. ☑ Implement `Overlay` layout rules (children at origin, own sizes).
9. ☑ Add viewport handling: content size computation, scroll offsets, clip rect emission.
10. ☑ Implement layout traversal, local order assignment, and visibility propagation.
11. ☑ Add layout unit tests for all layout types and constraint cases in `tests/unit`.
12. ◐ Implement hit-test rect building using rounded endpoints and clipping rules (clipping and ordering are implemented; rounded-endpoint parity with flatten remains).
13. ☑ Implement `EventRouter` with capture, bubbling, pointer id isolation, and scroll routing.
14. ☑ Add focus manager: focusable nodes, tab order, active root policy, and focus retention.
15. ☑ Add event routing unit tests: capture, bubbling stop, clipping exclusion, and focus routing.
16. ☑ Implement `Flatten` to emit `RenderBatch` for rect and text primitives.
17. ☑ Add clip flag emission and rounded int rect conversion for flattening.
18. ☑ Implement theme resolution for `RectStyle` and `TextStyle` tokens during flattening.
19. ◐ Implement text shaping interface stubs and caching keys; wire to PrimeManifest shaping API (text measurement and emit path exist, shaping/cache integration is still pending).
20. ☐ Add text layout tests: wrapping, newline handling, cache hit/miss rules.
21. ☑ Add image primitive behavior: skip or placeholder rect (debug flag), document limitation.
22. ☑ Implement `RenderBatch` reuse rules and revision tracking.
23. ☑ Add integration tests for traversal order, visibility skipping, and clip emission.
24. ☑ Add example usage in `examples/` to build a small UI tree and render output.
25. ◐ Final pass: validate naming rules, add minimal API docs, and run tests (test/build loop is in place; API docs/naming audit remains).
26. ☑ Add node and primitive dirty flags (`Structure`, `Layout`, `Visual`, `Input`) and propagate them in all `Frame` mutation paths.
27. ☑ Implement subtree layout invalidation so `LayoutEngine` recomputes only dirty branches.
28. ☑ Add reusable layout scratch buffers to eliminate per-frame temporary allocations in hot layout paths.
29. ☑ Add flatten command-range patching so flatten updates only dirty nodes instead of full-tree traversal.
30. ☑ Derive `RenderBatch::revision` from internal dirty state instead of caller-managed toggles.
31. ☑ Add a first-class PrimeFrame-to-PrimeManifest adapter module and move conversion logic out of `examples/`.
32. ☑ Add performance benchmarks for static UI, medium dynamic scenes, and a ~250k-item stress scene.
33. ☑ Add tests proving no-change frames keep revision stable and safely reuse optimized batches.
34. ☑ Add runtime diagnostics counters for layout visits, flattened command updates, optimized reuse hit rate, and event hit-test cost.
35. ☑ Reconcile this plan with implemented reality by marking completed items and re-prioritizing remaining architecture work.

## Remaining Architecture Priorities

1. P0: Finish rounded-endpoint hit-test parity with flatten output and add regression tests.
2. P1: Implement text shaping interface/cache key pipeline and adapter wiring to PrimeManifest text APIs.
3. P1: Expand text tests for wrapping/newlines/cache hit/miss/invalidation behavior.
4. P2: Complete final API docs and naming conformance audit once text pipeline work lands.
