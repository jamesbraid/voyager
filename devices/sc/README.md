# sc: scan converter registers

The scan converter (SC) of the R3xx-class FireGL chips (R300 in the FireGL X1, R350 in the X2) turns set-up primitives into quads of samples and decides which samples are covered: edge rules, clip rectangles, the scissor, the screen-door mask and the hierarchical Z enable. Other names: "SC_*" in the public headers, the rasteriser, "scan converter and clipping", clip rule, Hyper-Z enable. In the IRIX 3D driver the routines `__R300DRMSubmitPM4`, `__R300UpdateHWState`, `__R300AccumClear`, `__R300FastZStencilClear` and `__R300ResolveMultisampledColorBuffer` write these registers.

The register map is [registers.toml](registers.toml); [registers.md](registers.md) is the generated table. Shared facts (widths, bring-up through the ring, interrupts, byte order, stall rules) are in [cp](../cp/README.md). The IRIX clip and scissor handling has its own full reading: [clip rectangles and the scissor](../../software/model-contract/r300-stream-clip-scissor.md).

Grades follow [AGENTS.md](../../AGENTS.md) section 5. **Established** means AMD's *Radeon R3xx 3D Register Reference* rev 1.0 (2008-02-25, "R3xx") or *Radeon R5xx Acceleration* rev 1.5 (2010-06-08, "R5xx") states it. A whole IRIX routine read establishes what the routine does; for what the chip does it is only **inferred**. **Established** is public Linux or Mesa code.

## What the unit does

- **Clip rectangles.** `SC_CLIP_0_A` to `SC_CLIP_3_B`: four rectangles, each as an A register (`XS0` bits 12:0, `YS0` bits 25:13: left and upper edge) and a B register (`XS1`, `YS1`: right and lower edge). Established. AMD does not say whether the right and lower edges are inclusive or what the 1440 offset IRIX adds means; IRIX writes the exclusive end minus 1 plus 1440, which treats the edges as inclusive (established, [bias](../../software/model-contract/r300-stream-clip-scissor.md#2-clip-rectangles-the-submit-routine)). For the silicon this is **unknown**, settled by an AMD document on the scan converter's coordinate space; an emulator author takes the IRIX reading.
- **Clip rule.** `SC_CLIP_RULE` (16 bits) is a boolean function of the four "inside" flags: the flags form a 4-bit number and bit n of the rule says whether a pixel with that number is visible. So 0xfffe means inside at least one rectangle and 0xffff means everything visible. Established (R3xx; R5xx page 203). AMD does not say which rectangle is which bit of the flag number. Linux writes 0xaaaa for one rectangle and 0xeeee for two (`r300_cliprect_cntl` in `drivers/gpu/drm/radeon/r300_cmdbuf.c`), so rectangle 0 is flag bit 0 and rectangle 1 is bit 1 (**inferred**).
- **Scissor.** `SC_SCISSOR0` and `SC_SCISSOR1` hold the left, upper, right and lower edges in the same 13-bit fields. Established.
- **Screen door.** `SC_SCREENDOOR` (23:0) is a 24-bit sample mask: 1 means the sample may be covered (established). Which bit belongs to which pixel and sample of a quad is not stated; 24 bits fit six samples of four pixels (R5xx 10.4.6 numbers the samples that way), **inferred**, bit order **unknown**, settled by an AMD document on the screen door. IRIX only ever writes 0xffffff (all open).
- **Edge rules.** `SC_EDGERULE` has six 5-bit fields that say what happens when an edge falls exactly on a sample: `ER_TRI` (4:0), `ER_POINT` (9:5), `ER_LINE_LR` (14:10), `ER_LINE_RL` (19:15), `ER_LINE_TB` (24:20), `ER_LINE_BT` (29:25). For values 0 to 15, bit 0 concerns a sample on a horizontal-bottom edge, bit 1 horizontal-top, bit 2 right, bit 3 left; for 16 to 31, bit 0 vertical-right, bit 1 vertical-left, bit 2 bottom, bit 3 top. Whether a set bit means in or out is the polarity question below. The field layout is established as AMD text (R3xx pages 36 to 38). AMD's value table for `ER_TRI` also differs from the other five fields' tables in entries 20 to 27 (top and bottom swapped); only values 16 to 31 are affected and IRIX and Mesa write 5 and 9 for the triangle and point fields, so nothing shipped depends on it (the other IRIX fields decode to 5, 9, 26 and 22 as `ER_LINE_LR`, `ER_LINE_RL`, `ER_LINE_TB`, `ER_LINE_BT`). With the table's reading a set bit means the sample is out, so the triangle value 5 (bits 0 and 2 set) is "left in, right out, top in, bottom out", the usual top-left fill rule, which favours the table over the prose (**inferred**). The polarity is **inferred**, not AMD text: AMD's prose and its value table disagree (the prose reads a set bit as "in", the table lists value 0 as "all in"), this page follows the table, and which of the two is right is **unknown**; no published source settles it, and the routes tried are AMD's text and table, Linux and Mesa, and the reading on the linked page: [inferred rules](../../software/linux-sn2/r300-inferred-rules.md#5-rule-4-which-edge-is-the-top-of-a-point).
- **Hyper-Z enable.** `SC_HYPERZ_EN`: `HZ_EN` (0) enables hierarchical Z, `HZ_MAX` (1) computes max instead of min, `HZ_ADJ` (4:2) selects the adjustment added or subtracted from the computed z (1/256, 1/128, 1/64, 1/32, 1/16, 1/8, 1/4 or 1/2, shifted by the depth exponent), `HZ_Z0MIN` (5) and `HZ_Z0MAX` (6) say vertex 0 holds the minimum or maximum z. Hi-Z also needs `ZB_BW_CNTL.HIZ_ENABLE` ([zb](../zb/README.md#hi-z-ram)). Established.

## Register map

Fourteen registers, 0x43a4 to 0x43e8, in [registers.toml](registers.toml) from the R3xx reference (grade established). Linux and Mesa agree on every offset.

## Reset values

AMD's default column (**established** as AMD text, **inferred** for these boards): every SC field is 0x0, including the edge rules, the clip rule, the scissor and the screen door. A value read after the IRIX 3D stack has run is not a reset value; its shadows are in [What IRIX does](#what-irix-does).

## What IRIX does

- **Clip rule.** Six routines write `SC_CLIP_RULE` (eight writes): the submit routine `__R300DRMSubmitPM4` writes 0xfffe first when a submit has rectangles, 0xffff for a negative count and 0xffff last of every submit, followed by `SET_SCISSORS`; the accumulation clear, the override-rendering routines and the multisample resolve write 0xffffffff, whose upper half is reserved, and the read-back routine at 0x8a8a80 (6.5.22) writes 0xffff ([writers](../../software/model-contract/r300-stream-clip-scissor.md#1-every-writer-of-sc_clip_rule)). The resolve routine's long middle was not read, so it may hold further writes. **Established** for the writes listed.
- **Clip rectangles and bias.** The submit routine adds a fixed 1440 to both axes of every rectangle. The 3D scissor adds 1440 or 1088 by the subpixel precision of the module's copy of `GB_TILE_CONFIG`; on the R300 and R350 the copy always has the 1/12 select, so it is 1440 there too ([the bias](../../software/model-contract/r300-stream-clip-scissor.md#4-the-bias-1440-or-1088-and-what-the-record-word-is)). The scissor registers are written by `__R300WriteScissorRegisters` from shadow words ([scissors](../../software/model-contract/r300-stream-clip-scissor.md#3-the-3d-scissor-registers)). The submit's `SET_SCISSORS` packet carries 0 and 0x1fff1fff; the packet is laid out like the 2D clip registers, so it is not the 3D scissor (**inferred**, as in [the same page](../../software/model-contract/r300-stream-clip-scissor.md#2-clip-rectangles-the-submit-routine)). **Established.**
- **Edge rule and screen door.** The state initialiser shadows `SC_EDGERULE` = 0x2da49525 under mask 0xc0000000 and `SC_SCREENDOOR` = 0xffffff ([initialiser](../../software/model-contract/r300-stream-state-loaders.md#__r300initregs-0x7d81b0)). Mesa writes the same 0x2da49525; the point field decodes to 9. **Established** for the shadow value, **established** for the meaning.
- **Hyper-Z.** `__R300LoadContext` writes `SC_HYPERZ_EN`; `__R300FastZStencilClear` toggles it with `ZB_BW_CNTL` around a clear ([zb](../zb/README.md#what-irix-does)). **Established** for the routines read in part.

## Bring-up sequence and ordering

SC state is written through the ring after the CP starts ([bring-up](../cp/README.md#bring-up-through-the-command-processor)). **Every 3D operation must end with a register write to the SC, the US or a later block**; without it the SC and the rasterizer never signal idle and the last polygon is not flushed (R5xx 10.2.3) ([stalls](../cp/README.md#timing-and-ordering-of-3d-register-writes)). IRIX satisfies this by ending each submit with `SC_CLIP_RULE` = 0xffff and `SET_SCISSORS`. Established as AMD text, **inferred** for the R300 and R350.

## Interrupts, DMA and byte order

The SC raises no interrupt and masters no bus. Registers are 32-bit little-endian words with 8, 16 or 32-bit access; there is no swap control ([byte order](../cp/README.md#byte-order)).

## Error behaviour

No register reports an error. A scissor or clip rectangle whose right edge lies left of its left edge, or a rule that lets no sample through, gives an empty result at most; the hardware's reaction to the inverted rectangle is **unknown** (AMD does not state it), settled by an AMD document with the scan converter's corner cases. The same holds for the reset scissor (both registers 0): whether it is a one-pixel box at the origin, empty or off is unknown; IRIX never leaves it there (the override-rendering routines open the scissor with 0 and 0x3ffffff, and IRIX's empty scissor is 0x2001 in each word). Hi-Z combined with a quad that has different sample positions in point-sample mode must be switched off (R5xx 10.4.6; established as AMD text for the R5xx, **inferred** for the R300 and R350).

## Timing and ordering

`SC_HYPERZ_EN` and the clip registers are not on AMD's stall lists. The Z-top switch stalls the scan converter ([zb](../zb/README.md#timing-and-ordering)). The sub-sample positions set in `GB_MSPOS0/1` are written once per mode; `msbd0_x` of 8 is written as 7 (R3xx page 29, R5xx 10.4.6, quirk).

## Revision differences

R300 and R350 carry the same SC registers in public code. RV350 and later add the `GB_Z_PEQ_CONFIG` plane-equation format shared by the GA and ZB ([ga](../ga/README.md#revision-differences)). R420 adds more pipes but no SC register in the public tables ([R420 delta](../../software/linux-sn2/r420-delta.md#36-points-lines-and-the-rest-of-setup)).

## Pixel formats and arithmetic

Coordinates are 13-bit integers in the clip and scissor registers (window space, biased as above); samples are at the 1/12 or 1/16 subpixel grid set in `GB_TILE_CONFIG` (default 1/12 in public drivers). The screen door is a 24-bit sample mask (see above). Hi-Z min/max adjustment arithmetic: 1/256 to 1/2 shifted by the depth exponent (above).

## Algorithms

- **Coverage:** a sample is covered if it is inside the primitive under the edge rules for its edge type; the combination for points, lines (four directions) and triangles is in `SC_EDGERULE` ([points](../../software/linux-sn2/r300-points.md#3-which-pixels-a-point-covers)). The silicon's tie behaviour for a point's top edge is **unknown** and rests on Mesa's value; no published source settles it (routes tried: AMD's text, Linux and Mesa; [inferred rule 4](../../software/linux-sn2/r300-inferred-rules.md#5-rule-4-which-edge-is-the-top-of-a-point)).
- **Clip:** compute the four inside flags, index the 16-bit rule.
- **Multisample positions** in point-sample mode: `POS0` to `POS3` are the quad's pixels; in multisample mode all pixels share the pattern; unused samples must repeat a valid position (R5xx 10.4.6; established as AMD text for the R5xx, **inferred** for the R300 and R350, whose guide has no such text).

## Errata and driver workarounds

- **`msbd0_x` quirk:** the register value for a distance of 8 subpixels is 7, and bit 3 of the field (bit 31) must stay 0; values below 8 are literal. **Established** as AMD text in the R3xx guide (page 29, `MSBD0_X`) and in R5xx 10.4.6. IRIX shadows `GB_MSPOS0` and `GB_MSPOS1` as 0x66666666 and 0x06666666 at 1/12 and 0x78888888 and 0x08888888 at 1/16 ([state loaders](../../software/model-contract/r300-stream-state-loaders.md#__r300initregs-0x7d81b0)). Decoded against the fields (`MS_X0` to `MS_Y2` in bits 23:0, `MSBD0_Y` 27:24, `MSBD0_X` 31:28 in the first word; `MS_X3` to `MS_Y5` in 23:0 and `MSBD1` 27:24 in the second): at 1/12 every sample position and every distance is 6, the pixel centre, with no 8 involved; at 1/16 every sample position is 8 and `MSBD0_Y` and `MSBD1` are 8, but `MSBD0_X` is 7 where the distance is also 8, so IRIX applies the quirk to `MSBD0_X` and to no other field. **Established** (shadow values from `__R300InitRegs`).
- **Hi-Z with differing sample positions:** switch Hi-Z off (R5xx 10.4.6).
- No SC erratum or workaround is recorded for the R300 or R350 in public Linux or Mesa code.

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

Last read at af708b447d60 on 2026-12-24: 7 gaps fixed, 2 hardware-only, 6 model approximations listed below.

- Clip edges: the model takes IRIX's inclusive reading. Partial: whether the right and lower clip and scissor edges are inclusive on the silicon.
- Reset scissor: the model treats both words at 0 as off. Partial: whether the reset scissor is a one-pixel box at the origin, empty or off.
- Inverted rectangle: the model gives an empty result. Partial: the hardware's reaction to a right edge left of the left edge.
- Point top edge: the model takes the smaller window y. Partial: the silicon's tie for a point's top edge (hardware-only).
- Edge rules: the engine never reads `SC_EDGERULE`; points always use 9. Partial: the in/out polarity of the edge bits (hardware-only).
- Screen door: stored, not applied to coverage. Partial: which bit maps to which pixel and sample of a quad.
