# rb3d: 3D colour buffer registers

The 3D colour buffer unit (RB3D, called "CB" in AMD's register reference) of the R3xx-class FireGL chips (R300 in the FireGL X1, R350 in the X2) is the last stage of the 3D pipe: blending, dithering, the raster operation, colour compare, write masks, the destination cache, up to four simultaneous render targets, antialiasing sample storage and the resolve pass. Other names: "RB3D_*" in the public headers, the colour buffer, destination cache, "CB". The colour mask registers `RB3D_CMASK_*` carry Mesa names only. In the IRIX GL module `__R300UpdateHWState`, `__R300LoadContext`, `__R300ClearCMask`, `__R300BltData`, `__R300AccumClear`, `__R300WriteCmaskEnableRegistersAbort` and `__R300ResolveMultisampledColorBuffer` write them.

The register map is [registers.toml](registers.toml); [registers.md](registers.md) is the generated table. Colour formats, tiling and write rules have their own pages: [formats, colour buffer](../../software/linux-sn2/r300-formats.md#2-colour-buffer), [tiling](../../software/linux-sn2/r300-tiling.md), [compression, colour mask](../../software/model-contract/r300-engine-facts.md#4-compression-hyper-z-z-mask-and-colour-mask). Shared facts (bring-up through the ring, interrupts, byte order, stall rules) are in [cp](../cp/README.md).

Grades follow [AGENTS.md](../../AGENTS.md) section 5. **Established** means AMD's *Radeon R3xx 3D Register Reference* rev 1.0 (2008-02-25, "R3xx") or *Radeon R5xx Acceleration* rev 1.5 (2010-06-08, "R5xx") states it. A whole IRIX routine read is only a **software expectation**. **Software expectation** is public Linux or Mesa code.

## What the unit does

- **`RB3D_CCTL`** (0x4e00): `NUM_MULTIWRITES` (6:5: a quad is replicated to 1 to 4 buffers; only 1 processes the end-of-packet command), `CLRCMP_FLIPE_ENABLE` (7: the Rage128 compare-and-flip colour compare, so 3D data is not chroma-keyed away), `AA_COMPRESSION_ENABLE` (9; the cache must be empty before changing it). Bit 10 is reserved "set to 0" in the R3xx table; the R5xx names it `CMASK_ENABLE`. Established.
- **Blending.** `RB3D_BLENDCNTL` (0x4e04): `ALPHA_BLEND_ENABLE` (0), `SEPARATE_ALPHA_ENABLE` (1: use `RB3D_ABLENDCNTL` for alpha), `READ_ENABLE` (2, reset 1: read the destination when blending), `DISCARD_SRC_PIXELS` (5:3: 0 off; 1 alpha 0; 2 colour 0; 3 both 0; 4 alpha 1; 5 colour 1; 6 both 1), `COMB_FCN` (14:12: add and clamp, add, subtract dst from src with or without clamp, min, max, subtract src from dst with or without clamp), `SRCBLEND` (21:16) and `DESTBLEND` (29:24) selecting a D3D-style blend factor. `RB3D_ABLENDCNTL` (0x4e08) is the same for alpha. `RB3D_CONSTANT_COLOR` (0x4e10) is the constant factor (blue 7:0, green 15:8, red 23:16, alpha 31:24). Established.
- **Write control.** `RB3D_COLOR_CHANNEL_MASK` (0x4e0c, reset 0xf: blue 0, green 1, red 2, alpha 3; with all used channels off the unit discards every quad), `RB3D_COLOR_CLEAR_VALUE` (0x4e14: the clear colour used when the mask is 0), `RB3D_ROPCNTL` (0x4e18: `ROP_ENABLE` bit 2, off forces ROP2 0xC; `ROP` 11:8 the GDI ROP2 code, replicated into two nibbles to make the ROP3), `RB3D_CLRCMP_FLIPE` (0x4e1c), `RB3D_CLRCMP_CLR` (0x4e20) and `RB3D_CLRCMP_MSK` (0x4e24). `RB3D_DITHER_CTL` (0x4e50): `DITHER_MODE` (1:0) and `ALPHA_DITHER_MODE` (3:2): 0 truncate, 1 round, 2 lookup-table dither. Established.
- **Surfaces.** `RB3D_COLOROFFSET0` to `3` (0x4e28, bits 31:5) and `RB3D_COLORPITCH0` to `3` (0x4e38): `COLORPITCH` (13:1, pitch of buffer 0), `COLORTILE` (16: macro tiling), `COLORMICROTILE` (18:17: 0 linear, 1 microtiled, 2 square-microtiled, 16-bit only), `COLORENDIAN` (20:19: none, word, dword, half-dword swap) and `COLORFORMAT` (24:21; reset 6, ARGB8888). Formats: 3 ARGB1555, 4 RGB565, 6 ARGB8888, 7 ARGB32323232, 9 I8, 10 ARGB16161616, 11 and 12 packed YUV 4:2:2 (VYUY, YVYU), 13 UV88, 15 ARGB4444; the others are reserved. Established.
- **Cache.** `RB3D_DSTCACHE_CTLSTAT` (0x4e4c): `DC_FLUSH` (1:0, 2 or 3 flushes dirty 3D data), `DC_FREE` (3:2, 2 or 3 invalidates tags), `DC_FINISH` (4: send a finish signal to the CP after the operation); both set purges. Unpipelined except when `DC_FINISH` and `DC_FREE` are both clear. Established.
- **Colour mask (Cmask) RAM** (`RB3D_CMASK_OFFSET` 0x4e54 to 0x4e60, `_PITCH` 0x4e64 to 0x4e70, `_WRINDEX` 0x4e74, `_DWORD` 0x4e78, `_RDINDEX` 0x4e7c): names and offsets from Mesa only; no AMD document describes them. **Software expectation.** The contents and index behaviour are **unknown**; an AMD document for the colour mask RAM or a measurement would settle them. No IRIX read shows the GL module reading the RAM back: the whole of `__R300ClearCMask` writes only the clear colour, the cache control and the clear-Cmask packet ([clears](../../software/model-contract/r300-stream-3d-state.md#7-clears)), and `__R300WriteCmaskEnableRegistersAbort` writes only `RB3D_CCTL`; no committed reading shows IRIX using the index or data ports, though the rest of the module was not scanned for those three offsets (**software expectation**, so IRIX gives no index behaviour).
- **Antialiasing resolve.** `RB3D_AARESOLVE_OFFSET` (0x4e80, bits 31:5), `RB3D_AARESOLVE_PITCH` (0x4e84, bits 13:1), `RB3D_AARESOLVE_CTL` (0x4e88: `AARESOLVE_MODE` bit 0, `AARESOLVE_GAMMA` bit 1). Established.
- **Source-pixel discard thresholds** (`RB3D_DISCARD_SRC_PIXEL_LTE_THRESHOLD` 0x4ea0 and `_GTE_` 0x4ea4) appear in the R5xx guide and in Mesa for RV350 and later; the R300 and R350 have no such register in any source read. **Inferred** absent from this chip. The IRIX GL module has code that writes both, in a group of state words written only when one of two context flags is nonzero (a flag whose setter has not been traced), so which chips take that path is **unknown**; tracing the stores to those two flags in the GL module, or a command capture from an R300 or R350 in use, settles it. The R5xx guide gives defaults of 0 (`_LTE_`) and 0xff in every byte (`_GTE_`); Mesa writes 0x01010101 and 0xfefefefe on RV350 and later. These are not recorded as resets for the R300 and R350.

## Register map

[registers.toml](registers.toml) lists the colour buffer registers from the R3xx reference (grade established), the Cmask registers (Mesa, grade inferred), the two discard thresholds (R5xx and Mesa, grade inferred, no reset recorded) and vector entries for the tiling words Mesa writes to `RB3D_COLORPITCH` ([tiling](../../software/linux-sn2/r300-tiling.md#31-rb3d_colorpitch0--0x00c30040)). Fog registers `FG_*` (0x4bc0 to 0x4bd8) belong to the same pipe stage and are described with the display unit ([layouts](../display/bit-layouts.md#fog-and-fragment-stage-fog-fg)). Linux and Mesa agree on every offset.

## Reset values

From AMD's default column (**established** as AMD text, **inferred** for these boards): `RB3D_BLENDCNTL.READ_ENABLE` 1, `RB3D_COLORPITCH.COLORFORMAT` 6, `RB3D_COLOR_CHANNEL_MASK` 0xf; every other field with a default is 0x0 (including `ALPHA_BLEND_ENABLE`, `DISCARD_SRC_PIXELS`, `NUM_MULTIWRITES`, the dither modes, `ROP_ENABLE`, the cache control and `AARESOLVE_MODE`). The generated register table leaves the whole-register reset of `RB3D_BLENDCNTL` and `RB3D_COLORPITCH` unknown because AMD's default column is "none" for some of their fields (the blend factors and `COMB_FCN`; the pitch, tile and endian fields), so only the per-field defaults above are recorded for them. No default is stated for the blend factors, `COMB_FCN`, the constant colour, the clear value, the clear compare registers, the offsets and the pitch, tile and endian fields, or the Cmask RAM: **unknown**, settled by an AMD reference with default columns for these fields or a published register dump of a freshly reset chip. A value read after the IRIX 3D stack has run is not a reset value.

## What IRIX does

- **State initialiser** shadows `RB3D_COLOR_CHANNEL_MASK` as 0xf and the colour output formats ([initialiser](../../software/model-contract/r300-stream-state-loaders.md#__r300initregs-0x7d81b0)). **Software expectation.**
- **Per draw** the loaders write `RB3D_BLENDCNTL` and `RB3D_ABLENDCNTL` (two registers at 0x4e04), `RB3D_CONSTANT_COLOR`, `RB3D_COLOR_CLEAR_VALUE`, `RB3D_ROPCNTL`, `RB3D_DSTCACHE_CTLSTAT` and `RB3D_DITHER_CTL`; `__R300LoadContext` also writes the Cmask offsets and pitches (four registers each), `RB3D_AARESOLVE_CTL` and, through `__R300WriteCmaskEnableRegistersAbort`, `RB3D_CCTL`, which clears bits 10:9 of the value under conditions on the surface and chip flags ([state loaders](../../software/model-contract/r300-stream-state-loaders.md#__r300updatehwstate-0x7cf5a0)). **Software expectation** for the routines read.
- **Cache flush after work.** `RB3D_DSTCACHE_CTLSTAT` is written 10 (flush and free) after every clear, blit and draw group (software expectation in `__R300ClearCMask`, `__R300BltData`, `__R300AccumClear`); each submit also flushes through `RB2D_DSTCACHE_CTLSTAT` (0x342c) = 0xf ([3D state](../../software/model-contract/r300-stream-3d-state.md#4-per-draw-__r300updatehwstate-and-the-unit-states), [fences](../cp/README.md#scratch-registers-and-time-stamps)).
- **Colour clears** use one large point ([ga](../ga/README.md#what-irix-does)) with the colour buffer's pitch and format; the colour mask clear is the clear-Cmask packet 0x38 ([clears](../../software/model-contract/r300-stream-3d-state.md#7-clears)).
- **Which fields of `RB3D_COLORPITCH` IRIX writes.** The GL module's buffer validator (`__R300ValidateBufferRegs` 0x7d6420) builds the four shadows. `COLORPITCH` comes from the surface record's pitch (halved); `COLORTILE` (bit 16) is bit 0 of the record's tiling word; `COLORMICROTILE` is 2 when bit 2 of that word is set, else 1 when bit 1 is set, else the old bits stay; `COLORENDIAN` (20:19) is cleared and no store sets it, so IRIX writes 0 (no swap) in every packet writer found (the blit setup, the pixel-shader draw, the fast read-back and the multisample resolve, which also forces `COLORFORMAT` 6). `COLORFORMAT` is a 32-entry table lookup, `(table[record format index] & 0xf) << 21`: index 3 gives ARGB1555, 4 RGB565, 6 ARGB8888, 7, 8 and 9 I8, 11 and 12 packed YUV, 14, 18, 23, 25, 27, 28 and 30 ARGB8888, 15 ARGB4444, 16, 19 and 20 UV88, 17, 21 and 24 ARGB16161616, 22 ARGB32323232; unlisted indexes hold 0xffffffff, which the mask turns into format 15 (ARGB4444), so an invalid index is silently a 4-4-4-4 surface. The surface-creation code chooses the index from the GL format: 8-bit formats map to I8, 16-bit to ARGB1555 or RGB565, 32-bit to ARGB8888, the 64-bit float format to ARGB16161616 and the 128-bit one to ARGB32323232. **Software expectation**, constant-offset stores only; computed accesses to the shadows were not excluded.

## Bring-up sequence and ordering

Programmed through the ring after the CP starts ([bring-up](../cp/README.md#bring-up-through-the-command-processor)). Order rules (AMD, R5xx 10.3.2.2): write the unpipelined registers first, because they wait for earlier pipelined writes; the cache must be empty before changing the pitch or offset registers, `RB3D_CCTL.AA_COMPRESSION_ENABLE` or the resolve offset and pitch. **Resolve** (R5xx 10.8.2, **inferred** for the R300 and R350): flush the cache, set the surface registers for the subsample buffer, set `COLORTILE` and `COLORMICROTILE` to the resolve buffer's format, set `RB3D_AARESOLVE_OFFSET`, `_PITCH` and gamma, enable resolve mode, set the sample positions to the pixel centres, turn Z off, enable the screen-door mask on every sample, draw triangles (or one rectangular point) over the region, flush the cache. The resolve cannot work in place.

## Interrupts, DMA and byte order

The unit raises no interrupt. It writes (and for blending reads) the colour buffers by bus mastering through its cache; there are no descriptors. `RB3D_COLORPITCH.COLORENDIAN` swaps surface data (0 none, 1 word, 2 dword, 3 half-dword). Established as AMD text; the value IRIX uses is 0 in every GL-module writer found (**software expectation**; [what IRIX does](#what-irix-does)) ([byte order](../cp/README.md#byte-order), [lane order](../../software/linux-sn2/r300-formats.md#23-lane-order-and-the-colour-mask)).

## Error behaviour

No register reports an error. The rules in the next sentence are AMD text for the R5xx (10.5.1, 10.8.1, 10.8.6; **established** there) and **inferred** for the R300 and R350, which the R3xx guide does not cover. Documented rules: reads must be enabled for blend operations that need the destination colour, otherwise the result is wrong (R5xx 10.5.1); `DISCARD_SRC_PIXELS` 7 is reserved; only 32-bit colour formats can be antialiased and 16- and 8-bit modes are not supported (R5xx 10.8.1); resolving several buffers at once is unsupported; there is no way to skip a buffer in a multiwrite (R5xx 10.8.6). A colour mask with every used channel off discards all quads. The result of a reserved `COLORFORMAT` is **unknown**; an AMD statement or a measurement would settle it.

## Timing and ordering

- **Unpipelined:** `RB3D_CCTL`, `RB3D_COLOR_CLEAR_VALUE`, `RB3D_COLOROFFSET`, `RB3D_COLORPITCH`, `RB3D_DSTCACHE_CTLSTAT`, `RB3D_AARESOLVE_*`, `GB_TILE_CONFIG`, `GB_AA_CONFIG` (stall until earlier quads and registers finish; a run with no quad between costs one stall). **Partly pipelined** (about 15 cycles): `RB3D_ROPCNTL` and the three colour-compare registers. **Pipelined:** the blend, alpha-blend, channel-mask, constant-colour and dither registers.
- **Cache flushes** take hundreds of cycles; a clean cache flushes in one cycle (R5xx 10.5.3). Multiwrite buffers share the cache, so performance falls with more than one.
- Marks are in the R3xx register descriptions (established); the full lists are in the R5xx notes ([stalls](../cp/README.md#timing-and-ordering-of-3d-register-writes)).

## Revision differences

R300 and R350 share the colour buffer registers in public code. RV350 and later add the source-pixel discard thresholds (0x4ea0, 0x4ea4). R420 introduced a new tiling order for 4x AA buffers (odd 4x4 blocks swap the halves of their eight cache lines) that applies only with memory mapping disabled (R5xx 10.4.8); R300 order is sample 0s, then 1s, 2s, 3s. R5xx adds FP16 AA and blending (10.1.16, 10.1.17) and `CMASK_ENABLE` at bit 10. See [R420 delta](../../software/linux-sn2/r420-delta.md#34-depth-and-colour-registers).

## Pixel formats and arithmetic

- **Formats:** see the `COLORFORMAT` list above and the fuller account in [formats](../../software/linux-sn2/r300-formats.md#21-rb3d_colorpitchcolorformat), with the write path, dither (truncate, round, lookup table), alpha handling and blendable formats in [formats section 6](../../software/linux-sn2/r300-formats.md#6-rules-per-format).
- **Blend factors** are 6-bit codes in `SRCBLEND` (21:16) and `DESTBLEND` (29:24), the same table in `RB3D_BLENDCNTL` and `RB3D_ABLENDCNTL` (R3xx, printed pages 6 to 8 and 9 to 11; **established** as AMD text). D3D set: 1 zero, 2 one, 3 source colour, 4 inverse source colour, 5 source alpha, 6 inverse source alpha, 7 destination alpha, 8 inverse destination alpha, 9 destination colour, 10 inverse destination colour; `SRCBLEND` only: 11 source alpha saturate, 12 both source alpha, 13 both inverse source alpha. OpenGL set: 32 zero, 33 one, 34 source colour, 35 one minus source colour, 36 destination colour, 37 one minus destination colour, 38 source alpha, 39 one minus source alpha, 40 destination alpha, 41 one minus destination alpha, 43 constant colour, 44 one minus constant colour, 45 constant alpha, 46 one minus constant alpha; `SRCBLEND` only: 42 source alpha saturate. Code 0, 14 to 31 and 47 to 63 are reserved in both fields, and 11 to 13 and 42 are reserved in `DESTBLEND`; the reaction to a reserved code is **unknown** (the guide gives none), settled by an AMD statement or a measurement. Min and max force both factors to one.
- **Subsample buffer addressing** (R5xx 10.8.3, same as the Z buffer down to 4x4 pixels; **inferred** for the R300): for 32-bit colour the byte address of a 256-bit cache word is `32 * (k * cat(x[11:2], y[2]) + 2k * y[11:3] * pitch[13:2] + cache_word_offset + COLOROFFSET[31:5])` with k = 4, 6, 8 or 12 for 2, 3, 4 or 6 subsamples (for 4 subsamples the cache word offset is XORed with `cat(x[2], 2'b00)`). Established as AMD text for the R5xx.
- **Resolve:** the sum of a pixel's samples divided by the number of samples, gamma-correctable; alpha is not averaged (sample 0's alpha is returned) (R5xx 10.8.2).
- **Granularity.** The width and height of a colour buffer must be multiples of a granularity that depends on depth, tiling and AA (for 32-bit linear: 8 by 2 pixels, 32-byte aligned; macrotiled and microtiled: 32 by 16, 2048-byte aligned) (R5xx 10.8.5 table); established as AMD text for the R5xx, **inferred** for the R300 and R350.

## Algorithms

- **Blend:** result = `COMB_FCN(src * SRCBLEND, dst * DESTBLEND)`; min and max ignore the factors. **ROP:** the ROP2 code is replicated into a ROP3. **Dither:** truncate, round or lookup-table per component. **Colour compare** (flip-enable): compare the colour with `RB3D_CLRCMP_CLR` under `RB3D_CLRCMP_MSK`.
- **Multiwrite:** one quad to N buffers, or N colours to N buffers when the shader outputs N colours per packet (R5xx 10.8.6).
- **Colour clear with the Z buffer:** `ZB_CB_CLEAR` splits the region ([zb](../zb/README.md#algorithms)).
- **Colour compression and Cmask:** AA colour compression gives up to 6:1 on the R5xx family (feature summary); the compression algorithm is **unknown** for the R300; an AMD document for the R3xx colour compression or a measurement would settle it.

## Errata and driver workarounds

- **Source-pixel discard** is under driver control; the colour buffer does not override it if it is unsafe for the current blend mode (R5xx 10.5.2).
- **16-bit dithered clears:** fast clears and Z-buffer colour clears are not dithered; use a full-window rectangle write when dithering would change the clear colour (R5xx 10.4.7).
- No RB3D erratum is recorded for the R300 or R350 in public Linux or Mesa code.

## Board wiring

Not applicable: the unit is inside the chip and has no pins.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence and ordering](#bring-up-sequence-and-ordering) |
| interrupts | [Interrupts, DMA and byte order](#interrupts-dma-and-byte-order) (the unit has no interrupt source of its own; the chip-wide sources are in [cp interrupts](../cp/README.md#interrupts)) |
| DMA and descriptor formats | [Interrupts, DMA and byte order](#interrupts-dma-and-byte-order) |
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
