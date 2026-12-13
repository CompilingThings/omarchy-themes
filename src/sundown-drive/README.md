<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Sundown Drive

Run `src/sundown-drive/build.sh <outdir>` from the repository root to render the
six 3840 × 2160, 8-bit sRGB PNGs at 32 samples per pixel and the 1920 × 720
contact sheet. For a small proof, use
`SCENE=2 WIDTH=960 SPP=4 src/sundown-drive/build.sh <outdir>`. Set `SCENE=sheet`
to rebuild the sheet from the six finished images.

The build uses Bash, GNU awk, G++ with C++17 and OpenMP, util-linux flock,
libpng, ImageMagick 7 and `/usr/share/omarchy/themes/retro-82/colors.toml`.
It takes the lock `cpu.lock` in the output folder (or the file named by `OMARCHY_RENDER_LOCK`) once per
render, with six CPU threads at nice 19. Geometry, light and materials are
generated locally with fixed seeds.

| File | Purpose |
| --- | --- |
| `build.sh` | Decodes the stock palette into linear RGB, compiles each scene and assembles the sheet. |
| `common.h` | Supplies vector operations, interpolation, position hashes and angular star profiles. |
| `render.cpp` | Integrates subpixel rays, adds optical bloom, rolls off highlights and diffuses the rounding error when writing 8-bit PNGs. |
| `evening.h` | Models sunset scattering, striped solar emission and wind-sheared cloud banks. |
| `range.h` | Projects rocky terrain from above and below the horizon, with extended-source shadow envelopes and sky occlusion. |
| `inlay.h` | Traces glowing wires on exposed crests, filters the mirrored view and integrates subpixel grid lines. |
| `valley.h` | Lights the mountain pass, dusty air and the grid running to the horizon across glossy glass. |
| `palms.h` | Projects tapering trunks, ribs and individual leaflets into two depth buffers. |
| `sea.h` | Builds the headland, solves the swell intersection and reflects the sunset and palms in the waves. |
| `chrome.h` | Traces reflections between faceted chrome peaks, cuts channels for contour wires and lights the ridges through haze. |
| `road.h` | Precomputes terrain visibility and intersects rays with curved stems and road furniture. |
| `highway.h` | Integrates moving headlights and taillights along a winding road beneath sandstone mesas. |
| `city.h` | Builds the bridge, towers and waterfront and filters their reflections across the bay. |
| `orbit.h` | Integrates folded auroral curtains, shades two cratered crescents and reflects the night sky on the climbing road. |
