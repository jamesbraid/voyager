# ga: geometry assembly (primitive set-up) registers

The geometry assembly unit (GA) of the R3xx-class FireGL chips (R300 in the FireGL X1, R350 in the X2) turns the vertex assembler's output into points, lines and triangles for the raster pipes. Other names: the setup engine front end, "GA_*" in the public headers and AMD's register reference, point and line set-up, texture stuffing, "geometry assembler". It holds the point and line size and stipple controls, the colour shading method, the polygon mode, the rounding mode and the engine's 3D soft reset. In the IRIX 3D driver the routines `__R300InitRegs`, `__R300UpdateHWState`, `__R300LoadContext`, `__R300UpdatePointState` and `__R300AccumClear` write these registers; Linux and Mesa use the same names.

The register map is [registers.toml](registers.toml); [registers.md](registers.md) is the generated table. `GA_SOFT_RESET` (0x429c) sits in the display unit's tables. Facts every 3D unit shares (access widths, bring-up through the ring, interrupts, byte order, stall rules) are in [cp](../cp/README.md).

Grades follow [AGENTS.md](../../AGENTS.md) section 5. **Established** means AMD's *Radeon R3xx 3D Register Reference* rev 1.0 (2008-02-25, "R3xx") or *Radeon R5xx Acceleration* rev 1.5 (2010-06-08, "R5xx") states it. A whole IRIX routine read establishes what the routine does; for what the chip does it is only **inferred**. R5xx notes are **inferred** for the R300 and R350 unless R3xx says the same. Public Linux or Mesa code is **established** only for what that driver does, not for what the chip does.

## What the unit does

- **Points.** Every point becomes a parallelogram with a width and a height. `GA_POINT_SIZE` holds the half height (15:0) and half width (31:16) in subpixels (1/12 pixel; 1/16 when `GB_TILE_CONFIG.SUBPIXEL`, bit 16, is set, R3xx page 31), so the least size is 1/6 pixel. A size supplied per vertex (`VAP_OUT_VTX_FMT_0` bit 16) is square and clamped to `GA_POINT_MINMAX` (min 15:0, max 31:16). Established (R3xx page 22, R5xx 10.7.1).
- **Texture stuffing.** The unit can replace a texture coordinate set with its own values: replicate the vertex's, point texture (`GA_POINT_S0`, `T0` at the lower-left corner and `S1`, `T1` at the upper-right; AMD does not say which way "lower" points in window coordinates, and Mesa and the IRIX driver both treat it as the larger window y, **established**, [points](../../software/linux-sn2/r300-points.md#1-summary)), or stipple and antialiasing coordinates for lines and polygons. `GB_ENABLE` bits 0, 1 and 2 switch stuffing for points, lines and triangles. A texture set is active in either of two cases: its stuff option is Replicate and the vertex format (`VAP_OUT_VTX_FMT_1`) enables it, or its stuff option is PointTexture or StippleAA, with no condition on the vertex format (R5xx 10.7.5, which states the second case without one). Established as AMD text for the R5xx; **inferred** for the R300 and R350, because the R4xx changed line stipple and the set-up unit's texture stuffing (R5xx 1.4) and the R3xx guide gives only the `GB_ENABLE` bits.
- **Lines.** `GA_LINE_CNTL.WIDTH` is the half width in subpixels (16.0), `END_TYPE` (17:16) is horizontal, vertical, square or computed (perpendicular). `GA_LINE_S0` and `GA_LINE_S1` are the s coordinates at the two ends of an antialiased line; stipple uses t; the third coordinate is stuffed with 1.0 to mark a line texture. `GA_LINE_STIPPLE_CONFIG` has `LINE_RESET` (1:0: none, per line, per packet) and `STIPPLE_SCALE` (31:2, a 30-bit float); `GA_LINE_STIPPLE_VALUE` is the stipple accumulator in subpixels: the register field is 31:0 but only the low 24 bits are used (R3xx page 21). Established for the register fields (R3xx pages 20 to 22); the stuffing of the third coordinate and the stipple accumulation rule are from R5xx 10.7.2 and 10.7.3 and **inferred** for the R300 (R4xx changed line stipple, R5xx 1.4); the R3xx guide's page 21 gives the accumulator's units, width and reset types but neither the third-coordinate stuffing nor the counting rule, so an AMD R3xx statement of them or a measurement would settle them.
- **Polygons.** `GA_POLY_MODE`: `POLY_MODE` 0 renders triangles, 1 sends two sets of primitives (dual mode); `FRONT_PTYPE` (6:4) and `BACK_PTYPE` (9:7) pick points, lines or triangles. A stippled polygon gets a 3D stuffed texture whose third component is 2.0. `GA_TRIANGLE_STIPPLE` shifts the screen position by `X_SHIFT` (3:0) and `Y_SHIFT` (19:16) before conversion to float.
- **Colour and fog.** `GA_COLOR_CONTROL` gives each of four colour slots its RGB and alpha shading: 0 solid fill colour, 1 flat, 2 Gouraud, and `PROVOKING_VERTEX` (17:16). `GA_SOLID_RG` holds red in bits 31:16 and green in 15:0, and `GA_SOLID_BA` holds blue in bits 31:16 and alpha in 15:0, each as an S3.12 value (R3xx page 24). `GA_FOG_SCALE` and `GA_FOG_OFFSET` are 32-bit floats.
- **Conversion.** `GA_OFFSET` adds X (15:0) and Y (31:16) offsets after conversion to floating point. `GA_ROUND_MODE`: `GEOMETRY_ROUND` (1:0) and `COLOR_ROUND` (3:2) pick truncate (0) or round to nearest (1); `RGB_CLAMP` (4) and `ALPHA_CLAMP` (5) pick clamp to [0, 1] or to [-7.9999, 7.9999].
- **`GA_ENHANCE`.** `DEADLOCK_CNTL` (bit 0) prevents the vertex interface deadlocking on the GA side; `FASTSYNC_CNTL` (bit 1) enables fast switching between register writes and primitives. Established (names and effect as AMD text); when software needs them is **unknown**.

## Register map

The 21 registers in [registers.toml](registers.toml) are the GA block, 0x4200 to 0x4298, from the R3xx reference (grade established; the reset column holds AMD's default, inferred for these boards, see below). `GA_ENHANCE` bits 3:2 are not in that reference and are inferred from the R5xx guide (`REG_READWRITE` and `REG_NOSTALL`, R520 and later; effect on these chips unknown, settled by an AMD R3xx or R5xx statement covering R300 or R350). Linux and Mesa agree on every offset.

## Reset values

- **From AMD's default column** (**established** as AMD text, **inferred** for these boards): every GA field is 0x0, including `GA_COLOR_CONTROL`, `GA_ROUND_MODE` (truncate, clamp to [0, 1]), `GA_POLY_MODE`, `GA_POINT_*`, `GA_LINE_*`, `GA_OFFSET`, `GA_FOG_*`, `GA_SOLID_*`, `GA_ENHANCE`. The TOML carries these as reset 0 with grade inferred; the R5xx guide's default for `GA_ENHANCE.FASTSYNC_CNTL` is 1, so that bit's reset differs between the two guides and the R3xx one is used here.
- **`GA_SOFT_RESET`** is 0x0 in the default column of R3xx page 24, and the same page's description says "def 256" for the reset length in cycles, so AMD's own text disagrees with itself; which one the reset state holds is **unknown**. No held software depends on it: IRIX and Linux write a count whenever they use the register ([Reset](#reset-ga_soft_reset)), and Mesa only names it. An AMD document stating the reset state, or a read on a real R300 before any software writes the register, would settle it.
- **Not a reset value.** `GA_OFFSET` and the two registers after it are zero-filled by the IRIX state initialiser, and a clear draws with a one-point size, so a read after the IRIX 3D stack has run shows its values, not reset ([What IRIX does](#what-irix-does)).

## What IRIX does

- **Attach.** The kernel writes `GA_SOFT_RESET` = 0x400 between two writes of `GB_TILE_CONFIG` = 0x17 ([attach](../display/board-attachment.md#first-register-writes-at-attach)). **Established.**
- **State initialiser** `__R300InitRegs`: first packet zero-fills `GA_OFFSET` and the next two registers (0x4290, count 3) ([state loaders](../../software/model-contract/r300-stream-state-loaders.md#__r300initregs-0x7d81b0)). **Established.**
- **Per-draw state** `__R300UpdateHWState` and `__R300LoadContext` write `GA_POLY_MODE`, `GA_LINE_CNTL`, `GA_ROUND_MODE`, `GA_TRIANGLE_STIPPLE`, `GA_LINE_STIPPLE_CONFIG`, `GA_LINE_STIPPLE_VALUE`, `GA_LINE_S0`, `GA_LINE_S1`, `GA_COLOR_CONTROL`, `GA_FOG_*`, `GA_SOLID_RG`, `GA_SOLID_BA`, `GA_POINT_*` from shadow words; `GA_OFFSET` is written `(0x7c80 - 12 * w) & 0xffff` where `w` is a hardware-context width word ([state loaders](../../software/model-contract/r300-stream-state-loaders.md#__r300updatehwstate-0x7cf5a0)). **Established** for the routines read.
- **Points and clears.** `__R300AccumClear` builds `GA_POINT_SIZE` as `(trunc(width * d / 2) & 0xffff) << 16 | (trunc(height * d / 2) & 0xffff)` with `d` the subpixel denominator (12, always after drawable set-up), draws one point at the buffer's centre; `__R300UpdatePointState` writes both halves from one word and `GA_POINT_MINMAX` from two ([points page](../../software/linux-sn2/r300-points.md#7-what-the-irix-driver-does-where-it-settles-a-rule)). **Established** for the routine read, truncation grade as on that page.
- **`GA_ENHANCE`** is written by `__R300LoadContext` (0x7d5270, header 0x109d, `lw` of the shadow at 0x7d5618) in the GL module, not at attach. The shadow (context +0x54fc4) is set once, to 2, by `__R300InitRegs` (0x7d81d8) and no other store to it exists in `fglrx_dri64.so`, so IRIX writes 2: `FASTSYNC_CNTL` (bit 1) set and `DEADLOCK_CNTL` (bit 0) clear. **Inferred** (a constant-offset scan of the module's stores, not a read of the whole routine; a store through a computed offset was not traced). Linux writes 3 at ring start ([errata](#errata-and-driver-workarounds)), so IRIX leaves the deadlock-prevention bit off.

## Bring-up sequence and ordering

Writes to the GA go through the ring like the other raster registers ([bring-up](../cp/README.md#bring-up-through-the-command-processor)). The ordering rules that bear on the GA:

- **`GA_ROUND_MODE`** is written once while the pipe is idle and not changed after: switching can occur mid-primitive and cause visual anomalies (R5xx 10.4.2). Established as AMD text.
- **Soft reset** (below): `GA_SOFT_RESET` >= 0x100 after a pipe-configuration change, >= 0x200 for a full raster reset.
- **Every 3D operation must end with a register write to the scan converter or a later block**, or the pipe never shows idle (`GA_BUSY` stays set) ([cp](../cp/README.md#timing-and-ordering-of-3d-register-writes)).
- **Non-textured, non-coloured primitives.** The pipe always rasterises at least one 2D texture and one colour; `RS_COUNT` has a baseline of 1; for no colour and no texture set the vertex formats to none and `RS_COUNT` to 0, and the rasterised values are wrong, so the shader must ignore them (R5xx 10.2.2).

## Reset: `GA_SOFT_RESET`

`GA_SOFT_RESET` sets the number of cycles reset is asserted and also soft-resets the colour buffer (R3xx page 24). **Established.** AMD's full raster reset (R5xx 10.2.1): reset the GA through the RBBM if it is not idle (this deletes pending register reads and writes), then write `GA_SOFT_RESET` with 0x200 or more. The reset loses all 3D state except the GA and SU blocks; shadow values are not reset; idle returns after 0x200 plus about 64 cycles; a larger count (to 16 bits) gains nothing. For a pipe-configuration change the value is 0x100 or more, then wait about 1 ms and check the GA idle bit (R5xx 10.4.1). `GB_TILE_CONFIG` is not affected by this reset. IRIX writes 0x400, which satisfies both rules. **Inferred** for the R300 and R350 (the notes are from the R5xx guide). Linux's first radeon modesetting code writes 0x200 when the vertex assembler or GA stays busy after an RBBM soft reset (`r300_ga_reset` in `drivers/gpu/drm/radeon/r300.c`, Linux at 981a2edd1922; **established** for that driver). What a count below 0x100 does is **unknown**: the R3xx guide calls the field a length in cycles, the R5xx guide gives only the 0x100 and 0x200 sequences, and no held software writes less (IRIX 0x400, Linux 0x200). An AMD statement of the reset length needed to clear the pipe, or a measurement on a real R300, would settle it.

## Interrupts, DMA and byte order

The GA raises no interrupt and masters no bus (**inferred**: none of the 21 registers in the block has an interrupt or DMA field). The registers are 32-bit little-endian words, accessed as 8, 16 or 32 bits (R3xx) and by IRIX as 32 bits ([byte order](../cp/README.md#byte-order), [interrupts](../cp/README.md#interrupts)). The unit has no byte-swap control (**inferred**: no swap field in the block). Geometry arrives in the vertex assembler's format; swap control for vertex fetch is in [vap](../vap/README.md#byte-order).

## Error behaviour

No register reports an error. Invalid values: `GA_POLY_MODE.POLY_MODE` 2 and the `PTYPE` values 3 to 7 are reserved; the result of using them is **unknown**; no held AMD text gives it, so an AMD statement or a measurement would settle it. Changing `GA_ROUND_MODE` mid-primitive gives visual anomalies (AMD). A line whose start and end have the same 1/12 or 1/16 pixel position but different subpixel positions can hit pixels twice or miss them ([errata](#errata-and-driver-workarounds)).

## Timing and ordering

Covered in [bring-up and ordering](#bring-up-sequence-and-ordering) and in [stalls on 3D register writes](../cp/README.md#timing-and-ordering-of-3d-register-writes). The GA registers are not on AMD's stall lists; they are ordered with the primitives that follow them in the stream (**inferred**).

## Revision differences

R300 and R350 have the same GA block in the public drivers, established as what those drivers write; that the silicon matches is **inferred** ([cp](../cp/README.md#revision-differences)). The R5xx guide adds `GA_FOG_STUFF`-type state through `GB_SELECT` (fog stuffed into a texture component, first active texture only) and the `GA_PERF` selectors; those are R5xx and not part of this unit's registers. RV350 and later add 8x8 Z plane equations (`GB_Z_PEQ_CONFIG`); the GA and the Z buffer must agree on the plane format ([zb](../zb/README.md#revision-differences)).

## Pixel formats and arithmetic

- **Numeric formats.** Colours are S3.12 in `GA_SOLID_*` and convert to the pipe's colour format after clamping; geometry is converted from 32-bit float to the subpixel grid (1/12 or 1/16) by truncation or round to nearest per `GA_ROUND_MODE`. Established as AMD text for the fields.
- **Which rounding the silicon uses for a per-vertex point size** is **unknown**; Mesa and IRIX both truncate `size * 6` before programming a register size ([points](../../software/linux-sn2/r300-points.md#2-point-size)). No shipped software depends on the exact rule; an AMD document defining the point-size conversion would settle it.

## Algorithms

- **Point covers** the pixels whose centres lie inside the rectangle; tie handling is the scan converter's edge rule `ER_POINT` ([sc](../sc/README.md#algorithms), [points](../../software/linux-sn2/r300-points.md#3-which-pixels-a-point-covers)).
- **Clears and blits** draw one rectangular point the size of the surface, with window coordinates and the vertex clip off ([points](../../software/linux-sn2/r300-points.md#1-summary)). **Established** (Mesa); IRIX's `__R300AccumClear` also draws one point ([What IRIX does](#what-irix-does)).
- **Line and polygon stipple, antialiased line coordinates** follow the stuffing rules above; the stipple accumulation continues even with texture stuffing off (R5xx 10.7.3).

## Errata and driver workarounds

- **Line rendering with subpixel precision** (R5xx 10.9.4): the hardware can pick the wrong dominating direction when the start and end X have the same 1/12 or 1/16 pixel value but different subpixel values, giving double hits or gaps. Work-around: render lines without subpixel precision. Established as AMD text for the R5xx; **inferred** that the R300 behaves the same; no R3xx text says so. Hardware-only: only a measurement on a real R300, or an AMD R3xx errata note, settles it.
- **Facing bit with polygon mode** (R5xx 10.9.1): lines and points from a polygon-mode triangle are always front-facing in the scan converter; back- and front-face culling still works. The note names R4xx and R5xx only ("just as R4xx"); it does not name the R300 or R350, and the R3xx register reference has no text on the facing bit, so whether the R300 and R350 have the same limit is **unknown**. The R5xx works around it with a perf-select mode (`SU_PERF.PERF3_SEL` all ones); no such mode is listed for the R3xx. It would be settled by an AMD R3xx or R4xx programming or errata note on the facing bit (none held; the Library has no AMD R3xx programming guide), or by a measurement on a real R300, which is hardware-only.
- **Raster reset after a hang** and the `GA_SOFT_RESET` count: see [Reset](#reset-ga_soft_reset).
- **Linux** writes `GA_ENHANCE` = 0x3 (`DEADLOCK_CNTL` and `FASTSYNC_CNTL`) from the kernel's ring start on the R300, R350 and R420 alike, and the R420 sets bits 3:2 as well before that (established, `r300_ring_start`, `r420_pipes_init`; [R420 delta](../../software/linux-sn2/r420-delta.md#12-what-mesas-stream-changes)); its packet checker refuses user writes to the register. The one other GA recovery step found is the soft reset of a stuck pipe in older Linux ([Reset](#reset-ga_soft_reset)).

## Board wiring

Not applicable: the unit is inside the chip and has no pins.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence and ordering](#bring-up-sequence-and-ordering) |
| interrupts | [Interrupts, DMA and byte order](#interrupts-dma-and-byte-order) (the unit has no interrupt source of its own; the chip-wide sources are in [cp interrupts](../cp/README.md#interrupts)) |
| DMA and descriptor formats | [Interrupts, DMA and byte order](#interrupts-dma-and-byte-order) (the unit masters no bus; the chip-wide DMA is in [cp DMA](../cp/README.md#cp-dma-descriptors)) |
| byte order | [Interrupts, DMA and byte order](#interrupts-dma-and-byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [What IRIX does](#what-irix-does) |
| pixel formats and arithmetic | [Pixel formats and arithmetic](#pixel-formats-and-arithmetic) |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](../cp/README.md#board-wiring) (the unit is inside the chip and has no pins of its own) |

Checklist: complete

## Cold read

Last read at cdb1b6d60947 on 2026-12-24: 4 gaps fixed, 2 hardware-only, 9 model approximations listed below. Partial: whether `GA_SOFT_RESET`'s reset state is 0x0 or 256 (R3xx page 24 gives both); what a `GA_SOFT_RESET` count below 0x100 does.

- Counts below 0x100 are ignored (QEMU `rust/ati-r300/src/cp.rs`); the page calls their effect unknown.
- `GA_ENHANCE` is stored with no effect (`rust/ati-r300/src/state.rs`; only bits 3:0 are kept on the R420); the page calls the effect of bits 3:2 unknown.
- Per-vertex point size is truncated to subpixels (`rust/ati-r300/src/prim.rs`, `vertex_half`); the page calls the rounding unknown.
- Per-vertex point size is raised to the minimum, then capped at the maximum (`prim.rs`); the page gives no order.
- Register-size conversions use a 1/16 grid for both 1/12 and 1/16 settings (`rust/ati-r300/src/pipeline.rs`, `subpixels`); the page gives 1/12 as the default.
- `GA_ROUND_MODE` is never read; register sizes and vertex positions round to nearest whatever `GEOMETRY_ROUND` holds, where the page gives truncation as the reset value.
- Stipple registers are never read: lines with line texture stuffing are refused (`rust/ati-r300/src/engine.rs`), and stippled triangles draw unstippled without a refusal.
- Lines are drawn from their exact ends; the page's R300 subpixel dominant-direction erratum is not reproduced (`prim.rs`, `line`).
- A 3D soft reset completes at once, with no idle delay for 0x200 plus about 64 cycles or the 1 ms check (`rust/ati-r300/src/state.rs`, `reset_3d`).
