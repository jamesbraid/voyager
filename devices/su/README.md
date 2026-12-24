# su: setup unit registers

The setup unit (SU) of the R3xx-class FireGL chips (R300 in the FireGL X1, R350 in the X2) computes per-primitive set-up values for the raster pipes: face culling, depth scale and polygon offset, cylindrical texture wrapping, and the pipe select that decides which pixel pipe a register write reaches. Other names: "SU_*" in the public headers, the triangle set-up block, polygon offset (z-bias), the register broadcast select (`SU_REG_DEST`). In the IRIX 3D driver the loaders `__R300UpdateHWState` and `__R300LoadContext` write the culling and offset registers and `__R300ResolveMultisampledColorBuffer` writes `SU_REG_DEST`.

The register map is [registers.toml](registers.toml); [registers.md](registers.md) is the generated table. `SU_REG_DEST` (0x42c8) is carried by the [pipes](../pipes/README.md) unit; it is described here because the broadcast rule governs every register of this and the neighbouring blocks. Shared facts (widths, bring-up through the ring, interrupts, byte order, stall rules) are in [cp](../cp/README.md).

Grades follow [AGENTS.md](../../AGENTS.md) section 5. **Established** means AMD's *Radeon R3xx 3D Register Reference* rev 1.0 (2008-02-25, "R3xx") or *Radeon R5xx Acceleration* rev 1.5 (2010-06-08, "R5xx") states it. A whole IRIX routine read establishes what the routine does; for what the chip does it is only **inferred**. **Established** is public Linux or Mesa code.

## What the unit does

- **Culling.** `SU_CULL_MODE`: `CULL_FRONT` (bit 0) and `CULL_BACK` (bit 1) cull front- and back-facing triangles; `FACE` (bit 2) is XORed with the sign of the cross product, 0 meaning a positive cross product is front (counter-clockwise) and 1 meaning a negative one is front. Established as AMD text (R3xx register table).
- **Depth.** `SU_DEPTH_SCALE` (reset 0x3F800000, 1.0) and `SU_DEPTH_OFFSET` are single-precision floats applied to depth before it becomes fixed point. Established.
- **Polygon offset.** `SU_POLY_OFFSET_FRONT_SCALE`, `_FRONT_OFFSET`, `_BACK_SCALE`, `_BACK_OFFSET` are IEEE floats applied after the Z scale and offset (range 0 to 2^24-1); the scale multiplies the slope, computed in subpixels: 1/12 pixel when `GB_TILE_CONFIG` bit 16 is clear and 1/16 when set (**established**, AMD R3xx p. 31, `GB_TILE_CONFIG.SUBPIXEL`; p. 44 for the slope). `SU_POLY_OFFSET_ENABLE`: `FRONT_ENABLE` (0), `BACK_ENABLE` (1) and `PARA_ENABLE` (2), which forces parallelograms (points and lines) to count as front-facing for the offset and needs `FRONT_ENABLE` too. Established.
- **Cylindrical wrapping.** `SU_TEX_WRAP` has one bit per texture coordinate component: `T0C0` to `T7C3`, eight textures by four components, 32 bits. AMD calls the bits "enables for cylindrical wrapping" and gives no more (established for the bit layout); that a set bit makes the coordinate interpolate the short way round, as in the usual definition of cylindrical wrapping, is **inferred** from the name.
- **Pipe select.** `SU_REG_DEST` (0x42c8), bits 3:0, selects which of the two pixel pipes receives a register read or write: bit 0 pipe 0, bit 3 pipe 1. A write reaches both pipes unless this register restricts it. See [Pipes and register broadcast](#pipes-and-register-broadcast).

## Register map

Nine registers, 0x42a0 to 0x42c4, in [registers.toml](registers.toml) from the R3xx reference (grade established); `SU_REG_DEST` is in the pipes unit. The R5xx `SU_PERF` register is outside this map.

## Reset values

From AMD's default column (**established** as AMD text, **inferred** for these boards): `SU_DEPTH_SCALE` 0x3F800000; `SU_REG_DEST` 0xF; every other register 0x0 (no culling, no offset, no wrapping). A value read after the IRIX 3D stack has run is not a reset value; its initialiser shadows are in [What IRIX does](#what-irix-does).

## Pipes and register broadcast

| Fact | Grade |
|---|---|
| The R300 has two pixel pipes; register writes go to both unless `SU_REG_DEST` restricts them. Bit 0 enables pipe 0 and bit 3 pipe 1; reset 0xf. | established (R3xx pages 45 and 96) |
| Mesa selects pipe 1 with bit 3 on RV380 and older and bit 1 on later two-pipe parts, restoring 0xf afterwards. | established (Mesa `r300_emit.c` at cb0e78684ac5) |
| Linux configures R300 and R350 as two raster pipes, except the one-pipe variants `1002:4144` and `1002:4148`, and uses one Z pipe in its set-up code; what that count means for the Z registers is not defined by AMD. | established (Linux `r300.c` at db2ddb871435); meaning unknown |
| SGI's "eight pixel pipelines" for the R350 counts pixels per clock, not these two register pipes. | inferred |

How this broadcast steers the per-pipe Z-pass counters and the Hi-Z RAM is on the [zb](../zb/README.md#pipes-and-the-z-pass-counters) page and in the [pipes](../pipes/README.md) unit. A pipe left selected after a write silently drops later writes for the other pipe (inferred from the broadcast rule); software restores 0xf.

## What IRIX does

- **Loaders.** `__R300UpdateHWState` writes `SU_POLY_OFFSET_ENABLE` and `SU_CULL_MODE` from shadow words and, when the enable shadow has bit 0 or 1 set, the four polygon-offset registers; `__R300LoadContext` writes `SU_DEPTH_OFFSET` and the rest ([state loaders](../../software/model-contract/r300-stream-state-loaders.md#__r300updatehwstate-0x7cf5a0)). **Established** for the routines read.
- **Pipe select.** `__R300ResolveMultisampledColorBuffer` writes `SU_REG_DEST`; the values it writes were not decoded (**unknown**, settled by reading that routine's packet words in the 6.5.30 `fglrx_dri64.so`). The Onyx4 diagnostic `olsg` (`run_ram_test`) writes it with 0xf, 0x2, 0xf and 0x1 in four places (read as a call list, [reading](../../software/diagnostics/readings/usr-diags-SG-bin-olsg.md)); the second-pipe value 0x2 is not AMD's bit 3 for the R300. The GL occlusion query agrees: it writes 1, then 2, then 0xf around its two `ZB_ZPASS_ADDR` writes ([zb](../zb/README.md#what-irix-does)). Mesa uses bit 1 for later two-pipe parts and bit 3 for the RV380 and older. Which chip these IRIX paths target, and so whether an R300 or R350 honours bit 1 as the second pipe, is **unknown**, settled by the chip-select tests in the GL module's occlusion-query routine (the board-record field that picks the two-step form); the AMD R3xx table is the only source for bit 3. No constant-offset write to `SU_REG_DEST` exists at attach or in the CP start-up ([bring-up](../cp/README.md#bring-up-through-the-command-processor)).
- **Polygon offset values** in the IRIX stream come from GL's `glPolygonOffset`; the per-draw conversion and any units in the shadow words are in the state loader reading.
- **`SU_TEX_WRAP`.** The kernel object and X module never write it. The GL module's context loader (`__R300LoadContext`) emits it with header 0x10a8 from a shadow word, and the only store to that shadow is a zero in the state initialiser (`__R300InitRegs`), so IRIX writes 0 (no cylindrical wrapping). **Inferred**: only the constant-offset stores in the GL module that was read were scanned. The other two GL modules were not checked, so whether any of them stores a nonzero value is **unknown**; scanning `fglrx_dri.so` and the 6.5.22 `fglrx_dri64.so` for stores into that shadow would settle it.

## Bring-up sequence and ordering

The SU is programmed through the ring with the other raster state ([bring-up](../cp/README.md#bring-up-through-the-command-processor)). `GA_SOFT_RESET` does not reset the SU: the 3D soft reset loses all state except the GA and SU blocks (R5xx 10.2.1; [ga](../ga/README.md#reset-ga_soft_reset)). **Established** as AMD text, **inferred** for the R300 and R350. The SU registers are not on AMD's stall lists ([stalls](../cp/README.md#timing-and-ordering-of-3d-register-writes)).

## Interrupts, DMA and byte order

The SU raises no interrupt and masters no bus. Registers are 32-bit little-endian words with 8, 16 or 32-bit access (R3xx); the floats are IEEE single precision in the register's natural word order, and IRIX stores them as words ([byte order](../cp/README.md#byte-order)). There is no swap control.

## Error behaviour

No register reports an error. A back-face cull with `FACE` wrong culls the wrong side; no other failure shape is documented. Behaviour for non-finite floats in the scale and offset registers is **unknown**, settled by an AMD document stating the set-up unit's special-value rules.

## Timing and ordering

Polygon-offset and cull writes take effect for primitives after them in the stream. `SU_REG_DEST` is state that stays until written again; a write to a pipe-specific block between a restrict and its restore reaches only the selected pipes ([Pipes and register broadcast](#pipes-and-register-broadcast)). Other ordering: [cp](../cp/README.md#timing-and-ordering-of-3d-register-writes).

## Revision differences

R300 and R350 carry the same SU registers in public code. R420 writes `SU_REG_DEST` as `(1 << pipes) - 1` for four pipes ([R420 over R300](../display/r350-r420-delta.md#r420-over-r300)); the R5xx adds `SU_PERF` and a polymode work-around bit ([errata](#errata-and-driver-workarounds)). **Established** and AMD text for the R5xx.

## Pixel formats and arithmetic

- **Depth path.** Depth is scaled by `SU_DEPTH_SCALE` and offset by `SU_DEPTH_OFFSET` "before conversion to FXP", and the polygon offset is applied after the Z scale and offset in the range 0 to 2^24-1. Established as AMD text for the order and the range; the rounding of the final float-to-fixed conversion is **unknown** (no AMD text), settled by an AMD document defining the conversion; no shipped software depends on it.
- **Polygon offset formula.** AMD says the scale applies to a slope computed in subpixels and the offset is added; that the result is `scale * slope + offset` is **inferred** from that text and the GL definition. The exact slope measure (the larger of the two gradients or their magnitude) is **unknown** from the R3xx text, settled by an AMD document defining the set-up unit's slope.

## Algorithms

- **Face determination:** the sign of the cross product XORed with `FACE` (R3xx table); that the cross product is of the screen-space edges is **inferred**.
- **Cylindrical wrap:** per coordinate, interpolate across the shorter path when the bit is set (**inferred** from the name, as above).
- **Broadcast select:** one bit per pipe, applied to every following register write and read until changed (R3xx table: "register read/write"; that it persists is **inferred**).

## Errata and driver workarounds

- **Facing bit with polygon mode (R5xx 10.9.1).** Lines and points that come from a polygon-mode triangle lose the facing information between the SU and the scan converter and are always "forward facing" in the shader's facing bit; culling still works. The R5xx has a mode, set by writing 31 into `SU_PERF.PERF3_SEL`, that puts the facing into the sign of the colours. The note says "just as R4xx"; it makes no statement for R300, so the same limit there is **inferred**.
- No SU erratum or driver workaround is recorded for the R300 or R350 in public Linux or Mesa code. The bit 3 versus bit 1 choice for the second pipe is a family encoding, not a workaround.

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

Last read at af708b447d60 on 2026-12-24: 3 gaps fixed, 0 hardware-only, 6 model approximations listed below.

- `SU_DEPTH_SCALE` and `SU_DEPTH_OFFSET` are stored but never applied to depth, so a value other than the reset is ignored without a refusal.
- `SU_DEPTH_SCALE` powers on as 0 in the model; the page gives 0x3F800000 (inferred from AMD's default column).
- Depth is rounded to the nearest value of the buffer's width and a fragment with depth outside 0..1 is discarded, both of which the model calls approximations. Partial: the chip's rounding, pending an AMD document defining the conversion.
- Polygon offset enabled: the model refuses the draw with a note and applies no offset. Partial: the slope measure, pending an AMD document defining the set-up unit's slope.
- `SU_TEX_WRAP` is stored and never applied to texture coordinates. Partial: whether any other IRIX GL module stores a nonzero value.
- `SU_REG_DEST` is stored unmasked on R300 and R350, and one pipe is modelled, so a pipe restriction has no effect. Partial: whether the R300 or R350 honours bit 1 as the second pipe, settled by the chip-select tests in the GL occlusion-query routine.
