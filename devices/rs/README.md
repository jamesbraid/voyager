# rs: rasterizer (interpolator) registers

The rasterizer (RS) of the R3xx-class FireGL chips (R300 in the FireGL X1, R350 in the X2) is the interpolation stage between the scan converter and the fragment shader: it takes the colours, texture coordinates and w the setup unit produced for a primitive and delivers them, interpolated to each pixel, to the shader's register stack. Other names: "RS_*" in the public headers, the interpolator, the rasterizer input packet, "RS_IP" (input packet) and "RS_INST" (rasterizer instruction) tables. In the IRIX 3D driver the loaders `__R300UpdateHWState` and `__R300LoadContext` write `RS_COUNT` and the `RS_IP` table.

The register map is [registers.toml](registers.toml); [registers.md](registers.md) is the generated table. Shared facts (widths, bring-up through the ring, interrupts, byte order, stall rules) are in [cp](../cp/README.md). The fragment shader that consumes the results is [us](../us/README.md).

Grades follow [AGENTS.md](../../AGENTS.md) section 5. **Established** means AMD's *Radeon R3xx 3D Register Reference* rev 1.0 (2008-02-25, "R3xx") or *Radeon R5xx Acceleration* rev 1.5 (2010-06-08, "R5xx") states it. A whole IRIX routine read establishes what the routine does; for what the chip does it is only **inferred**. **Established** is public Linux or Mesa code.

## What the unit does

- **`RS_COUNT`** describes the rasterizer input packet: `IT_COUNT` (6:0) texture address components (0 to 32), `IC_COUNT` (10:7) colours (0 to 4), `W_COUNT` (11) whether a w value is present, `W_ADDR` (17:12) its position in the packet, `HIRES_EN` (18) high-resolution texture coordinate output when q is 1. Established.
- **`RS_INST_COUNT`**: `INST_COUNT` (3:0) the number of rasterizer instructions, which AMD gives as the range 1 to 16; a 4-bit field cannot hold 16, so the field is the count minus one (value 0 is one instruction), **inferred** from the field width and from the IRIX driver writing the count minus one (below), `W_EN` (4) generate w, `TX_OFFSET` (7:5) a texture coordinate offset of range/8K up to range/512K (0 means 0.0) that reduces periodic errors on texels sampled exactly on their edges. Established.
- **`RS_IP_0` to `RS_IP_7`** say where each of up to eight texture addresses and four colours comes from in the packet: `TEX_PTR` (5:0), `COL_PTR` (8:6), `COL_FMT` (12:9: 0 RGBA, 1 RGB0, 2 RGB1, 4 only alpha with 0s, 5 all 0, 6 all 0 with alpha 1, 8 alpha with 1s, 9 all 1s with 0 alpha, 10 all 1s; R3xx p. 33), and `SEL_S`, `SEL_T`, `SEL_R`, `SEL_Q` (3 bits each: component 0 to 3, 4 = 0.0, 5 = 1.0). Established.
- **`RS_INST_0` to `RS_INST_15`** say what each rasterizer instruction outputs: `TEX_ID`, `TEX_CN`, `TEX_ADDR` (destination in the pixel stack frame), `COL_ID`, `COL_CN`, `COL_ADDR`, `TEX_ADJ` (sample at real or adjusted pixel centres), `COL_BIAS` (bits 24:23, marked unused). `TEX_CN` and `COL_CN` are 3-bit write enables of which AMD lists only 0 (no write) and 1 (write). `TEX_ID` and `COL_ID` are indexes into the `RS_IP` table (R3xx p. 32). Established.
- **Packet layout.** `TEX_PTR` and `COL_PTR` are "relative" locations in the input packet (R3xx p. 33), and each counts in its own sequence from 0, **inferred** from the IRIX shadow builder `__R300AdjustPixelShaderInput` (0x6fb5c0 to 0x6fbaa0 in `fglrx_dri.so`): `TEX_PTR` is the running count of texture components before the entry, and `COL_PTR` numbers whole colours, 0 to 3 in `RS_IP_0` to `_3`. With colour 0 present in the vertex output format, entry i gets i; without it the four values are reordered so that the first of colour 1 or 2 present gets 0 (with neither, entry 1 gets 0). So no register the builder writes depends on whether colours or textures come first in the packet. On the vertex side the output memory packs position, point size, colours 0 to 3, then textures 0 to 7 (R5xx rev 1.5 pp. 67 and 73, the latter in a section AMD titles for the R3xx to R5xx; established as AMD text). What `W_ADDR` counts and where w sits are **unknown** (the builder leaves `W_COUNT` and `W_ADDR` as they were), settled by an AMD document on the interpolator input (hardware-only otherwise).
- **A baseline.** The unit always rasterises at least one 2D texture and one colour per primitive; for none, set the vertex formats to none and `RS_COUNT` to 0, and the rasterised values are wrong, so the shader must ignore them (R5xx 10.2.2). Established as AMD text: that section states the rule of the R300 by name, so it needs no inference for these boards.

## Register map

Four register groups in [registers.toml](registers.toml): `count` (0x4300), `inst_count` (0x4304), `ip` (0x4310, 8 entries) and `inst` (0x4330, 16 entries), from the R3xx reference (grade established). Linux `drivers/gpu/drm/radeon/r300_reg.h` (commit db2ddb87143519e20a95aa36c60b36107b736a58) names these offsets `R300_RS_CNTL_0`, `R300_RS_CNTL_1`, `R300_RS_INTERP_0` to `_7` and `R300_RS_ROUTE_0` to `_7`; its comment calls the block's description "many guesses", and its always-set constants 0x40, 0x80 and 0xC0 for `RS_INTERP_1` to `_3` are `COL_PTR` 1, 2 and 3.

## Reset values

AMD's default column (**established** as AMD text, **inferred** for these boards): every field of every RS register is 0x0. A value read after the IRIX 3D stack has run is not a reset value.

## What IRIX does

- **`RS_COUNT` and `RS_IP_0..7`** are written in the vertex-format block of `__R300UpdateHWState` (when its flag bit 0x100000 is clear); the same block writes the vertex size and output format ([state loaders](../../software/model-contract/r300-stream-state-loaders.md#__r300updatehwstate-0x7cf5a0)). **Established** for the routines read.
- **`RS_INST_COUNT` and `RS_INST_*`** are written together with the fragment program: type-0 packets reach 0x4304 and 0x4330 (the route words, Linux name `R300_RS_ROUTE_0`); the state initialiser does not zero-fill the table. **Inferred** (a constant scan of the packet writers and the command stream reading, [3D state](../../software/model-contract/r300-stream-3d-state.md#4-per-draw-__r300updatehwstate-and-the-unit-states)); the values are program dependent: `__R300AdjustPixelShaderInput` (0x6fb5c0 in `fglrx_dri.so`) builds the `RS_COUNT` and `RS_IP` shadows; where the `RS_INST_COUNT` and `RS_INST_n` values below are built is not recorded. As read, `RS_COUNT` `IT_COUNT` (6:0) is the sum of the eight 3-bit texture-coordinate component counts in the vertex output format shadow and `IC_COUNT` (10:7) the number of colours present in the other format word (2 when all four are, and 1 when there is neither a colour nor a texture), with `HIRES_EN` (18) set; `RS_INST_COUNT.INST_COUNT` is the number of rasterizer instructions minus 1 with `TX_OFFSET` and `W_EN` clear; each `RS_IP` entry has `TEX_PTR` equal to the running count of texture-coordinate components before it and default swizzles S, T, R, Q (0, 1, 2, 3) with the last two changed per texture target; `RS_INST_n` has `TEX_ID` the unit index, `TEX_CN` set, `TEX_ADDR` a destination register counting up from 2 and `TEX_ADJ` clear, and entry 0 also routes colour 0 to register 0. **Inferred**, from a formula-level reading of the shadow builders (not a full routine read; the exact bit values of one real program were not run).
- **Shader coupling.** The destination addresses in `RS_INST` and the fragment program's texture inputs must agree ([us](../us/README.md#what-irix-does), [shader formats](../../software/opengl/r300-shader-formats.md#fragment-shader-us-words)).

## Bring-up sequence and ordering

Written through the ring like the other raster state ([bring-up](../cp/README.md#bring-up-through-the-command-processor)). The RS registers are on none of AMD's lists of registers that cause stalls, which name Z buffer, colour buffer (including `GB_TILE_CONFIG` and `GB_AA_CONFIG`) and texture registers (R5xx rev 1.5 section 10.3.2, pp. 133 to 135; established as AMD text for the R5xx, **inferred** for the R300 and R350). A change to the packet layout takes effect for primitives after it (**inferred**; no source states it). The vertex format registers in the VAP and `RS_COUNT` must describe the same packet ([vap](../vap/README.md#what-the-unit-does)).

## Interrupts, DMA and byte order

The RS raises no interrupt and masters no bus. Registers are 32-bit little-endian words with 8, 16 or 32-bit access; there is no swap control ([byte order](../cp/README.md#byte-order)).

## Error behaviour

No register reports an error. `COL_FMT` values 3, 7 and 11 to 15, `SEL_*` values 6 and 7 and `TEX_CN` or `COL_CN` values 2 to 7 are not in the value tables; the result is **unknown**, settled by an AMD document defining them (hardware-only otherwise). An `IT_COUNT` or `IC_COUNT` that disagrees with the vertex format gives wrong interpolants (AMD notes the rasterised extras are "wrong").

## Timing and ordering

See [bring-up](#bring-up-sequence-and-ordering) and [stalls](../cp/README.md#timing-and-ordering-of-3d-register-writes). Writes to the RS block before the first primitive of a draw are ordered with that draw (**inferred** from the ring ordering in the cp page).

## Revision differences

R300 and R350 carry the same RS registers in public code. R5xx changes the layout (R5xx rev 1.5 pp. 199 to 201, established): `RS_IP` becomes 16 entries at 0x4074 to 0x40b0 with a separate pointer for each of S, T, R and Q (62 selects 0.0, 63 selects 1.0), `COL_PTR` in 26:24, `COL_FMT` in 30:27 and an `OFFSET_EN` bit 31; `RS_INST` moves to 0x4320 to 0x435c with wider ID and address fields, narrower `TEX_CN` (1 bit) and `COL_CN` (2 bits) and a `W_CN` write enable; `W_EN` and `W_COUNT` are not listed. R420 changes nothing in the RS tables in the public drivers ([R420 delta](../../software/linux-sn2/r420-delta.md#36-points-lines-and-the-rest-of-setup)).

## Pixel formats and arithmetic

- **Colour formats** are the `COL_FMT` expansions above: fewer than four components are filled with 0 or 1 constants.
- **Interpolation precision.** Texture coordinates are interpolated in a form the R3xx guide does not specify beyond `HIRES_EN` ("high resolution texture coordinate output when q is equal to 1") and `TX_OFFSET` (range-relative offset); the number of bits is **unknown**, settled by a published AMD document on the interpolator; no shipped software depends on the bit count. Hardware-only otherwise, so the model picks a value (see the cold read).

## Algorithms

One `RS_INST` per output; texture addresses can be sampled at adjusted pixel centres (`TEX_ADJ`, R3xx table). Colours and textures are interpolated perspective-correct unless `GB_SELECT.W_SELECT` (0x401c bit 4) substitutes 1.0 for 1/W (R3xx p. 30, "used to disable perspective correct colors/textures"; established). The exact interpolation equations are not published for the R3xx: **unknown**, settled by an AMD document on the interpolator. Hardware-only otherwise, so the model picks a value (see the cold read).

## Errata and driver workarounds

- **Non-textured, non-coloured primitives:** set `RS_COUNT` to 0 and the vertex formats to none, and make the shader ignore the extras (R5xx 10.2.2). Established as AMD text for the R300 (the section's wording is "The R300 always does at least one"), the same grade as in [What the unit does](#what-the-unit-does).
- **`PS3_VTX_FMT` and `PS3_TEX_SOURCE`** (R5xx rev 1.5 section 10.9.5, p. 146) can give bad textures or hangs if followed immediately by a `VF_CNTL` write (a draw); two register writes to the GA or any block below in between always avoid it. AMD names R5xx chips only, so it does not apply to the R300 or R350. Established as AMD text.
- No RS erratum is recorded for the R300 or R350 in public drivers.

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

Last read at cdb1b6d60947 on 2026-12-24: 8 gaps fixed, 4 hardware-only, 7 model approximations listed below.

- `RS_COUNT` (0x4300) is never read; the packet layout comes from the VAP output format, so `IT_COUNT`, `IC_COUNT`, `W_COUNT`, `W_ADDR` and `HIRES_EN` have no effect.
- `TEX_ADJ` (bit 22) is ignored; texels are sampled at unadjusted pixel centres.
- `TX_OFFSET` (7:5) and `W_EN` (4) of `RS_INST_COUNT` are ignored.
- `TEX_CN` and `COL_CN` values 2 to 7 count as a write enable.
- `COL_FMT` values 3, 7 and 11 to 15 get fixed patterns (colour from source, zero or one; alpha from the low bits).
- `SEL_*` values 6 and 7 read as 1.0.
- Interpolation is perspective-correct in fp32 with truncation; the model's own header calls this an approximation.
