# PrimeFrame UI Design Guidelines

These guidelines capture the visual system used in the current PrimeFrame demo UI. They favor clarity, alignment, and understated hierarchy in the style of classic desktop interfaces.

**Core Principles**
1. Clarity over decoration. Every shape should explain hierarchy, state, or interaction.
2. Consistency over novelty. Reuse spacing, line weights, and colors rather than inventing new ones.
3. Hierarchy via subtle contrast. Use muted text and gentle panel contrast instead of heavy outlines.
4. Structured density. Pack information tightly but keep rhythms regular and predictable.

**Layout And Spacing**
1. Use a strict 16px content inset for panels and section headers.
2. Use 32px for major labels when they sit inside 16px inset panels (double-inset rule).
3. Keep vertical rhythm consistent. For rows, use a fixed row height and uniform row spacing.
4. Align labels across columns whenever possible. Mismatched insets read as visual bugs.

**Typography**
1. Use the bundled PrimeManifest TTF for all text.
2. Use three sizes: title, body, and small. Do not introduce new sizes.
3. Titles are for panel headers. Body is for controls. Small is for secondary labels and table rows.
4. Keep line height proportional and consistent within each text style.

**Color And Contrast**
1. Use a dark neutral base with a small set of panel variants.
2. Use muted text for secondary labels and metadata.
3. Reserve bright text for primary labels, selected rows, and primary buttons.
4. Use a single accent color for selection and primary actions.

**Panel Hierarchy**
1. Major areas (sidebar, content, inspector, status) should be visually distinct.
2. Sub-panels should step down in contrast rather than using heavier borders.
3. Use dividers sparingly to clarify sections. One-pixel dividers are sufficient.

**Buttons And Controls**
1. Primary actions use the accent color and bright text.
2. Secondary actions use the standard panel fill and muted text.
3. Avoid multi-layer button styling unless it is used everywhere. Prefer single-layer controls.
4. Inputs should read as quiet containers with subtle icons and placeholders.

**Tree View**
1. Nodes with children show a plus or minus indicator. Leaf nodes use a dot.
2. Expanded and collapsed states are distinguished by the indicator.
3. Connector lines are subtle and should not compete with row backgrounds.
4. The selected row uses the accent color as a slim leading edge, not a full fill.

**Lists And Tables**
1. Headers are muted and sit on a stronger panel background.
2. Rows alternate between two nearby panel tones for structure.
3. Status columns align to a consistent width and are visually separated by a divider.

**Sliders**
1. Use a single-line track with a single-line fill.
2. Keep the track thin and aligned with label baselines.

**Clipping And Alignment**
1. Text and icons must be clipped to their container bounds.
2. Avoid manual pixel nudges. If alignment is off, fix the layout, not the content.

**Do And Do Not**
1. Do reuse existing spacings, colors, and text sizes.
2. Do keep visual weight low for secondary structure.
3. Do not add decorative backgrounds behind labels unless required by the system.
4. Do not mix line weights or accent widths in the same UI tier.
