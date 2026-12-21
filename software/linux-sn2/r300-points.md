# R300 and R350 points: size, sprites, texture stuffing and the readback blit

How the R300 and R350 draw a `POINTS` primitive, written so a model can implement the point draws Mesa's `r300` driver issues without guessing. Two of them are not points in the GL sense: the full-buffer clear is one point as big as the buffer, and the readback of a tiled surface is one textured point (a point sprite) that copies a rectangle. The third kind is a GL point or point sprite whose size comes from the vertex program. The page gives the size registers and their units, the rule for which pixels a point covers, how a point stuffs texture coordinates and how the rasteriser routes them to a texture unit, what Mesa writes for each case, and a worked readback of a 64 by 64 tiled surface.

**Grades.** *established*: stated by AMD's published references, or read in full in the named public file or shipped routine. *observed*: measured on real hardware; none here. *software expectation*: what a public driver or the shipped IRIX driver writes or relies on, including what a dump of the command buffers Mesa 26.2.4 sent to a software model of the R350 shows (marked "dump" below); it shows what Mesa emits and says nothing about silicon. *inferred*: reasoned, reason given. *approximation*: a stand-in rule for a model, with its limit named. *unknown*: no source states it. Where AMD's text and Mesa differ, both are given.

**Sources.**

- AMD *Radeon R3xx 3D Register Reference*, revision 1.0, 25 February 2008 (cited "R3xx p. N"): `GA_POINT_*` p. 22 to 23, `GA_ROUND_MODE` p. 23, `GB_ENABLE` p. 25 to 27, `GB_MSPOS0/1` p. 28 to 29, `GB_TILE_CONFIG` p. 30 to 31, `RS_COUNT`, `RS_INST` p. 32, `RS_IP` p. 33 to 34, `SC_CLIP_RULE` and `SC_EDGERULE` p. 36 to 38, `SC_SCISSOR` p. 42, `VAP_CLIP_CNTL` p. 71, `VAP_GB_*_ADJ` p. 72, `VAP_OUT_VTX_FMT` p. 73, `VAP_VTE_CNTL` p. 83.
- AMD *Radeon R5xx Acceleration*, revision 1.5, 8 June 2010 (cited "R5xx p. N", printed page numbers): setup of points p. 142 to 143, the vertex output memory and the point-sprite state vectors p. 61, 67 to 70, `VE_MULTIPLY_CLAMP` p. 83 to 84, `GA_POINT_*` p. 182 to 183, `GB_ENABLE` p. 186 to 188. It documents the R5xx generation; each statement taken from it says whether it carries over.
- Mesa tag `mesa-26.2.4` (commit `96cb43121031`), `src/gallium/drivers/r300/` (`r300_state.c`, `r300_state_derived.c`, `r300_render.c`, `r300_emit.c`, `r300_vs.c`, `r300_screen.c`, `r300_state_inlines.h`, `r300_reg.h`, `r300_context.c`, `compiler/nir_to_rc.c`), `src/gallium/auxiliary/util/u_blitter.c` and `u_inlines.h`, `src/mesa/state_tracker/st_atom_rasterizer.c` and `st_util.h`, `src/mesa/main/framebuffer.h`. Line numbers are from that tag. https://gitlab.freedesktop.org/mesa/mesa
- Linux `linux-sn2` commit `eb5ca12536d3551d919e5cb07a8b8eb0c2eafe03`, `drivers/gpu/drm/radeon/` (`reg_srcs/r300`, `r300.c`, `r300_reg.h`).
- The IRIX 6.5.30 build of `usr/X11R6/lib/modules/dri/fglrx_dri64.so` (14223320 bytes, sha256 `f3342b4598e524338af90dcc208f08f93423ed3c49f19e47feb2bf40c625ef2e`), three routines: `__R300AccumClear` (0x7b0d30), `__R300UpdatePointState` (0x7d7390) and `__R300TCLWritePointSpriteData` (0x875940). No IRIX source was opened for this page.

Values marked (dump) come from the 26 point draws in nine dumps of Mesa 26.2.4 command buffers (GLES2, the model's default settings): 15 one-pixel reads of a tiled 64 by 64 framebuffer object, 2 half clears of that buffer, 8 clears of linear 64 by 64 buffers and 1 clear of a 1024 by 768 scan-out buffer. Mesa's emission code was also read, and every value below agrees with it. No dump has a point with a vertex-program size or a GL point sprite; the only draws with the vertex-size bit set are three triangle-strip draws whose shaders write `gl_PointSize`. Rows about points with a vertex size or a `gl_PointCoord` are therefore derived from Mesa's code and marked so.

## 1. Summary

- A point is an axis-aligned rectangle centred on its vertex, with half width and half height in **1/12 pixel**. `GA_POINT_SIZE` (0x421c) holds them, height in bits 15:0 and width in bits 31:16. Mesa and the IRIX driver both write `trunc(size_in_pixels * 6)`.
- When the vertex output format has the point-size bit (`VAP_OUT_VTX_FMT_0` bit 16), the size comes from the vertex program instead, is square, and is clamped to `GA_POINT_MINMAX` (0x4230). Otherwise `GA_POINT_SIZE` rules and `GA_POINT_MINMAX` is not used.
- A pixel is covered when its centre lies inside the rectangle, with ties on the left and bottom edges out and on the right and top edges in (`SC_EDGERULE.ER_POINT` = 9, a software expectation).
- A point can carry texture coordinates the setup unit makes up, not the vertex program: `GB_ENABLE` bit 0 plus a source field per texture, with the corner values in `GA_POINT_S0`, `T0`, `S1`, `T1`. `S0, T0` belong to the lower-left corner, the one with the larger window y, and `S1, T1` to the upper-right corner. The rasteriser interpolates them linearly to the pixel centres.
- The clear is one point of the buffer's size at its centre, the readback is one point of the region's size at its centre with `S` and `T` running from the region's corners divided by the texture size. Both turn the vertex clip off (`VAP_CLIP_CNTL.CLIP_DISABLE`) and take window coordinates (`VAP_VTE_CNTL` = 0x300).
- A model that does the readback needs the rectangle size path, stuffing of one texture, the corner orientation and the pixel-centre rule. It does not need per-vertex size, the min and max clamp, tie rules or the guard band (section 5.2).

## 2. Point size

### 2.1 Registers

| Register | Field | Value | Units | Source and rating |
|---|---|---|---|---|
| `GA_POINT_SIZE` 0x421c | `HEIGHT` bits 15:0, `WIDTH` bits 31:16 | half height and half width, 16-bit unsigned | subsamples: 1/12 pixel when `GB_TILE_CONFIG.SUBPIXEL` is 0, 1/16 when 1. So the field is `size_in_pixels * 6` at 1/12 | R3xx p. 22 ("1/2 Height of point; fixed (16.0), subpixel format"), R5xx p. 142 and 183 ("16b values in 1/12 or 1/16 pixel increments"): established |
| `GB_TILE_CONFIG` 0x4018 | `SUBPIXEL` bit 16 | 0 = 1/12, 1 = 1/16 | | R3xx p. 31: established. Linux builds the register from `ENABLE`, `TILE_SIZE_16` and the pipe count and never sets bit 16 (`r300.c`, `r300_gpu_init`); Mesa does not write the register and says its sample positions assume 1/12 (`r300_emit.c:591-596`); the IRIX driver clears bit 16 in its copy (voyager [clip and scissor](../model-contract/r300-stream-clip-scissor.md)): software expectation that the unit is 1/12 |
| `0x18001200` (the 1024 by 768 clear) | `WIDTH` = 0x1800 = 6144, `HEIGHT` = 0x1200 = 4608 | half width 6144 / 12 = 512 px, half height 4608 / 12 = 384 px | 1/12 px | decode established; value software expectation (dump) |
| `0x01800180` (64 by 64 clear), `0x018000c0` (64 by 32 half clear of a tiled 64 by 64 buffer), `0x00060006` (one-pixel readback) | | 32 + 32, 32 + 16, 0.5 + 0.5 px | | software expectation (dump). Mesa builds each as `(height * 6) \| (width * 6) << 16` (`r300_render.c:1305`) |
| `VAP_OUT_VTX_FMT_0` 0x2090 | `VTX_PT_SIZE_PRESENT` bit 16 | 1: the vertex carries a size | | R3xx p. 73 (established), software expectation (dump) as 0x00010001 in the three triangle-strip draws whose vertex program writes `gl_PointSize`; 0x00000001 in all 26 point draws |
| PVS output slot | position is slot 0, the point size is the next slot (1), then colours 0 to 3, then textures | size in channel X, the other channels ignored | | R5xx p. 67 (established for R5xx, inferred for R300). Mesa gives the size the register after the position (`r300_vs.c:38-41`); software expectation (dump): the `gl_PointSize` instruction has destination word `0x00102203`, output class 2, offset 1, write mask X only |
| `GA_POINT_MINMAX` 0x4230 | `MIN_SIZE` bits 15:0, `MAX_SIZE` bits 31:16 | smallest and largest half size for a vertex-supplied size | subsamples, like `GA_POINT_SIZE` | R3xx p. 22: established ("point & sprite radius (in subsamples)"). Mesa writes `trunc(min_px * 6)` and `trunc(max_px * 6)`; software expectation (dump) 0x3c000000 (min 0, max 0x3c00 = 15360 = 2560 px) |
| `GA_POINT_MINMAX` for a vertex size when GL wants a fixed size | min = max = the GL size * 6 | | | software expectation: Mesa's comment "we cannot disable the point-size vertex output, so clamp it" (`r300_state.c:1473-1479`) |

**How `GA_POINT_SIZE` and the vertex size combine.** AMD: "the half height and half width of a point are supplied in a register, or can be supplied per vertex ... when supplied per vertex, the half height and half width are equal. Per vertex size is always square" (R5xx p. 142). So with the bit clear the two halves of `GA_POINT_SIZE` are used and a point may be a rectangle, which the clear and the blit rely on (software expectation, dump: both have the bit clear and a rectangular or large size). With the bit set the vertex size rules and `GA_POINT_SIZE` is dead. The stream evidence for "dead": a per-vertex draw leaves `GA_POINT_SIZE` at the GL default 0x00060006 (software expectation, dump) and Mesa expects the vertex size to win. Rating: established for R5xx; inferred for R300 and R350.

**Conversion of a vertex size.** `gl_PointSize` is a float in pixels (GL's diameter). Mesa programs the clamp as `size_px * 6`, so the chip must turn the vertex float into a half size in subsamples the same way: `trunc(size_px * 6)` at 1/12, then clamp. No AMD page says so, and R5xx lists the vertex value as a "Point Size Modifier ... post-TCL only" (R5xx p. 61), with a state vector 1030 (R300 numbering) whose Z is a "State Size Multiply Constant" (R5xx p. 69) that Mesa never writes. **Inferred** that a model takes the vertex float as the full size in pixels with multiplier 1; the multiplier's reset value and its role are **unknown**.

**Clamp.** Mesa leaves min below max always. The order of min and max when min exceeds max is **unknown**; a model can apply min first, then max. The only public ordering is Mesa's software `CLAMP` macro, which is a third behaviour (min when `x <= min`, else max) and not a statement about the chip; [inferred rules](r300-inferred-rules.md#7-rule-6-clamp-order-when-min_size-exceeds-max_size) lists the three and a test. The clamp applies only to a vertex size (R3xx p. 22: "for per vertex size specification"). Software expectation (dump): every clear and blit has `GA_POINT_MINMAX` = 0 and a point far larger than 0, so a model that applied the clamp to a register size would draw nothing: **inferred** that it does not apply.

**Rounding.** Mesa converts with `(int)(f * 6.0) & 0xffff` (`r300_state_inlines.h:18`): truncation towards zero, then 16 bits, so a size of 10923 pixels or more wraps. Mesa at the 26.2.4 tag has no guard on the clear and blit path (`r300_render.c:1241-1350`); a later main commit adds a fall back to a quad when a side exceeds `R300_POINTSIZE_MAX` = 0xffff / 6 = 10922 px (the voyager [command stream page](r300-3d-stream.md) cites that commit). The IRIX clear does the same truncation in floating point (`trunc.l.s` of `size * denominator * 0.5`, then `& 0xffff`, 0x7b109c to 0x7b10e4): software expectation. How the chip rounds a vertex-supplied size is **unknown**: **approximation**, truncate like the register path. A second search (AMD's point text, the R6xx size and rounding fields, Mesa) found no statement; the rounding fields in the AMD guides cover position only. A test: [inferred rules](r300-inferred-rules.md#6-rule-5-rounding-of-a-vertex-supplied-point-size).

**Smaller than a pixel.** AMD: because the stored value is a half size, the minimum point width and height are 1/6 pixel (R5xx p. 142: inferred for R300). The rasteriser has no minimum of its own: Mesa clamps a plain point to 1.0 pixel by setting `MIN_SIZE` to 6 (`util_get_min_point_size`, `u_inlines.h:758-765`: 1.0 unless the point is a sprite, smooth or multisampled, then 0). A size of 0 gives a rectangle with no area, which covers no pixel under the rule in 3.2: inferred.

### 2.2 What Mesa writes for each kind of point

| Case | `VAP_OUT_VTX_FMT_0` | `GA_POINT_SIZE` | `GA_POINT_MINMAX` | Rating |
|---|---|---|---|---|
| clear, readback blit (`r300_blitter_draw_rectangle`) | position only (bit 0) | `(h*6) \| (w*6) << 16` | left at the rasteriser's value, unused | software expectation (dump) |
| GL fixed size, no vertex size | position (+ colours) | GL size * 6 in both halves | min = max = size * 6 | software expectation (`r300_state.c:1456-1481`) |
| vertex program writes `gl_PointSize` (GLES2 always counts as a point sprite) | bit 16 set | GL size * 6 (default 0x00060006), unused | min 0 for a sprite, 6 for a plain point, max `max_point_size` * 6 (2560 on R350: `r300_screen.c:564-575`; R500 4096, R420 4021) | software expectation (dump) for the clamp (0x3c000000) and the format bit; GL size unused is inferred |

Mesa decides "per vertex" from the last vertex-pipeline stage writing `gl_PointSize` and, in an ES2 context, always treats a program that writes it as sized per vertex (`st_util.h:77-110`; `context.c:1060` turns the vertex-program point size on for every GLES2 context).

## 3. Which pixels a point covers

| Item | Rule | Source and rating |
|---|---|---|
| Centre | the vertex position after the vertex stage. For clears and blits: window coordinates as written (`VAP_VTE_CNTL` = XY_FMT and Z_FMT, 0x300; no scale or offset; W is taken as 1/W = 1.0). Ordinary Mesa draws use the viewport scale and offset (0x43f) | software expectation (dump) (0x300 in every clear and blit); R3xx p. 83 for the bits |
| Snapping | the position is turned into integer subsamples; `GA_ROUND_MODE.GEOMETRY_ROUND` = 1 rounds to nearest (Mesa writes 1); `GA_OFFSET` is added (Mesa writes 0) | R3xx p. 23 and p. 22: established for the fields; the integer grid is 1/12 pixel by 3.1 |
| Extent | x from `X - half_width` to `X + half_width`, y from `Y - half_height` to `Y + half_height`, in subsamples. AMD says the setup unit turns every point into "parallelograms that have width and height" (R5xx p. 142); the shape here is an axis-aligned rectangle | established that the rectangle is centred on the vertex; the axis-aligned shape is inferred |
| Sample point | the pixel centre. `GB_MSPOS0/1` = 0x66666666 and 0x06666666 put every sample at (6/12, 6/12). The IRIX driver writes the same values at 1/12 and 0x78888888, 0x08888888 at 1/16 (voyager [3D state](../model-contract/r300-stream-3d-state.md)) | decode R3xx p. 28 (established); values software expectation (dump, and `r300_emit.c:591-657`) |
| Edge rule | `SC_EDGERULE` bits 9:5 `ER_POINT`. Mesa writes the whole register as 0x2da49525 (`r300_context.c:351`), so `ER_POINT` = 9: AMD's table entry 09 is "L-out, R-in, HT-in, HB-out". A sample exactly on the left edge is out, on the right edge in, on the horizontal top edge in, on the bottom edge out | table decode established; the value is a software expectation. AMD's prose for the same field says bit 0 "specifies whether a sample on a horizontal-bottom edge is **in**", which contradicts its own table (entry 01 is "HB-out"). The table is used here: with it `ER_TRI` = 5 reads as the ordinary top-left triangle rule. Taking "top" as the smaller window y is **inferred**: the same guide calls the smaller scissor y the "upper edge" and Mesa describes the framebuffer's top-left as the scissor origin (`r300_reg.h:1366`); nothing ties `SC_EDGERULE`'s word to that use. The IRIX 6.5.30 driver writes the same 0x2da49525 (routine at 0x7d81b0). A test that separates the four readings is in [inferred rules](r300-inferred-rules.md#5-rule-4-which-edge-is-the-top-of-a-point) |
| Odd and even sizes | with the vertex on a pixel centre, an odd whole-pixel size has no ties and covers that many pixels centred on the vertex; an even size has its four edges on sample points and the rule above applies: x from `c - n/2 + 1` to `c + n/2`, y from `c - n/2` to `c + n/2 - 1`. With the vertex on a pixel corner it is the other way round | derived from the two rows above: inferred |
| Scissor | `SC_SCISSOR0/1` give the inclusive pixel rectangle plus a bias of 1440 on both axes (the dumped 1024 by 768 clear has 0x00b405a0 and 0x0113e99f: from (0, 0) to (1023, 767)). `SC_CLIP_RULE` = 0xffff makes the four clip rectangles irrelevant (a 16-entry table indexed by the four inside flags, R3xx p. 36); ordinary draws use 0xaaaa | established decode; software expectation (dump) |
| Depth | one constant value, the vertex z, over the whole point: no slope. The dumped clear has z = 1.0, the readback z = 0.0; the IRIX clear sends 0.0 | software expectation (dump); IRIX store at 0x7b108c |
| Clip and guard band | clears and blits write `VAP_CLIP_CNTL` = 0x10000 (`CLIP_DISABLE`), so the vertex clipper does nothing. Ordinary draws write 0xc000, `PS_UCP_MODE` = 3 ("always expand and clip as trifan", R3xx p. 71); the field name and AMD's text say it governs a point against the user clip planes, so with no plane enabled (`UCP_ENA` 5:0 = 0) it has no effect: inferred. The IRIX driver sets mode 2 when its point flag is on (0x7d74b8 to 0x7d74cc) | `CLIP_DISABLE` software expectation (dump); the rest software expectation and inferred |
| Guard band discard | `VAP_GB_*_DISC_ADJ` are 1.0 for triangles. For points Mesa sets `disc = 1 + distance / (2 * scale)` per axis, `distance` being the largest point size in pixels (the GL size, or 2560 for a vertex-sized point; never below `min(distance, 6)` watermark), capped at the guard band that keeps the viewport inside ±16383 pixels (`r300_state.c:59-156`, `:1694-1700`). A point whose centre is outside the viewport by less than half its largest size is kept | software expectation. The register definitions are established (R3xx p. 72); that the discard test is `|x| > disc * w` is inferred, as before: Mesa's R300 code only computes the value, and the one statement of a centre test is the shared guard-band comment for later AMD parts; whether the comparison is strict is unknown ([inferred rules](r300-inferred-rules.md#8-rule-7-the-guard-band-discard-form)) |
| Grid | a model that rasterises on a 1/16 grid is exact for whole and half pixel sizes and positions (a half size of `6 n` is `8 n` sixteenths) and rounds other values differently from the chip by up to 1/32 pixel, which changes coverage only when an edge lands that close to a sample point. Nothing software expectation (dump) has such a value | approximation |

## 4. Sprites and texture stuffing

### 4.1 Registers

R3xx has one enable per primitive type and one source per texture, both in `GB_ENABLE`. There is no separate stuff field in the rasteriser (`RS`) or the setup unit (`SU`): the rasteriser sees a stuffed texture as a coordinate set in its input packet at the position `RS_IP.TEX_PTR` names.

| Register | Field | Value | Meaning | Source and rating |
|---|---|---|---|---|
| `GB_ENABLE` 0x4008 | `POINT_STUFF_ENABLE` bit 0 | 1 | points have stuffed texture coordinates (bit 1 for lines, bit 2 for triangles; Mesa sets bit 0 only, and only for a draw of points) | R3xx p. 25: established; `r300_state_derived.c:629-632` |
| | `TEX0_SOURCE` to `TEX7_SOURCE`, two bits each from bit 16 | 0 replicate the vertex program's coordinates; 1 stuff S and T; 2 stuff S, T and R | the source of texture n | R3xx p. 25 to 27: established. R5xx p. 142 names the encodings Replicate, PointTexture and StippleAA, which disagrees with R3xx's "S,T,R" for 2: what R is for a point is **unknown** (R5xx p. 142 says the third value of an anti-aliased point is 0.0) |
| `GA_POINT_S0`, `T0` 0x4200, 0x4204 | IEEE float | S and T of "vertex 0", the lower-left corner (LLC) | | R3xx p. 22: established |
| `GA_POINT_S1`, `T1` 0x4208, 0x420c | IEEE float | S and T of "vertex 2", the upper-right corner (URC) | | R3xx p. 22 to 23: established |
| `VAP_OUT_VTX_FMT_1` 0x2094 | `TEXn_COMP_CNT` | 0 for a stuffed texture | no coordinates travel from the vertex stage; with a non-zero count and a stuff source, the vertex's own coordinates win (R5xx p. 67) | software expectation (dump) 0 in the blit; AMD table established for R5xx |
| `RS_COUNT` 0x4300 | `IT_COUNT` bits 6:0 | 2 for one stuffed texture, 4 for one vertex texture | words of texture coordinates in the rasteriser's input packet | R3xx p. 32: established; software expectation (dump) 0x00040002 (blit), 0x00040004 (clear) |
| `RS_IP_n` 0x4310 + 4n | `TEX_PTR` 5:0, `SEL_S` 15:13, `SEL_T` 18:16, `SEL_R` 21:19, `SEL_Q` 24:22 | blit: pointer 0, S from C0, T from C1, R from K0 (0.0), Q from K1 (1.0) = 0x01610000 | where the texture's words sit and what fills the four components | R3xx p. 33 to 34: established; software expectation (dump) |
| `RS_INST_n` 0x4330 + 4n | `TEX_ID` 2:0, `TEX_CN` 5:3, `TEX_ADDR` 10:6, `TEX_ADJ` bit 22 | blit: id 0, write, address 0, real pixel centres = 0x00000008 | texture 0 goes to fragment register 0 | R3xx p. 32: established; software expectation (dump) |
| `RS_INST_COUNT` 0x4304 | `INST_COUNT` 3:0 | 0 = one instruction | | software expectation (dump) |

**Which rasteriser slot Mesa uses.** `r300_update_rs_block` walks the fragment shader's generic inputs in order. A generic that is a sprite coordinate (and the draw is a point) gets `GB_ENABLE` source 1, an `RS_IP` with `SEL_S/T` = C0, C1 and `SEL_R/Q` = K0, K1 (`SWIZ_XY01`), two words in the packet and no `VAP_OUT_VTX_FMT_1` entry. Any other generic gets four words from the vertex stage. A vertex texture and a stuffed one therefore interleave by texture number, and `RS_COUNT.IT_COUNT` is the sum of the words (`r300_state_derived.c:485-531, 622`). Software expectation (the note at the top of the function adds that "VAP outputs have precedence over GA" and that the choice of unit "has been pretty much obtained by trial and error", `:285-292`).

### 4.2 Orientation and interpolation

| Item | Rule | Source and rating |
|---|---|---|
| Which corner is "lower" | `S0, T0` belong to the corner with the **larger window y** (the bottom row of the point on the screen), `S1, T1` to the one with the smaller y; `S0` is at the left and `S1` at the right | AMD does not say what lower and upper mean in window coordinates. Three uses agree: (1) the readback writes `S0 = x1/w`, `T0 = y2/h`, `S1 = x2/w`, `T1 = y1/h` for a region from (x1, y1) at the top to (x2, y2) (`u_blitter.c:827-848`, `r300_render.c:1309-1317`), which is the identity copy only if `T0` is at the larger y; (2) Mesa's mode `UPPER_LEFT` writes `T0` (bottom) = 1.0 and `T1` (top) = 0.0 (`r300_state.c:1546-1558`); (3) the IRIX driver loads `S0, T0, S1, T1` = 0.0, 1.0, 1.0, 0.0 (shadow-word to register mapping inferred, section 7) when bit 23 of the word at +0xf58 of its context is set (stores at 0x7d74e8 to 0x7d74f4, the 1.0 read from 0x00c3f378). Software expectation; the single-pixel blits in the dumps cannot tell the orientation (the centre of a one-pixel point is the mean of the two corners either way) |
| The other two corners | the lower-right takes `S1, T0`, the upper-left `S0, T1`, so `S` depends on x only and `T` on y only | inferred (AMD: "(min_s, min_t, max_s, max_t) are loaded from registers", R5xx p. 142) |
| Interpolation | linear in screen space between the edges of the rectangle, evaluated at the sample point, so for a pixel with centre (cx, cy) and a point spanning `x0..x1`, `y0..y1`: `S = S0 + (cx - x0) / (x1 - x0) * (S1 - S0)`, `T = T1 + (cy - y0) / (y1 - y0) * (T0 - T1)` | `RS_INST.TEX_ADJ` = 0 means real pixel centres (R3xx p. 32, software expectation (dump)); linear is inferred |
| Precision | `RS_COUNT.HIRES_EN` (bit 18) is set in every stream: full-precision coordinates when Q = 1 | R3xx p. 32: established; software expectation (dump) |
| Texture with source other than replicate but its primitive type not enabled | stuffed with 0.0 | R5xx p. 142, stated for the anti-aliasing case: inferred for points |

### 4.3 The three point shapes Mesa emits

| Shape | `GB_ENABLE` | `GA_POINT_S0..T1` | Size | Rating |
|---|---|---|---|---|
| copy or readback blit (`UTIL_BLITTER_ATTRIB_TEXCOORD_XY`) | 0x00020001 written by the blitter over the rasteriser state's 0x00010001 | `x1/w`, `y2/h`, `x2/w`, `y1/h` (texel coordinates divided by the texture size) | `GA_POINT_SIZE` = the region | software expectation (dump) (15 draws) |
| clear (colour constant in the fragment program) | 0 | not used (left at the rasteriser state's 0, 0, 1.0, 0) | `GA_POINT_SIZE` = the buffer | software expectation (dump) |
| GL point sprite, `gl_PointCoord` read by the fragment shader | `POINT_STUFF_ENABLE` plus source 1 for the slot holding the point coordinate, e.g. 0x00010001 | origin rule in section 5.1 | vertex size or GL size | derived from Mesa's code only; no dump has one |

## 5. Mesa's use

### 5.1 `gl_PointCoord` and `GL_POINT_SPRITE`

| Step | What Mesa does | Source |
|---|---|---|
| Is the point a sprite | the state tracker sets `point_quad_rasterization` whenever `Point.PointSprite` is on, which it always is in GLES2 and core contexts (`points.c:231`); `sprite_coord_enable` has bit k for `GL_COORD_REPLACE` on texture unit k and the bit of the `PNTC` varying when the fragment shader reads `gl_PointCoord` | `st_atom_rasterizer.c:206-226` |
| Slot of `PNTC` | `PNTC` becomes generic input 8 (and `VAR0` generic 9); the driver tests `sprite_coord_enable & (1 << i)` against that index, and only while the draw is a point (`is_point`) | `nir_to_rc.c:1900-1922`, `r300_state_derived.c:487-491`, `r300_render.c:1284-1291` |
| Sprite origin | the origin mode is `UPPER_LEFT` when `(GL origin is upper-left) XOR (framebuffer is Y_0_BOTTOM)`, else `LOWER_LEFT`. A window system buffer is `Y_0_TOP` (rows increase downward in memory), a user framebuffer object `Y_0_BOTTOM`. So the GL default (upper-left) gives `UPPER_LEFT` on a window and `LOWER_LEFT` on a framebuffer object | `st_atom_rasterizer.c:206-212`, `framebuffer.h:104-130` |
| Corner values | `UPPER_LEFT`: `S0 = 0, T0 = 1.0, S1 = 1.0, T1 = 0.0`. `LOWER_LEFT`: `T0 = 0.0, T1 = 1.0`. The values are re-emitted with the rasteriser state | `r300_state.c:1423-1426, 1546-1558, 1590-1595` |
| Result in memory rows | `UPPER_LEFT`: T is 0 at the smaller y, 1 at the larger. `LOWER_LEFT`: the other way round. For `gl_PointCoord` with GL's default origin that is T = 0 at the top of the image as the application sees it | derived |

Worked check, an 8 by 8 sprite at window (16, 16) in a framebuffer object (`LOWER_LEFT`, `S0, T0, S1, T1` = 0, 0, 1, 1), rows 12 to 19: pixel (13, 13) has centre (13.5, 13.5), so `S = (13.5 - 12) / 8 = 0.1875` and `T = 1 + (13.5 - 12) / 8 * (0 - 1) = 0.8125`; pixel (18, 18) has `S = 0.8125`, `T = 0.1875`. These are the values a GLES2 test program expects for `gl_PointCoord` with the upper-left origin (colours (48, 207, 0) and (207, 48, 0) after the vertex colour (1, 1, 0, 1)). The model refused that draw, so the expectation comes from the GL rule and this page's arithmetic, not from the chip.

### 5.2 What the readback of a 64 by 64 tiled surface needs

| Feature | Needed | Why |
|---|---|---|
| point size from `GA_POINT_SIZE`, rectangle path | yes | the blit is one point of the region's size |
| per-vertex size, `GA_POINT_MINMAX` | no | the blit's vertex has no size and the clamp is dead |
| stuffing of texture 0 from `S0..T1`, `GB_ENABLE` = 0x00020001 | yes | the only source of texture coordinates |
| corner orientation (4.2) | yes, for any region taller than one row | one-row and one-pixel regions cannot tell it |
| `RS_IP`, `RS_INST`, `RS_COUNT` routing, `TEX_ADJ` = 0 | yes | maps the stuffed words to the fragment program's input |
| pixel-centre sample point | yes | decides which texel each pixel reads |
| edge ties (`ER_POINT`) | no | the edges are at integers and the sample points at half integers |
| `VAP_CLIP_CNTL` = `CLIP_DISABLE`, `VAP_VTE_CNTL` = 0x300, scissor | yes | the point must not be clipped or transformed; the scissor is the destination rectangle |
| guard band, `PS_UCP_MODE`, point-sprite state vectors | no | nothing is clipped |
| sampler: nearest, clamp to edge, 64 by 64 ARGB8888, macro and micro tiled (`TX_OFFSET` 0x0c) | yes | [tiled surfaces](r300-tiling.md) |

The full-buffer clear needs the first, the pixel-centre rule and the scissor row, and nothing about stuffing.

**The dumped readback of one pixel.** The 15 single-pixel reads in the dumps each put 0x00060006 in `GA_POINT_SIZE`, 0x00020001 in `GB_ENABLE`, the pixel's `S0 = x/64`, `T0 = (y+1)/64`, `S1 = (x+1)/64`, `T1 = y/64` in the four point registers, 0x00010000 in `VAP_CLIP_CNTL`, 0x300 in `VAP_VTE_CNTL`, 8 in `VAP_VTX_SIZE`, and 0xffff in `SC_CLIP_RULE`, then `3D_DRAW_IMMD_2` with `VF_CNTL` 0x00010031 and the vertex (0.5, 0.5, 0.0, 1.0) followed by four zero dwords; the scissor holds the one destination pixel. The rasteriser state before it: `VAP_OUT_VTX_FMT_0` 0x1, `_1` 0x0, `VAP_VSM_VTX_ASSM` 0x1, `RS_IP_0` 0x01610000, `RS_COUNT` 0x00040002, `RS_INST_COUNT` 0, `RS_INST_0` 0x8. The sampler: `TX_FILTER0` 0x2a12 (clamp to edge in S and T, point for magnify, minify and mip), `TX_FORMAT0` 0x0001f83f (64 by 64), `TX_FORMAT1` 0x0008860c (8_8_8_8, selects 0, 1, 2, 3 for R, G, B, A, so the texel dword passes through unchanged), `TX_OFFSET` 0x0c, destination `RB3D_COLORPITCH0` 0x00c00008 (linear, ARGB8888, pitch 8 pixels).

**Worked example for the whole surface.** Fill the 64 by 64 ARGB8888 colour buffer, macro and micro tiled, with `D(x, y) = 0xff000000 | y << 16 | x << 8 | (x ^ y)`, each dword stored at the tiled address of (x, y) from [section 4.2 of the tiled surfaces page](r300-tiling.md) (pitch 64 pixels, so two macro tiles per row). A `glReadPixels` of the whole surface makes Mesa blit region (0, 0) to (64, 64) into a linear staging texture of the same size, one point:

| Register | Value |
|---|---|
| `GA_POINT_SIZE` | 0x01800180 (half 384 and 384 = 32 px each; the point spans x 0 to 64, y 0 to 64) |
| `GB_ENABLE` | 0x00020001 |
| `GA_POINT_S0`, `T0`, `S1`, `T1` | 0.0 (0x00000000), 1.0 (0x3f800000), 1.0 (0x3f800000), 0.0 (0x00000000) |
| vertex | (32.0, 32.0, 0.0, 1.0), then four zero dwords; `VF_CNTL` 0x00010031 |
| scissor | (0, 0) to (63, 63) with the bias: 0x00b405a0 and 0x00bbe5df |
| everything else | as the dumped readback above |

Pixel (x, y) has its centre at (x + 0.5, y + 0.5). Then `S = (x + 0.5) / 64`, `T = (y + 0.5) / 64` (both exact in a float), so `S * 64 = x + 0.5` and `T * 64 = y + 0.5`: the nearest texel is (x, y), never on a boundary, and the staging buffer receives `D(x, y)` at byte `(y * 64 + x) * 4`. The readback is the identity, and the check is sharp: with `T0` and `T1` exchanged the buffer holds `D(x, 63 - y)`.

| Pixel (x, y) | S | T | S*64, T*64 | texel | tiled source byte offset | value | destination byte offset |
|---|---|---|---|---|---|---|---|
| (0, 0) | 0.0078125 (0x3c000000) | 0.0078125 (0x3c000000) | 0.5, 0.5 | (0, 0) | 0x00000 | 0xff000000 | 0x00000 |
| (1, 0) | 0.0234375 (0x3cc00000) | 0.0078125 | 1.5, 0.5 | (1, 0) | 0x00004 | 0xff000101 | 0x00004 |
| (4, 0) | 0.0703125 (0x3d900000) | 0.0078125 | 4.5, 0.5 | (4, 0) | 0x00020 | 0xff000404 | 0x00010 |
| (0, 1) | 0.0078125 | 0.0234375 (0x3cc00000) | 0.5, 1.5 | (0, 1) | 0x00010 | 0xff010001 | 0x00100 |
| (31, 0) | 0.4921875 (0x3efc0000) | 0.0078125 | 31.5, 0.5 | (31, 0) | 0x003ac | 0xff001f1f | 0x0007c |
| (32, 0) | 0.5078125 (0x3f020000) | 0.0078125 | 32.5, 0.5 | (32, 0) | 0x00c00 | 0xff002020 | 0x00080 |
| (63, 0) | 0.9921875 (0x3f7e0000) | 0.0078125 | 63.5, 0.5 | (63, 0) | 0x00fac | 0xff003f3f | 0x000fc |
| (0, 63) | 0.0078125 | 0.9921875 (0x3f7e0000) | 0.5, 63.5 | (0, 63) | 0x037d0 | 0xff3f003f | 0x03f00 |
| (13, 13) | 0.2109375 (0x3e580000) | 0.2109375 | 13.5, 13.5 | (13, 13) | 0x00534 | 0xff0d0d00 | 0x00d34 |
| (32, 24) | 0.5078125 | 0.3828125 (0x3ec40000) | 32.5, 24.5 | (32, 24) | 0x01a80 | 0xff182038 | 0x01880 |
| (63, 63) | 0.9921875 | 0.9921875 | 63.5, 63.5 | (63, 63) | 0x0387c | 0xff3f3f00 | 0x03ffc |

The source offsets use the block order of the tiled surfaces page, which is a software expectation, so a model with another order shows different offsets and the same values; the staging offsets and values do not depend on it. The same arithmetic for one of the dumps' one-pixel reads, of (32, 24), is `S0 = 0.5`, `T0 = 25/64`, `S1 = 33/64`, `T1 = 24/64`, a one-pixel point at (0.5, 0.5): `S * 64 = 32.5`, `T * 64 = 24.5`, texel (32, 24).

## 6. The clears, checked

| Draw | Point | Quad in pixels | Covered | Scissor | Rating |
|---|---|---|---|---|---|
| 1024 by 768 scan-out clear | vertex (512, 384), `GA_POINT_SIZE` 0x18001200 | x 0 to 1024, y 0 to 768 | columns 0 to 1023 and rows 0 to 767 = 786432 pixels, no ties (edges at integers, centres at half integers) | (0, 0) to (1023, 767) | the arithmetic is established; the draw is software expectation (dump) |
| 64 by 64 clear of a linear buffer | vertex (32, 32), 0x01800180 | x 0 to 64, y 0 to 64 | 4096 pixels | (0, 0) to (63, 63) | software expectation (dump) |
| first half of a tiled 64 by 64 buffer's clear | vertex (32, 16), 0x018000c0 | x 0 to 64, y 0 to 32 | 64 by 32 pixels | (0, 0) to (63, 31) | software expectation (dump); the other half is written by the Z unit ([tiled surfaces](r300-tiling.md), section 5.3) |

So the 1024 by 768 clear writes every row of the buffer as long as the draw itself runs. The four stale rows seen in a model run come from the depth buffer's tiling, as the tiled surfaces page says, not from the point.

## 7. What the IRIX driver does, where it settles a rule

| Routine | What it does | Rating |
|---|---|---|
| `__R300AccumClear` 0x7b0d30 | builds `GA_POINT_SIZE` (header 0x1087 at 0x7b1050) as `(trunc(width * d / 2) & 0xffff) << 16 \| (trunc(height * d / 2) & 0xffff)` with `d` the subpixel denominator word (12 or 16; always 12 after `__R300InitDrawable`, [engine facts](../model-contract/r300-engine-facts.md)), at 0x7b1064 to 0x7b10e8; the width is in the **high** half and the height in the low half. The vertex is ((x1 + x2) / 2, (y1 + y2) / 2, 0.0, 1.0) and four colour floats, in a `3D_DRAW_IMMD_2` of 9 dwords (header 0xc0083500) with `VF_CNTL` 0x10031, then the shadow value is restored | established for the shift, the half-size reading, the denominator and the truncation. That the high-half term is the x extent is inferred from the vertex words (the same pair of edges sums into the x word at +48) |
| `__R300UpdatePointState` 0x7d7390 | writes the point shadows: both halves of `GA_POINT_SIZE` from one integer word times `d` shifted right once; `GA_POINT_MINMAX` min and max from two float words, each truncated to an integer, times `d`, shifted right once (or `(x + 1) * d / 2` for the other branch of the same flag); bits 15:14 of the `VAP_CLIP_CNTL` shadow (`PS_UCP_MODE`) become 2 when the flag in bit 3 of the word at +0xa88 is set, else 0; with bit 23 of the word at +0xf58 set it stores 0.0, 1.0, 1.0, 0.0 to the shadow words +0x50f8, +0x50fc, +0x5100, +0x5104 (0x7d74e8 to 0x7d74f4), and with it clear 0.0 to +0x50f8 and +0x5100. Those words shadowing `GA_POINT_S0, S1, T0, T1` in that order (so `S0, T0, S1, T1` = 0.0, 1.0, 1.0, 0.0) is inferred: the emitter was not traced, and the clear branch zeroing `S0` and `T0` fits it | established for the stores; inferred for the register names; what the two flag words mean is inferred (point size attenuation or smoothing, and sprite coordinates) |
| `__R300TCLWritePointSpriteData` 0x875940 | writes the index 0x406 (1030) to the vertex-state index register (header 0x880), then four floats to the data port (header 0x38882): words at +0x62ac and +0x62b0, the GL point size at +0xa94, a word at +0x62b4 | established that it writes them; the layout matches AMD's "point sprite viewport scale / misc" vector (X, Y radius expansion, Z state size, W culling radius, R5xx p. 69, R300 index 1030); the values of the radius words were not decoded |

The three routines agree with AMD and Mesa on units and truncation, and agree with Mesa's `UPPER_LEFT` on the corner values. They do not settle the tie rule, the per-vertex rounding, or what the state vector does.

## 8. Unknowns and the routes tried

| Unknown | Why it matters | Routes tried |
|---|---|---|
| The tie rule's orientation for points (which edge is "top") | even sizes on pixel centres and odd sizes on corners | AMD's `SC_EDGERULE` table and prose disagree on polarity; Mesa and the IRIX driver write the same constant for all primitives; the scissor's "upper" is the smaller y (inferred link); [test](r300-inferred-rules.md) |
| How a vertex-supplied size is rounded and what the multiplier in state vector 1030 does | fractional per-vertex sizes | AMD names the vector and not its effect on the size; Mesa never writes it and its sizes work; the IRIX driver writes the GL size there |
| Order of the clamp when `MIN_SIZE` > `MAX_SIZE` | none in Mesa | no source |
| What R is when `GB_ENABLE` source 2 stuffs a point, and whether it takes a third word of the rasteriser's input packet | the blit uses source 2 with an `RS_COUNT` of two words, and Mesa's pointer arithmetic counts two words per stuffed texture | R3xx and R5xx both silent; the blit reads only S and T and has one texture |
| Which corner orientation the chip's "lower-left" really is | any sprite or blit taller than one row | no AMD statement; three drivers agree (4.2) |
| The vertex clipper's expansion of a point against user clip planes | points clipped by a user plane | `PS_UCP_MODE` and the state vectors are defined; Mesa never writes vector 1030 |
| `GB_VAP_RASTER_VTX_FMT_0/1` (0x4000, 0x4004) | whether the rasteriser reads the point-size bit from `VAP_OUT_VTX_FMT_0` or from these | the R3xx guide has no entry; Linux's safe list has both; Mesa writes neither, so a model must take the bit from `VAP_OUT_VTX_FMT_0` |

A model's run of any of this is model behaviour, not hardware evidence.
