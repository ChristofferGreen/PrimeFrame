# PrimeFrame Implementation Plan

Legend:
☐ Not started
◐ Started
☑ Complete

1. ☐ Establish core types: ids, enums, layout structs, and style tokens in `Types.h`.
2. ☐ Implement `Frame` data model: `Node`, `Primitive`, `Theme`, and CRUD helpers in `Frame.h/.cpp`.
3. ☐ Add `LayoutOut` and `LayoutOutput` storage, including clip and content size fields.
4. ☐ Build layout engine skeleton with two-pass measure + arrange entrypoints in `Layout.h/.cpp`.
5. ☐ Implement `LayoutType::None` measure/arrange and absolute positioning rules.
6. ☐ Implement `VerticalStack` layout rules (gap, padding, stretch, overflow behavior).
7. ☐ Implement `HorizontalStack` layout rules (gap, padding, stretch, overflow behavior).
8. ☐ Implement `Overlay` layout rules (children at origin, own sizes).
9. ☐ Add viewport handling: content size computation, scroll offsets, clip rect emission.
10. ☐ Implement layout traversal, local order assignment, and visibility propagation.
11. ☐ Add layout unit tests for all layout types and constraint cases in `tests/unit`.
12. ☐ Implement hit-test rect building using rounded endpoints and clipping rules.
13. ☐ Implement `EventRouter` with capture, bubbling, pointer id isolation, and scroll routing.
14. ☐ Add focus manager: focusable nodes, tab order, active root policy, and focus retention.
15. ☐ Add event routing unit tests: capture, bubbling stop, clipping exclusion, and focus routing.
16. ☐ Implement `Flatten` to emit `RenderBatch` for rect and text primitives.
17. ☐ Add clip flag emission and rounded int rect conversion for flattening.
18. ☐ Implement theme resolution for `RectStyle` and `TextStyle` tokens during flattening.
19. ☐ Implement text shaping interface stubs and caching keys; wire to PrimeManifest shaping API.
20. ☐ Add text layout tests: wrapping, newline handling, cache hit/miss rules.
21. ☐ Add image primitive behavior: skip or placeholder rect (debug flag), document limitation.
22. ☐ Implement `RenderBatch` reuse rules and revision tracking.
23. ☐ Add integration tests for traversal order, visibility skipping, and clip emission.
24. ☐ Add example usage in `examples/` to build a small UI tree and render output.
25. ☐ Final pass: validate naming rules, add minimal API docs, and run tests.
