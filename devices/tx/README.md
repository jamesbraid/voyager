# tx: texture unit registers

The texture unit (TX) of the R3xx-class FireGL chips (R300 in the FireGL X1, R350 in the X2) fetches and filters texels for the fragment shader's texture instructions. Other names: "TX_*" in the public headers, the texture sampler, the texture cache, "texture state" for map 0 to 15. It has 16 texture maps; each map has its own filter, format, offset, chroma-key and border-colour registers. In the IRIX GL module `__R300UpdateHWTexState` writes the per-unit state and the texture manager places the surfaces.

The register map is [registers.toml](registers.toml); [registers.md](registers.md) is the generated table. Texel formats, tiling and the sampler rules have their own pages: [formats](../../software/linux-sn2/r300-formats.md#4-textures) and [tiling](../../software/linux-sn2/r300-tiling.md#6-textures). Shared facts (bring-up through the ring, interrupts, byte order, stall rules) are in [cp](../cp/README.md); the shader that issues the lookups is [us](../us/README.md).

Grades follow [AGENTS.md](../../AGENTS.md) section 5. **Established** means AMD's *Radeon R3xx 3D Register Reference* rev 1.0 (2008-02-25, "R3xx") or *Radeon R5xx Acceleration* rev 1.5 (2010-06-08, "R5xx") states it. A whole IRIX routine read establishes what the routine does; for what the chip does it is only **inferred**. **Established** is public Linux or Mesa code.

## What the unit does

- **Global.** `TX_ENABLE` (0x4104): one enable bit per map, 0 to 15. `TX_INVALTAGS` (0x4100) invalidates the texture cache tags; AMD lists it as one reserved 32-bit field with no value meaning. A disabled map reads as ARGB (1, 0, 0, 0). `TX_PERF` (0x4108) is in the TOML as **inferred** (see [Timing and ordering](#timing-and-ordering)). Established (R3xx page 48 for the enable bits).
- **`TX_FILTER0_n`** (0x4400 + 4n): `CLAMP_S`, `CLAMP_T`, `CLAMP_R` (3 bits each: 0 wrap, 1 mirror, 2 clamp to last texel, 3 mirror-once to last texel, 4 clamp half way to border, 5 mirror-once half way to border, 6 clamp to border, 7 mirror-once to border), `MAG_FILTER` (10:9) and `MIN_FILTER` (12:11) (1 point, 2 linear), `MIP_FILTER` (14:13: 0 none, 1 point, 2 linear), `VOL_FILTER` (16:15), `MAX_MIP_LEVEL` (20:17: finest level to use, 0 is largest, range 0 to `NUM_LEVELS`) and `ID` (31:28, logical id of this physical map). `MAG_FILTER` and `MIN_FILTER` take 1 or 2 only (0 and 3 reserved); `MIP_FILTER` and `VOL_FILTER` also take 0 for none, and 3 is reserved. Bits 23:21 are reserved in AMD's R3xx and R5xx tables; the public Linux driver programs the maximum anisotropy at bits 24:21 (in steps of 2 at bit 21: 0 is 1:1, 2 is 2:1, 4, 6 and 8 reach 16:1), **established** with no AMD text, so the field is not a documented part of the register. Established for the listed fields.
- **`TX_FILTER1_n`** (0x4440): `CHROMA_KEY_MODE` (1:0: 0 off, 1 kill the pixel if any sample matches, 2 set the sample to 0 if it matches), `MC_ROUND` (2: +0.5 or MPEG4 +0.25 rounding), `LOD_BIAS` (12:3, S4.5 in ten bits, -16.0 to 15 31/32 (the R3xx table prints 15.99), added to the computed LOD before clamping) and `MC_COORD_TRUNCATE` (14: truncate coordinate fractions to 0.0 and 0.5 for MPEG). Established. The R5xx guide adds `TRI_PERF` (16:15: a slope and bias on the trilinear fraction, only with a linear `MIP_FILTER`), `MACRO_SWITCH` (22) and `BORDER_FIX` (31); the R3xx guide does not list them, so on the R300 and R350 they are **inferred** absent; the diagnostic tool's own assertion text says the trilinear performance setting exists only on the RV350 (`olsg`, string at 0x101e06b8, raised by `set_texture_tri_perf`, 0x101426e8, which writes a 2-bit value at bits 16:15).
- **`TX_FORMAT0_n`** (0x4480): `TXWIDTH` (10:0) and `TXHEIGHT` (21:11) (size minus one, largest 2048; a power of two when wrapping, mirroring or mipmapping, and square for cube maps), `TXDEPTH` (25:22, log2 of a volume's depth), `NUM_LEVELS` (29:26, levels minus one, 0 to 11), `PROJECTED` (30), `TXPITCH_EN` (31: use `TXPITCH` instead of `TXWIDTH` for addressing). **`TX_FORMAT1_n`** (0x44c0): `TXFORMAT` (4:0), `SIGNED_COMP0` to `3` (8:5), `SEL_ALPHA`, `SEL_RED`, `SEL_GREEN`, `SEL_BLUE` (3 bits each: component 0 to 3, 4 = 0, 5 = 1), `GAMMA` (21: remove gamma, only for components of 8 bits or fewer), `YUV_TO_RGB` (23:22: 0 off, 1 on with clamp, 2 on without), `SWAP_YUV` (24: the hardware inverts the upper bit of U and V), `TEX_COORD_TYPE` (26:25: 0 2D, 1 3D, 2 cube, 3 reserved) and `CACHE` (31:27: 0 the whole cache, 2 to 31 one of 2, 4, 8 or 16 regions chosen by software, 1 reserved). The signed bits and the four selects are ignored for the Y and YUV formats. **`TX_FORMAT2_n`** (0x4500): `TXPITCH` (13:0, established, R3xx page 56). The R5xx guide adds `TXFORMAT_MSB` (14), `TXWIDTH_11` (15), `TXHEIGHT_11` (16) and `POW2FIX2FLT` (17: divide by 2^n instead of 2^n - 1 when converting 8-bit fixed point to float; R5xx 10.1.8; the field table is on printed page 227) above the pitch, and filter4 fields beyond that. The TOML carries bits 14 to 17 as **inferred** because the R3xx guide does not list them; the R300 and R350 are inferred to define only the pitch, as Linux and Mesa write only the pitch there.
- **`TX_OFFSET_n`** (0x4540): `ENDIAN_SWAP` (1:0), `MACRO_TILE` (2), `MICRO_TILE` (4:3), `TXOFFSET` (31:5, the surface address, so 32-byte aligned). `MACRO_TILE` makes a 2 KB page tiled; `MICRO_TILE` makes a 32-byte cache line linear (0), tiled (1) or tiled square (2, 16-bit texels only; 3 reserved). **`TX_CHROMA_KEY_n`** (0x4580) and **`TX_BORDER_COLOR_n`** (0x45c0) hold 32-bit values. Established.

## Register map

The groups in [registers.toml](registers.toml) are the global pair and the eight 16-entry tables above, from the R3xx reference (grade established); the `offset` group's extra entry with value 0xc is a test vector, not a register offset or a stride: it decodes the `TX_OFFSET` word 0x0000000c (macro tiled, micro tiled, no swap, surface offset 0) that Mesa writes for a tiled readback. Linux and Mesa agree on every offset. Access is 8, 16 or 32 bits (R3xx).

## Reset values

The R3xx default column for every TX field is "none": no reset value is stated. **Unknown**, settled by an AMD document with defaults or a published register dump of a freshly reset chip. Drivers write every field before use; IRIX zero-fills `TX_FILTER0` (16 words at 0x4400) and writes `TX_INVALTAGS` at initialisation ([initialiser](../../software/model-contract/r300-stream-state-loaders.md#__r300initregs-0x7d81b0)).

## What IRIX does

- **Per-unit state.** `__R300UpdateHWTexState` writes, for each of the 16 units as separate single-register packets, `TX_FILTER0`, `TX_FILTER1`, `TX_FORMAT0`, `TX_FORMAT1`, `TX_OFFSET`, `TX_CHROMA_KEY` and `TX_BORDER_COLOR`; `TX_FORMAT2` (pitch) is not on that list: its only writer is the blit helper `SetupTextureUnitForBlt` (0x7b75d0), which writes the pitch in texels minus 1 (masked to 14 bits) and sets `TXPITCH_EN` in `TX_FORMAT0`. `TX_INVALTAGS` is written after a texture is replaced and `TX_ENABLE` when the set of active units changes ([3D state](../../software/model-contract/r300-stream-3d-state.md#4-per-draw-__r300updatehwstate-and-the-unit-states)); every `TX_INVALTAGS` write found (the initialiser, the texel-cache flush, the blit, pixel-draw, read-back and pitch routines, about ten sites per build) writes the value 0, so the register is a trigger and the value is not interpreted. **Inferred** for the per-unit list (the header arithmetic was read for the first six units and the routine's tail was not); **established** for the `TX_FORMAT2` and `TX_INVALTAGS` writers.
- **Offsets** are the card addresses of the surface the texture manager placed ([upload](../../software/model-contract/r300-stream-3d-state.md#8-texture-upload)). Which formats the IRIX stack uses is on the [formats page](../../software/linux-sn2/r300-formats.md#41-tx_format1_ntxformat-0x44c0-to-0x44fc-bits-40).

## Bring-up sequence and ordering

Programmed through the ring after the CP starts ([bring-up](../cp/README.md#bring-up-through-the-command-processor)). A texture replaced in memory needs `TX_INVALTAGS` before the next use. The per-stage stall rules are below.

## Interrupts, DMA and byte order

The TX raises no interrupt ([cp interrupts](../cp/README.md#interrupts)). It reads texels from memory by bus-master reads through its cache; no descriptors exist beyond the offset and pitch registers. Registers are 32-bit little-endian words ([cp byte order](../cp/README.md#byte-order)). `TX_OFFSET.ENDIAN_SWAP` swaps texel data: 0 none, 1 16-bit, 2 32-bit, 3 half-dword. Established as AMD text; IRIX writes 0 for ordinary textures: the offset word is built from the surface address plus tiling bits seeded as 0, 4 or 8 and 0x10, and the blit paths explicitly clear bits 1:0 (**established**, constant-offset stores in the 64-bit GL module; computed paths were not all traced). See [byte order](../cp/README.md#byte-order). The bus address space of texture reads is the same question as the vertex fetcher's ([vap](../vap/README.md#interrupts-and-dma)).

## Error behaviour

No register reports an error. Documented rules: the R3xx guide lists `TXFORMAT` 15 to 17 as reserved (Linux and Mesa use them for DXT, see [pixel formats](#pixel-formats-and-arithmetic)); `MAG_FILTER` and `MIN_FILTER` values 0 and 3 are reserved. An MPEG format used with an unsigned component bit is "a bug" (R5xx 10.6). A chroma key must have the texture's format with unused high bits zero, and AVYU order for all YUV formats (R5xx 10.6). The hardware's reaction to a reserved value is **unknown**, settled by an AMD document defining it or a measurement on a real chip.

## Timing and ordering

- **Global registers** (`TX_INVALTAGS` at 0x4100 and `TX_PERF`) make the shader wait until the texture unit has flushed completely, on the order of a couple of hundred clocks in the worst case; minimise them. `TX_PERF` is not in the R3xx guide, and the R5xx guide only names it as a flushing global register (10.3.2.3) without fields. Its offset, 0x4108, is the one the shipped diagnostic tool's texture performance-counter routine writes (`wTXpc` in `olsg`, 0x100cc65c; **established**). The word holds four 5-bit event selects, `PERF0_SEL` (4:0), `PERF1_SEL` (9:5), `PERF2_SEL` (14:10) and `PERF3_SEL` (19:15), and bits 31:30 are written 0 (**inferred**: the routine's field positions; AMD's R5xx guide, 10.9.1, names a 5-bit `PERF3_SEL` in the sibling `SU_PERF`). The routine takes a counter number 0 to 7: the low two bits pick the field, counters 0 to 3 are written with `SU_REG_DEST` set to 1 and 4 to 7 with it set to 2, then `SU_REG_DEST` goes back to 3 (these match the R420 [pipe](../pipes/README.md) bits; the R3xx guide puts the second pipe at bit 3); it then writes 0 to the counter's own word at 0x42e0 + 4 × number, which `rTXpc` (0x100cd5f0) reads back (**inferred** for what the hardware does with them). The tool's table of TX event labels (pointer table 0x101fdeb8, 50 entries a unit, TX the sixth unit; read by `printPerf`, 0x100cdfa8) gives the select values, **inferred**: 0 off, 1 on; 2 to 7 quads, register traffic, line, miss, acknowledge and long-latency events; 8 idle; 9 a general stall; 10 to 19 stalls on format, anisotropy, LOD, volume, texel colour, tag invalidation, aliasing, two full queues and memory requests; 20 memory controller stall; 21 another colour stall; 22 a stall from the shader. The exact condition each event counts is **unknown**, settled by an AMD document naming `TX_PERF`. The GL modules never write the register (a packet-header scan of the 64-bit and both 32-bit GL modules found none) and the register-site inventory has no 0x4108 site in the kernel or X module; the tool's `disablePerf` (0x100cdb70) writes it 0.
- **Stage registers** (everything per map) wait until that map is idle in the texture pipe before the write passes through, so rotating through the 16 sets avoids stalls.
- Established as AMD text for the R5xx (10.3.2.3); **inferred** for the R300 and R350.

## Revision differences

R300 and R350: 16 maps, same registers. The public driver differs in the macro-tile switch threshold, which decides when a mipmap level of a macro-tiled texture falls back to micro tiling: `>` on the R300 (**established** from software), and `>=` on the R350 (**inferred** from software: Mesa uses `>=`, the X.Org driver `>`; [rule 2](../../software/linux-sn2/r300-inferred-rules.md#3-rule-2-the-samplers-macro-switch), [tiling](../../software/linux-sn2/r300-tiling.md#62-macro-switch-and-mip-levels)). R4xx re-ordered the LOD clamp and bias (R5xx 1.4), so the "added before the clamp" order above is the R300's, from the R3xx table. R420: sampler differences in Mesa's texture state ([R420 delta](../../software/linux-sn2/r420-delta.md#35-texture-sampling)). R5xx: more formats and filter4 (10.1.2, 10.1.5), border-colour changes (10.1.6, 10.1.7), `POW2FIX2FLT` (10.1.8).

## Pixel formats and arithmetic

- **`TXFORMAT`** (R3xx page 52, established): 0 `8`, 1 `16`, 2 `4_4`, 3 `8_8`, 4 `16_16`, 5 `3_3_2`, 6 `5_6_5`, 7 `6_5_5`, 8 `11_11_10`, 9 `10_11_11`, 10 `4_4_4_4`, 11 `1_5_5_5`, 12 `8_8_8_8`, 13 `2_10_10_10`, 14 `16_16_16_16`, 15 to 17 reserved, 18 `Y8`, 19 `AVYU444`, 20 `VYUY422`, 21 `YVYU422`, 22 and 23 the MPEG 16-bit forms (implicitly signed), 24 to 26 16-bit float, 27 to 29 32-bit float, 30 `W24_FP`. Components are numbered right to left. The TOML also carries 15 to 17 as DXT1, DXT3 and DXT5 and 31 as ATI2N (R420), all **inferred** from public Linux and Mesa code because AMD's R3xx table lists 15 to 17 as reserved and stops at 30.
- **How a texel becomes the shader's value** (signed bits, swizzle selects, gamma, YUV conversion): [formats section 4.3](../../software/linux-sn2/r300-formats.md#43-how-a-texel-becomes-the-shaders-value), block-compressed formats in [4.4](../../software/linux-sn2/r300-formats.md#44-block-compressed-formats), pitch and size bits in [4.5](../../software/linux-sn2/r300-formats.md#45-tx_format0-and-tx_format2-bits-that-go-with-a-format).
- **Filter arithmetic.** The R3xx guide gives no weight precision. The R5xx guide (10.1.4, printed page 130) says the R520 has 6 bits of trilinear precision and the R420 had 5; the R300 and R350 figure is not stated and the rounding of the blend is not published, so both are **unknown** (the R420 figure is an **inferred** upper hint at best), settled by a published AMD document on the sampler or a measurement on a real chip. `LOD_BIAS` is S4.5 in mipmap levels.

## Algorithms

- **Clamp and wrap:** the eight `CLAMP_*` modes above, applied per coordinate (R3xx table); that this happens before the lookup, and how the border modes blend toward or replace with `TX_BORDER_COLOR`, is **inferred** from the mode names.
- **Mip level selection:** `LOD_BIAS` is added to the computed LOD before it is clamped (R3xx table); how the LOD is computed from the coordinates is not published (**unknown**, settled by an AMD document on the sampler or a measurement of level choice on a real chip); the clamp is to `MAX_MIP_LEVEL` and `NUM_LEVELS` (**inferred** from their descriptions); filtering between levels per `MIP_FILTER`.
- **Address layout:** micro and macro tiling of the texture surface follow the tiling page ([layout](../../software/linux-sn2/r300-tiling.md#4-layout)).
- **Chroma key:** compare each sample with the key; kill the pixel or zero the sample per `CHROMA_KEY_MODE`.

## Errata and driver workarounds

- **Border colour with non-square mipmaps** and **maximum image extents** changed in R5xx (10.1.3, 10.1.7); not R300 behaviour.
- **MPEG formats** need the `SIGNED_COMP` bits set explicitly (R5xx 10.6).
- No TX erratum is recorded for the R300 or R350 in public Linux or Mesa code beyond the macro-switch comparison above, which is a family difference rather than a workaround.

## Board wiring

Not applicable: the unit is inside the chip and has no pins.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | Unknown: AMD's R3xx default column is "none" for every texture field; would be settled by an AMD document with defaults or a published register dump of a freshly reset chip. See [Reset values](#reset-values) |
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

## Cold read

Last read at 74a043a7744a on 2026-12-24: 0 gaps fixed, 4 hardware-only, 17 model approximations listed below. Partial: whether the DXT1, DXT3, DXT5 and ATI2N codes (15, 16, 17, 31) should be graded established, as the formats page does, rather than inferred as here and in the register file.

- Reset values: the model zeroes every TX register at power-on and on a 3D reset; the page calls them unknown.
- Reserved values: TX_FORMAT1 15 to 17, TEX_COORD_TYPE 3, channel selects 6 and 7, mipmap filter 3, mag or min filter 0 or 3, and micro tile 3 refuse the draw with a reason; the page calls the reaction unknown.
- Wrap modes 3, 4, 5 and 7 are refused; the model does repeat, mirror, clamp and border only.
- Formats 15 and up (DXT, ATI2N, Y and YUV, MPEG, float) are refused; formats 0 to 14 are sampled.
- Filter arithmetic: bilinear weights and the trilinear fraction use 8 bits, with nearest rounding; the page gives no R300 or R350 precision.
- LOD is log2 of the larger screen-space texel step, from the neighbouring pixels, with no correction beyond LOD_BIAS; the page has no formula.
- MIP_FILTER 1 (point) rounds the LOD to the nearest level; the page does not say which level point filtering picks.
- MIP_FILTER 0 reads MAX_MIP_LEVEL and ignores the LOD; the page does not say.
- The macro-tile switch uses >= for every product; the page gives > for the R300.
- Under clamp to border a tap outside the texture takes TX_BORDER_COLOR as its texel, so linear filtering blends toward it; the page only infers blend or replace from the mode names.
- A border clamp on a non-square mipmap chain, or on a texel wider than 32 bits, is refused; the page gives no R300 behaviour.
- Sides that are not powers of two are accepted with one level under repeat or mirror; the page says a power of two when wrapping or mirroring.
- Linear taps sit on texel centres (coordinate less half a texel); the page does not state the convention.
- TX_PERF (0x4108) is not defined: writes are dropped and reads return zero with a log note; the page lists its event selects.
- TX_INVALTAGS stores the written value and reads it back; no cache is flushed and no stall is modelled.
- Timing: draws run synchronously, so the global flush and the per-map idle waits are not modelled.
- Unsupported and refused: explicit-pitch mip chains, byte-swapped textures, chroma key, anisotropy, projected, volume, cube, signed components, gamma, YUV, MPEG rounding and coordinate truncation, TRI_PERF, and differing mag and min filters.
