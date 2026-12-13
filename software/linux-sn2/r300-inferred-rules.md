# R300, R350 and R420 inferred rules: second sources, resulting grades and the cheapest test for each

Eight rules a model of the R300, R350 and R420 (FireGL X1, X2, X3; Onyx4 and Prism) had to choose, among them the sampler's macro switch (`TX_FILTER1.MACRO_SWITCH`), the Z-unit clear (`ZB_CB_CLEAR`) and the guard-band discard (`VAP_GB_*_DISC_ADJ`), because the first reading of the public sources rested on one source or on reasoning. For each: what a second, independent source says, whether it agrees, the grade that follows, and the smallest test whose result differs between the alternatives. The rules come from [tiled surfaces](r300-tiling.md), [points](r300-points.md) and [the R420 delta](r420-delta.md).

**Grades.** *established*: stated by an AMD document or read in full in the named public file. *software expectation*: what a public driver writes or relies on, never a statement about silicon. *inferred*: reasoned, reason given. *approximation*: a stand-in a model may use, limit named. *unknown*: no public source states it. Nothing here is a capture of silicon.

**What a test can show.** No hardware is available to this project, so no test below settles a silicon question. Each one runs on a model and tells which alternative that model implements. Its value is that the alternatives give different, easily decoded outputs, so a model author who picks one can prove the pick and anyone with a card can run the same program. A rule stays *unknown* or *inferred* until such a run exists.

**Sources.**

- AMD *Radeon R3xx 3D Register Reference* rev 1.0 (cited "R3xx p. N"), *Radeon R5xx Acceleration* rev 1.5 (cited "R5xx p. N"), *M56 Register Reference Guide* rev 0.03o (cited "M56 p. N", an R5xx-generation part) and *RS690 ASIC Family Register Reference Manual* rev 3.00o (cited "RS690 p. N"). Page numbers are the printed ones.
- Mesa tag `mesa-26.2.4` (commit `96cb43121031`), `src/gallium/drivers/r300/`, `src/amd/common/ac_guardband.[ch]`, `src/mesa/main/points.c`, `src/util/macros.h`; Mesa history of `r300_texture_desc.c` (commit ids named in the text). Line numbers refer to the tag.
- xf86-video-ati head `f317c8908e87`: `src/radeon_bo_helper.c`, `src/drmmode_display.c`.
- Linux `linux-sn2` commit `eb5ca12536d3551d919e5cb07a8b8eb0c2eafe03`, `drivers/gpu/drm/radeon/`, `drivers/char/agp/`, `include/uapi/linux/pci_regs.h`.
- Routes with no result: libdrm's `radeon_surface.c` (R600 and later only); Linux surface-register code (sets the CPU aperture bits, never computes an address); the public emulator sources held locally (none contains an R3xx or R4xx model, so there is no emulator tiling or point code to compare). No IRIX source was read for this page and no shipped binary was opened for it. Two facts about the shipped IRIX 6.5.30 driver, `usr/X11R6/lib/modules/dri/fglrx_dri64.so` (sha256 `f3342b4598e524338af90dcc208f08f93423ed3c49f19e47feb2bf40c625ef2e`), come from earlier pages that read it and are cited by address: the tiled-address routine at 0x7da320 ([tiled scan-out](../../devices/display/tiled-scanout.md)) and the edge-rule value stored at 0x7d81b0 ([state loaders](../model-contract/r300-stream-state-loaders.md)).

## 1. Summary

| # | Rule | Second source | Agrees | Grade now | Test |
|---|---|---|---|---|---|
| 1 | Odd tile counts: Mesa pads macro-tiled, stride-addressed, non-3D resources to an even count; does the block order depend on the count | Mesa history, X driver pitch alignment, AMD texture chapter | partly | padding: software expectation; dependence: unknown | read-back tables at 1, 3, 4, 5 tiles per row |
| 2 | Sampler macro switch, height test and `>` against `>=` | X driver `RADEONMacroSwitch`, Mesa history, AMD `MACRO_SWITCH` | height yes; R300 `>` yes; R350 conflicts | software expectation | one mip chain, four levels |
| 3 | Z-unit clear: whole micro blocks or exact rectangle | AMD `ZB_CB_CLEAR` text (R3xx and R5xx) | neither is contradicted | untouched part is undefined (established); exact rectangle is an approximation | 5 by 3 corner clear on a sentinel-filled buffer |
| 4 | Which edge is the top of a point | AMD `SC_SCISSOR` vocabulary, Mesa clip-rectangle note | yes, indirectly | inferred | one 2 by 2 point on a pixel centre |
| 5 | Rounding of a vertex-supplied size | AMD point text, R6xx size and rounding fields | no source | unknown (truncate is an approximation) | two fractional sizes |
| 6 | Clamp order when `MIN_SIZE` > `MAX_SIZE` | Mesa's `CLAMP` | not hardware | unknown | two sizes with min above max |
| 7 | Guard-band discard form `\|x\| > adjust * w` | Mesa guard-band code, shared guard-band comment for later AMD parts, R3xx register text | later AMD parts only; boundary no source | form: inferred; boundary: unknown | three centres at and beside the limit, with w of 1 and 2 |
| 8 | GTT address decode | M56 and RS690 text, Linux, AGP command register | formula yes | formula: established for the references, inferred for R300; overlap and enable: unknown | AGP base offset, overlap and enable qtest |

## 2. Rule 1: odd numbers of macro tiles per row

**What Mesa pads to.** `r300_texture_get_stride` rounds the width up to a whole macro tile and then, when the level is macro tiled, the resource is stride addressed and it is not 3D, up to a multiple of **two** macro-tile widths, so an odd count `n` becomes `n + 1` (`r300_texture_desc.c:141-147`; the 3D exclusion is commit `648dfe88f49`, 2026-03-27, "this is intended only for NPOT 2D textures"). Stride addressing (`TXPITCH_EN`) is decided once per resource from its base width, not per level: a non-power-of-two width, or a caller-supplied stride that differs from the width (`r300_setup_flags`, :282-289). So in a mip chain of a non-power-of-two base every macro-tiled level is brought to an even count, including a level one macro tile wide, which becomes two (on R350 and later such a level is macro tiled, rule 2). The test has no bind-flag check, so a render target is padded like a texture. Mesa skips the padding only for a power-of-two width and for a resource whose stride the caller supplies (:116-117); a one-tile level of a power-of-two chain therefore stays at an odd count of 1.

**Second sources.**

| Source | What it says | Agrees with the page's reading |
|---|---|---|
| Mesa commit `0763fb947a3` (2026-02-13) and its merge request | the message blames "flaky rendering/readback in parallel stress runs" with macro-tiled NPOT textures and adds "I was not able to find anything about this in the docs". The same commit deletes the expected-failure and flake lists of the RV410, RV530 and RS740 test-farm boards (391 lines in six files, among them texture tests listed as plain failures), so the farm saw hard failures as well as flakes. No R3xx board is among them | the odd count really misbehaves on those R4xx and R5xx parts, in something that reads or writes a stride-addressed surface. The padding covers every macro-tiled, stride-addressed, non-3D resource, render targets included, so the commit does not say which unit misreads the count or what the hardware does with it |
| xf86-video-ati `drmmode_get_pitch_align`, `drmmode_display.c:2370-2373` | for every tiled pre-R600 surface the pitch is a multiple of `256 / bytes per pixel` pixels, i.e. 256 bytes. Mesa's commit `58b773bd9a4` (2024-03-13) ports it for scan-out. 256 bytes is two macro tiles when the macro tile is 128 bytes wide (32-bit macro and micro) and one when it is 256 bytes (macro only, micro linear) | partly. The X driver gives an even count for the common macro-and-micro case and any count for macro-only, so it does not enforce parity either |
| AMD R5xx p. 13 to 14 | "each row of macro-tiles is aligned to 2K bytes"; micro tiles "are re-ordered within a macro-tile to improve dram locality". Silent on tile counts | no statement either way |
| IRIX 6.5.30 `fglrx_dri64.so` (sha256 `f3342b45...ef2e`), tiled-address routine at 0x7da320, read in full for [tiled scan-out](../../devices/display/tiled-scanout.md) | block index from coordinate bits only; the tile index takes the pitch. It was run on random pitches in a CPU emulator, never on silicon | the formula's coordinate form holds for that routine; whether odd counts were among the random pitches is not recorded there |

**Grade.** The padding rule is a *software expectation* (established as code). The question "does the block order depend on the column and row coordinates, or on the macro tile's index, or is only the sampler's stride-addressed path affected" stays **unknown**: every public tiled-surface path gives an even count except a one-tile power-of-two surface and a caller-supplied stride (the X driver's 256-byte alignment is even only for macro and micro tiling), and the one odd-count failure on record comes from Mesa's test farm on three boards that are not R350s, with the failing unit not named.

**Alternatives.** The formula of [tiled surfaces, section 4.2](r300-tiling.md) uses the tile's column parity (`mbx` bit 3) in block-index bit 5 and its row parity (`mby` bit 3) in bit 4, so byte-offset bits 10 and 9 of a macro tile. A: those two bits come from the column and row coordinates (the formula). B: they come from bits 0 and 1 of the tile's index `t = row * n + col` (a swizzle driven by the tile's address). A and B agree when `n` = 2 (`t0` is the column parity, `t1` the row parity), so the two-tile 64 by 64 surfaces tested so far cannot tell them apart. C: A for colour and depth buffers, but the sampler's stride-addressed path misreads odd counts (what the Mesa commit may be working around; it pads render targets too, so the commit alone does not pick C).

**Cheapest test: a read-back table.** A guest program writes dword `i` at byte `4 * i` of a source and draws it 1:1, nearest, into a linear target, with `TX_OFFSET` = 0xc (macro and micro, 32 bit). The target then holds the address of each texel. Use widths of 1, 3, 4 and 5 macro tiles (32, 96, 128 and 160 pixels) and two tile rows (32 rows), at the pitch the width gives, with `TXPITCH_EN` clear where the width is a power of two and set otherwise. Then the same patterns written as colour buffers and read raw by the CPU, and, for 3 and 5 tiles, the texture read again with `TXPITCH_EN` set at the same pitch.

| Width | A (coordinates) | B (tile index) |
|---|---|---|
| 1 tile | every table equals the formula | differs in tile row 1: offset bit 9 is 0 and bit 10 is 1 where A has 1 and 0 |
| 3 tiles | equals the formula | first difference at tile (row 0, column 2), where B takes the row parity from the column's bit 1 |
| 4 tiles | equals the formula | first difference at tile (0, 2), same reason |
| 5 tiles | equals the formula | first difference at tile (0, 2) |

C gives the A tables for every colour-buffer and depth table and for the textures without `TXPITCH_EN`, and wrong sampler tables only at 3 and 5 tiles with `TXPITCH_EN` set. Under A and B any difference is confined to offset bits 9 and 10 of the tile; a difference elsewhere means a different swizzle. A model's run shows only which alternative the model implements.

## 3. Rule 2: the sampler's macro switch

**Second sources.**

| Source | Rule | Dimensions tested |
|---|---|---|
| AMD R5xx p. 222, `TX_FILTER1.MACRO_SWITCH` (bit 22) | clear = "RV350 mode ... switch to macro-linear when image width is < 8 micro-tiles", so macro tiled at width of 8 micro tiles or more (`>=`); set = switch when width <= 8 | width only |
| Mesa `r300_texture_macro_switch`, `r300_texture_desc.c:74-101` | `>=` (`texdim >= tile`) only when `rv350_mode`, `>` otherwise (:95-100); `rv350_mode = family >= CHIP_R350` (:225, :479). Mesa's family enum runs R300, R350, RV350, ... (`amd_family.h:21-25`), so R300 is strict and R350 and every later R3xx and R4xx part is `>=` | width and height, both required (:237-239 per level, :529-530 for the base level) |
| Mesa history | commit `57a1395ec3f` (2010-02-19) turned macro tiling off when the base level is shorter than a macro tile: "otherwise incorrect rendering occurs (no idea why)"; `a43618fdc4e` (2010-03-27, a bug-tracker report) applied the height test to every mip level of a non-square texture, which had been tested on width alone; `311ab3d468e` (2010-09-25) moved the R350 to the `>=` mode: "MACRO_SWITCH on R350 appears to use the RV350 mode by default" | each change followed an observed failure |
| xf86-video-ati `RADEONMacroSwitch`, `radeon_bo_helper.c:74-93`, called at :252-258 | `width >= tilew && height >= tileh` when `family >= CHIP_FAMILY_RV350`, else strict `>` on both; `tilew` and `tileh` are the micro block times 8; the comment says small pixmaps must not be macro tiled "because samplers automatically switch to macrolinear". Its enum runs R300, R350, RV350, RV380, R420 (`radeon_probe.h:68-72`), so R300 and R350 are strict and RV350 and later `>=` | width and height |

**Agreement.** The height test appears in both public drivers and in no AMD text; the first public use of it was a failure fix on real parts. The X driver carries the same table and the same comment ("See TX_FILTER1_n.MACRO_SWITCH") as Mesa, so it is probably a copy and not a separate observation; Mesa's own height test was added after a visible failure.

Per chip, with both dimensions tested in both drivers:

| Chip | Mesa | X driver | AMD R5xx text |
|---|---|---|---|
| R300 | `>` | `>` | the R3xx guide's `TX_FILTER1` (R3xx p. 51 to 52) ends at bit 14, no `MACRO_SWITCH`; the R5xx set mode is the width-only `>` |
| R350 | `>=` | `>` (R350 sorts below RV350 in its enum) | not stated |
| RV350 and later R3xx, R4xx | `>=` | `>=` | RV350 mode (field clear): width-only `>=` |

R300 and RV350 agree between the drivers. The R350 is the conflict: Mesa puts it in the `>=` group on the strength of a bug fix (commit `311ab3d468e`), the X driver leaves it strict. The R5xx text does not say which chips power up in which mode, and it states the rule on width alone.

**Answer.** The model's rule, width >= 32 and height >= 16 for a 32-bit micro-tiled texture (macro tile 32 by 16), is the `>=` form with both dimensions tested. On an R350 the public drivers disagree (Mesa `>=`, the X driver strict `>`). Unknown: whether the R350 sampler tests height with `>` or `>=`, and whether it tests height at all; it would be settled by an AMD text that states the power-up mode of `TX_FILTER1.MACRO_SWITCH` per chip, or by sampling the mip chain in the cheapest test below on a real R350. Use `>=` (alternative A) as the software expectation.

**Grade.** *software expectation* for "test width and height" (was *unknown*), for R300 `>` and for RV350 and later `>=`; *software expectation* for R350 `>=` too (the X driver disagrees; unchanged). The AMD width-only wording stays an open difference only for a level that is wide enough and too short.

**Cheapest test.** A 128 by 32 ARGB8888 texture, macro and micro tiled, `TX_OFFSET` = 0xc, levels 0 to 3 (128 by 32, 64 by 16, 32 by 8, 16 by 4). Fill each level's memory with its own dword index and sample it 1:1 with the level forced; the result is the level's address table, which is macro-tiled or macro-linear. The macro tile at 32 bits with micro tiling is 32 by 16 pixels.

| Alternative | L0 128x32 | L1 64x16 | L2 32x8 | L3 16x4 |
|---|---|---|---|---|
| A: `>=`, width and height (Mesa for R350 and later; X driver for RV350 and later) | macro | macro | linear | linear |
| B: `>`, width and height (R300 in both drivers; X driver for R350) | macro | linear | linear | linear |
| C: `>=`, width only (AMD wording, RV350 mode) | macro | macro | macro | linear |
| D: `>`, width only (AMD wording, set mode) | macro | macro | linear | linear |

A and D agree on this chain; add a second chain 64 by 32 (levels 64x32, 32x16, 16x8): A gives macro, macro, linear; D gives macro, linear, linear.

## 4. Rule 3: whole micro blocks or exact rectangle in the Z-unit clear

**Second source.** AMD R3xx p. 92 and R5xx p. 279 (`ZB_BW_CNTL.ZB_CB_CLEAR`, the same text in both; R5xx p. 144, section 10.8.4 "CBZB Color Clear", describes the technique and does not carry the sentence below): "Since the Z buffer does not have any write masks in the cache, full micro-tiles need to be written. If a partial micro-tile is touched, then the un-touched part will be unknowns." The Z cache runs in write-allocate mode, with no read-modify-write.

**Agreement.** Neither alternative is contradicted. The text says a touched micro-tile is written whole and that the part of it outside the requested rectangle is **undefined**; it does not say the clear value fills it. An earlier reading took "full micro-tiles need to be written" to mean the clear value lands on every pixel of every touched micro block. The text supports "the block is written, the outside part is undefined", of which the exact-rectangle model is one permitted outcome (the outside part keeps its old contents) and whole-block fill is another.

Mesa never gives the Z unit a partial micro block: the clear width is `align(width, 64)` and the height a whole number of macro-tile rows (`r300_texture.c:1285-1295`), it is used only for whole-surface colour clears, and the Z half is placed on a 2 KiB boundary (`r300_texture_desc.c:296-313`; `r300_blit.c:127-137, 367-378`). Mesa's commit `451a0ddb190` (2010-07-25) says an odd number of macro tiles in Y gave "memory corruption (e.g. broken fonts)", which fits a half rectangle running past the buffer and does not discriminate.

**Answer.** AMD's text says a touched micro block is written whole and the untouched part is undefined, so the Z-unit clear writes at least the pixels of the rectangle. Unknown: whether the hardware fills the rest of each touched block with the clear value or leaves it unchanged. It would be settled by the 5 by 3 corner-clear test below on a real card, or by an AMD text on the Z-cache write path that states the fill; no guest can depend on either result.

**Grade.** *established* that the untouched part of a partly covered micro block is undefined; the exact-rectangle write is an *approximation* that no public software can tell from the hardware. No guest can depend on either choice.

**Cheapest test.** Fill a 64 by 64 ARGB8888 macro and micro tiled colour buffer with a sentinel dword, set up the split clear, and clear a 5 by 3 rectangle at (1, 1) so that it touches 4 by 2 blocks of the Z half.

| Alternative | Pixels changed in the Z half |
|---|---|
| exact rectangle (model) | 15, all inside the rectangle |
| whole 4x2 micro blocks | 32: the rectangle plus the rest of every block it touches, all equal to the clear value |
| hardware as AMD words it | at least the 15; the rest of the 32 hold anything |

Keep the exact rectangle unless a poison fill is wanted for catching guests that rely on it; document the choice.

## 5. Rule 4: which edge is the top of a point

**Second sources.**

- AMD R3xx p. 42, `SC_SCISSOR0` field `YS0` "Upper edge of scissor rectangle" and `SC_SCISSOR1` field `YS1` "Lower edge". The rectangle is inclusive, and the observed 1024 by 768 clear programs `YS0` = 1440 and `YS1` = 1440 + 767, so the upper edge is the smaller y. Mesa's clip-rectangle note, `r300_reg.h:1366`: "the top-left corner of the framebuffer is at (1440, 1440)" for clipping and scissors.
- R3xx p. 36 to 37, `SC_EDGERULE`: the field text and its table disagree on polarity (the prose says a set bit means "in", the table lists the all-zero value as everything in and entry 1 as "HB-out"). The same value, 0x2da49525, is written by Mesa (`r300_context.c:351`, unchanged since the 2004 classic driver) and by the IRIX 6.5.30 `fglrx_dri64.so` (sha256 `f3342b45...ef2e`, routine at 0x7d81b0, [state loaders](../model-contract/r300-stream-state-loaders.md)), so both drivers set `ER_POINT` = 9.

**Agreement.** The hardware's own scissor vocabulary calls the smaller y "upper", which supports reading "horizontal top" as the smaller y; nothing states that `SC_EDGERULE` uses the same word the same way. The polarity contradiction stays.

**Grade.** *inferred* (reason strengthened; polarity of the table against the prose is *unknown*).

**Cheapest test.** One point of size 2 px (`GA_POINT_SIZE` half size 12 at 1/12) at (10.5, 10.5), `ER_POINT` = 9, sample at the pixel centre (`GB_MSPOS` as Mesa writes it). Its edges lie on the sample points of columns 9 and 11 and rows 9 and 11. Pixels drawn:

| Polarity | Top edge | Pixels |
|---|---|---|
| table (set bit = out): left out, right in, top in, bottom out | smaller y (model) | (10,9) (11,9) (10,10) (11,10) |
| table | larger y | (10,10) (11,10) (10,11) (11,11) |
| prose (set bit = in): left in, right out, top out, bottom in | smaller y | (9,10) (10,10) (9,11) (10,11) |
| prose | larger y | (9,9) (10,9) (9,10) (10,10) |

Four distinct sets.

## 6. Rule 5: rounding of a vertex-supplied point size

**Second sources.** AMD R5xx p. 142: the half size is "16b values in 1/12 or 1/16 pixel increments" and per-vertex size is always square. R3xx p. 22: `GA_POINT_MINMAX` is a radius "in subsamples". R3xx p. 23: `GA_ROUND_MODE.GEOMETRY_ROUND` is "for geometry (XY)". R6xx `PA_SU_POINT_SIZE` and `PA_SU_POINT_MINMAX`: radius as 12.4 fixed point; `PA_SU_VTX_CNTL.ROUND_MODE` controls "X,Y coordinates" only. Mesa converts every register size with `(int)(f * 6.0) & 0xffff` (`r300_state_inlines.h:18`), which truncates, and never writes the size multiplier of the point-sprite state vector.

**Agreement.** None of them states how the chip turns the vertex float into subsamples. The rounding fields are for position. Mesa's truncation is for values the driver itself packs.

**Grade.** *unknown*; truncation stays an *approximation* (it matches the register path).

**Cheapest test.** A GLES program whose vertex shader writes `gl_PointSize`, a vertex on a pixel corner (integer x), viewport scale 1, minimum 0 and a large maximum. Half sizes 6 units or less cover one column, more than 6 cover two (the sample at 0.5 pixel is exactly on the edge at 6, and the tie rule puts it out on the left). Draw sizes 1.0667 (6.4 units) and 1.1 (6.6 units).

| Alternative | 6.4 units | 6.6 units |
|---|---|---|
| truncate (model) | 1 column | 1 column |
| round to nearest | 1 column | 2 columns |
| no rounding (exact subsamples) | 2 columns | 2 columns |

## 7. Rule 6: clamp order when `MIN_SIZE` exceeds `MAX_SIZE`

**Second source.** AMD R3xx p. 22 and R5xx: "minimum and maximum point and sprite sizes for per vertex size specification"; no word on order. Mesa never programs min above max. Its software clamp of a GL point size, `CLAMP(size, min, max)` (`points.c:42`; `st_atom_rasterizer.c:236`), is `x > min ? (x > max ? max : x) : min` (`macros.h:375`), which for min above max gives min when `x <= min` and max otherwise. That is a driver convention, not a statement about the chip.

**Grade.** *unknown*. Three behaviours are plausible, and a model may pick any, documented.

**Cheapest test.** `GA_POINT_MINMAX` min 60, max 30 (radius 5 and 2.5 pixels), vertex sizes 2 and 20 pixels, read the diameter of each.

| Alternative | size 2 | size 20 |
|---|---|---|
| min first, then max: `min(max(v, MIN), MAX)` (model) | 5 px | 5 px |
| max first, then min | 10 px | 10 px |
| Mesa's `CLAMP` | 10 px | 5 px |

## 8. Rule 7: the guard-band discard form

**Second sources.**

- Mesa `r300_update_guardband_state`, `r300_state.c:59-156`: the discard value is `1 + distance / (2 * scale)` per axis, one plus the half point size over the viewport half-extent, capped at the guard band; the zero-distance case resets to 1.0 (:68-78). The function only computes the register value. It has no test of a primitive against it, and nothing in it mentions the point's centre.
- Mesa `ac_guardband.h:12-27`, the shared code for later AMD parts whose registers descend from these: the discard fields are "clip-space X and Y distance from (0, 0)"; triangles use 1, "exactly the edge of the viewport", points and lines use 1 plus the half size "because point and line culling is done against the point or line center"; a primitive "fully outside the rectangle boundary" is culled and one partly outside is kept. This is the only statement of a centre test, and it is about those later parts.
- R3xx p. 72 to 73: `VAP_GB_*_DISC_ADJ` "should be set to 1.0 for no guard band".

**Agreement.** Mesa's R300 code and the R3xx text agree on the value (1.0 is the viewport edge, a larger value widens it by the half size) and say nothing about the test. The later-AMD comment supplies a centre test against that value, which is the form `|x| > adjust * w`, and Mesa's choice of a half-size margin only makes sense under it. Carrying that form to the R300 is a reading of a later part's text, not a statement about the R300. None of the sources states whether the comparison is strict, or whether `w` or its magnitude is used for a negative `w`.

**Answer.** The test the model uses is: a point or line primitive is discarded when its centre lies outside the viewport widened by the discard adjust, that is `|x| > adjust * w` and the same for y with the vertical adjust (adjust 1.0 is the viewport edge). Unknown: whether the comparison is strict or non-strict at the boundary, and whether a negative `w` uses `w` or its magnitude. It would be settled by an AMD text on the vertex clip stage that states the compare, or by the three-centre test below on a real card. A model picks strict `>` and documents the choice.

**Grade.** The form: *inferred* (supporting context: the shared later-AMD comment and Mesa's margin formula; no R3xx source states the test). The boundary (`>` or `>=`) and the sign of `w`: *unknown*.

**Cheapest test.** A 64 by 64 viewport (scale 32), `VAP_GB_HORZ_DISC_ADJ` = 1.25 (limit at pixel x = -8), a 40-pixel vertex-sized point whose centre is placed at x = -7.5, -8.0 and -8.5, and the same three with clip `w` = 2 (clip x = 2 * ndc).

| Alternative | -7.5 | -8.0 | -8.5 |
|---|---|---|---|
| centre against `adjust * w`, strict `>` (model) | drawn | drawn | culled |
| same, `>=` | drawn | culled | culled |
| point's extent, not its centre | drawn | drawn | drawn (columns 0 to 11 still visible) |

A form that ignored `w` would cull all three `w` = 2 draws (clip x about -2.5 against a limit of 1.25); the multiply-by-`w` form gives the `w` = 1 pattern for both values of `w`.

## 9. Rule 8: the GTT address decode

**Second sources.**

| Point | Source | Says |
|---|---|---|
| card address and bus address | M56 p. 2-3, `MC_AGP_LOCATION` and `AGP_BASE`: "the address sent to the AIC = requested address - AGP_START + AGP_BASE_ADDRESS"; the start must be on a 4 MB boundary and `AGP_BASE` bits 21:0 are zero. RS690 p. 2-257 to 2-258 says the same ("a relative address is formed by stripping off MC_AGP_START ... AGP_BASE_ADDR is added"). Linux sets `agp_base` to the bridge's aperture base, `gtt_start = agp_base` (`radeon_agp.c:337-339`) and writes `MC_AGP_LOCATION` start and top shifted by 16 and `AGP_BASE` (`r300.c:1344-1349`, `r100.c:3868-3875`) | the card address equals the bus address exactly when `AGP_BASE` equals the window start, which is what Linux programs |
| window absent | M56 p. 2-3: "if the Start is specified to be higher than the Top, then the AGP Aperture will be non-existent and all addresses will be the PCI and/or Frame Buffer". Linux writes 0x0fffffff, `AGP_BASE` 0 without AGP (`r300.c:1351-1353`) | start above top is an empty window; an address outside both windows goes to the PCI side |
| overlap | none states which window wins. Linux treats an overlap of VRAM and GTT as an error to avoid: it limits VRAM when it would reach the GTT window (`radeon_device.c:579-583`) and places the GTT beside VRAM (`radeon_gtt_location`, :604) | unknown |
| AGP enable | `PCI_AGP_COMMAND_AGP` (bit 8 of the command word at offset 8 from the AGP capability, `pci_regs.h:287-290`; "allow processing of AGP transactions", `pci_regs.h:290`) in the card's AGP capability. Linux writes the command word to every AGP capability (`agp_device_command`, `generic.c:767-786`); the SGI bridge driver sets `AGPSTAT_AGP_ENABLE` itself after the rate, because the bridge has no capability, and says the rate must not change while the bit is set (`sgi-agp.c:80-111`) | the driver sets the bit before any use of the aperture; what the card does with a window access while it is clear is unknown |

M56 and RS690 are later parts and reach the registers through an indirect port; the R3xx guide has no entry for `MC_AGP_LOCATION` (0x14c), `AGP_BASE` (0x170) or `AGP_BASE_2` (0x15c). Linux uses the same fields at those offsets on the R300 and R420.

**Grades.** The formula `bus = card - AGP_START + AGP_BASE`: *established* for M56 and RS690, *inferred* for R300 and R350 (same fields, same driver code). Equality of card and bus address under Linux: *software expectation*. Overlap: *unknown*. The AGP-enable effect on the card: *unknown*; that the driver sets it first: *software expectation*.

**Cheapest test (qtest, no Mesa).** Program the bridge's table with a page permutation, `MC_FB_LOCATION` and `MC_AGP_LOCATION` as Linux does, then run one clear of a small buffer placed at window start + 0x1000:

| Case | Setup | Alternative result |
|---|---|---|
| base offset | `AGP_BASE` = window start + 4 MB | by the formula the bridge sees bus address start + 4 MB + 0x1000; if card equals bus the bridge sees start + 0x1000. The page the pixels land in differs |
| overlap | window start inside the frame buffer range | frame-buffer wins: pixels in board memory; window wins: through the bridge; refused: nothing drawn |
| enable | the same draw with the card's AGP command bit 8 clear and then set | decode ignores the bit: same pixels both times; decode needs it: nothing in the first |
| empty window | start above top (Linux's non-AGP value) | board-memory or refused, never through the bridge |

## 10. What changed on the other pages

- [Tiled surfaces](r300-tiling.md): sections 4.4, 5.3, 6.2 and 9 now carry the padding rule's scope, the height test's two sources, and the undefined part of a partly covered micro block.
- [Points](r300-points.md): sections 3 and 8 carry the grades for the top edge, the clamp order, and the discard form (inferred, as before).
- [The R420 delta](r420-delta.md): the location-register row points at the AGP window formula and its grade.

## 11. Not done

- No fetched bug-tracker page: the report behind Mesa's per-level macro switch change was not read, and the merge request's discussion thread needs a login.
- The GL specification's statement about a minimum size above the maximum was not checked.
- Whether the shipped IRIX driver programs a non-zero `AGP_BASE` or an overlapping window is not known; its routines were not read for this page.
- No run of any test above on any model was made for this page.
