# zb: Z buffer registers

The Z buffer unit (ZB) of the R3xx-class FireGL chips (R300 in the FireGL X1, R350 in the X2) does the depth and stencil tests, owns the Z cache, the hierarchical Z (Hi-Z) RAM, the Z mask RAM used for fast clears and compression, and the per-pipe Z-pass counters. Other names: "ZB_*" in the public headers, depth buffer, stencil, Hyper-Z (Hi-Z, fast Z clear, Z compression), occlusion counter. The Z mask registers `ZB_ZMASK_*` carry Mesa names only. In the IRIX GL module `__R300UpdateHWState`, `__R300LoadContext`, `__R300FastZStencilClear` and `__R300ResolveMultisampledColorBuffer` write them.

The register map is [registers.toml](registers.toml); [registers.md](registers.md) is the generated table. The Hi-Z RAM, Z-pass counter and bandwidth registers (`ZB_BW_CNTL`, `ZB_HIZ_*`, `ZB_ZPASS_*`) are carried by the [pipes](../pipes/README.md) unit and described here too, because they belong to this block. Shared facts (bring-up through the ring, interrupts, byte order, stall rules) are in [cp](../cp/README.md). Compression, tiling and the Z formats have their own pages: [engine facts, compression](../../software/model-contract/r300-engine-facts.md#4-compression-hyper-z-z-mask-and-colour-mask), [tiling, depth](../../software/linux-sn2/r300-tiling.md#5-depth), [formats, Z buffer](../../software/linux-sn2/r300-formats.md#3-z-buffer).

Grades follow [AGENTS.md](../../AGENTS.md) section 5. **Established** means AMD's *Radeon R3xx 3D Register Reference* rev 1.0 (2008-02-25, "R3xx") or *Radeon R5xx Acceleration* rev 1.5 (2010-06-08, "R5xx") states it. A whole IRIX routine read establishes what the routine does; for what the chip does it is only **inferred**. **Established** is public Linux or Mesa code.

## What the unit does

- **`ZB_CNTL`** (0x4f00): `STENCIL_ENABLE` (0), `Z_ENABLE` (1), `ZWRITEENABLE` (2), `ZSIGNED_COMPARE` (3, for W-buffering), `STENCIL_FRONT_BACK` (4: use the `_BF` stencil fields for back-facing quads). **`ZB_ZSTENCILCNTL`** (0x4f04): `ZFUNC` (2:0: never, less, less-or-equal, equal, greater-or-equal, greater, not-equal, always), and `STENCILFUNC`, `STENCILFAIL`, `STENCILZPASS`, `STENCILZFAIL` plus the same four `_BF` fields for back faces (`STENCILFUNC` uses the same eight functions as `ZFUNC`; the fail, z-pass and z-fail operations are 0 keep, 1 zero, 2 replace with the reference, 3 increment and clamp, 4 decrement and clamp, 5 invert, 6 increment and wrap, 7 decrement and wrap; z-pass also applies when the Z test is off). **`ZB_STENCILREFMASK`** (0x4f08): `STENCILREF` (7:0), `STENCILMASK` (15:8, ANDed with both the reference and the stored value before the test), `STENCILWRITEMASK` (23:16). Established. AMD does not say which operand of `ZFUNC` and `STENCILFUNC` is the incoming one; GL's convention (incoming against stored, reference against stored) is **inferred** from Mesa passing GL's functions through unchanged.
- **Format.** `ZB_FORMAT` (0x4f10): `DEPTHFORMAT` (3:0: 0 16-bit integer Z, 1 16-bit compressed 13E3 float, 2 24-bit integer Z with 8-bit stencil in the low bits), `INVERT` (4: count leading 0s or 1s in 13E3), `PEQ8` (5: the register description says "This bit is unused", then lists 0 = 7 bytes per plane equation with 1 byte for stencil and 1 = 8 bytes with none; the bit is writable and AMD states it has no effect; the two byte counts it lists are not tied to any other field). `ZB_DEPTHOFFSET` (0x4f20, bits 31:5), `ZB_DEPTHPITCH` (0x4f24: pitch 13:2 in units of 4 pixels, `DEPTHMACROTILE` 16 (2 KB aligned), `DEPTHMICROTILE` 18:17 (0 linear, 1 tiled, 2 square-tiled for 16-bit), `DEPTHENDIAN` 20:19), `ZB_DEPTHCLEARVALUE` (0x4f28: the value every Z in a block takes when the block's Z mask is 0; in 24-bit mode the stencil byte is also updated whether stencil is enabled or not), `ZB_DEPTHXY_OFFSET` (0x4f60: x 11:1 and y 27:17 offsets, multiples of 32). Established.
- **Position in the pipe.** `ZB_ZTOP` (0x4f14): 1 puts Z at the top (after the scan converter, so rejected quads never reach the shader), 0 at the bottom (after the fog unit). Established.
- **Cache.** `ZB_ZCACHE_CTLSTAT` (0x4f18): `ZC_FLUSH` (0) writes dirty lines, `ZC_FREE` (1) invalidates tags, both together purge; both are sticky and clear themselves; `ZC_BUSY` (31) is listed with idle and busy values but the guide's description reads "This bit is unused", so it is no status indicator (the field is listed as the guide lists it, hence the established grade in the table). Established.
- **Bandwidth.** `ZB_BW_CNTL` (0x4f1c): `HIZ_ENABLE` (0), `HIZ_MIN` (1: update Hi-Z with the minimum, else maximum), `FAST_FILL` (2: use `ZB_DEPTHCLEARVALUE` for blocks whose mask says clear), `RD_COMP_ENABLE` (3), `WR_COMP_ENABLE` (4), `ZB_CB_CLEAR` (5: the Z buffer helps the colour buffer clear part of a region, taking the colour from `ZB_DEPTHCLEARVALUE`; the Z cache then writes whole cache lines without a read, so a partly touched micro-tile leaves its untouched part undefined), `FORCE_COMPRESSED_STENCIL_VALUE` (6: while set, every compressed stencil value becomes the old value with the write-masked reference merged in, so a stencil clear avoids needless decompression; AMD, R3xx page 92). Established.
- **Z mask RAM** (`ZB_ZMASK_OFFSET` 0x4f30, `_PITCH` 0x4f34, `_WRINDEX` 0x4f38, `_DWORD` 0x4f3c, `_RDINDEX` 0x4f40): names and offsets are from Mesa only; no AMD document describes them. Graded **inferred**, as in the register map and [registers.toml](registers.toml); the register contents and index behaviour are **unknown**, settled by an AMD document describing the Z mask RAM.

## Register map

[registers.toml](registers.toml) lists the AMD-defined Z registers (grade established) and the five Z mask registers (name source Mesa, grade inferred). The Hi-Z, Z-pass and `ZB_BW_CNTL` registers are in the [pipes](../pipes/README.md) map. Two vector entries (0x30040, 0x40040) record the pitch and tiling values Mesa writes to `ZB_DEPTHPITCH` ([tiling](../../software/linux-sn2/r300-tiling.md#32-zb_depthpitch--0x00040040-and-the-other-values-mesa-writes)). Linux and Mesa agree on every offset.

## Reset values

AMD's default column (**established** as AMD text, **inferred** for these boards): every ZB field is 0x0, including `ZB_BW_CNTL`, `ZB_HIZ_*`, `ZB_ZPASS_DATA` and `ZB_ZPASS_ADDR`. The Z mask registers have no stated default (**unknown**). The contents of the Hi-Z RAM, Z mask RAM and Z cache at reset are not stated (**unknown**), settled by an AMD document stating the power-on contents of these memories. A value read after the IRIX 3D stack has run is not a reset value.

## What IRIX does

- **State initialiser** `__R300InitRegs` shadows `ZB_CNTL` as 0x10 (front/back stencil select) and `ZB_STENCILREFMASK` as 0xffff00 ([initialiser](../../software/model-contract/r300-stream-state-loaders.md#__r300initregs-0x7d81b0)). **Established.**
- **Per draw** the loaders write `ZB_CNTL`, `ZB_ZSTENCILCNTL`, `ZB_STENCILREFMASK`, `ZB_ZTOP`, `ZB_ZCACHE_CTLSTAT`, `ZB_BW_CNTL` and `ZB_DEPTHCLEARVALUE`; `__R300LoadContext` writes `ZB_FORMAT`, `ZB_DEPTHOFFSET`, `ZB_DEPTHPITCH`, `ZB_ZMASK_OFFSET`, `ZB_ZMASK_PITCH`, the Hi-Z registers and the Z-pass pair in its list ([3D state](../../software/model-contract/r300-stream-3d-state.md#3-what-__r300loadcontext-writes-register-set-inferred)). **Inferred** for the Z-pass pair (a constant scan); the values written are in the last bullet of this section.
- **Clears.** `__R300FastZStencilClear` writes `ZB_ZCACHE_CTLSTAT` = 3 before a Z-mask clear, clears bit 0 of `ZB_BW_CNTL` around the clear (shadow AND 0xfffffffe, then restored) and emits the clear-Z-mask (0x32) and optional clear-Hi-Z (0x37) packets ([clears](../../software/model-contract/r300-stream-3d-state.md#7-clears)). **Established** for the stores named.
- **Memory.** The kernel splits the card's local memory into Z mask, Hi-Z, colour mask and visible and invisible frame-buffer regions ([compression](../../software/model-contract/r300-engine-facts.md#4-compression-hyper-z-z-mask-and-colour-mask)). **Established** as kernel behaviour.
- **No driver site** was found for `ZB_HIZ_WRINDEX`, `ZB_HIZ_DWORD`, `ZB_HIZ_RDINDEX` or `ZB_ZPASS_*` in the kernel object or X module inventory; the GL libraries never touch the Hi-Z index ports or `ZB_HIZ_DWORD` (a scan of the 64-bit and both 32-bit GL modules for their packet headers found none; **established**). They write `ZB_HIZ_OFFSET` and `ZB_HIZ_PITCH` from the context loader (the pitch from the surface record, the offset as the record's Hi-Z address halved), `ZB_ZPASS_DATA` only with 0 (at context load and around an occlusion query) and `ZB_ZPASS_ADDR` only from the occlusion-query code, with the address of a 32-byte result slot (and, when a device-configuration field in the board record selects the two-step form, a second address 16 bytes on, with `SU_REG_DEST` written 1, then 2, then 0xf around the two address writes: bit 1, not AMD's bit 3 for the R300, selects the second pipe, which [su](../su/README.md#what-irix-does) records as unresolved). The driver preloads the result words with 0xffffffff and polls memory; it never reads `ZB_ZPASS_DATA` through a register (**established**, constant-offset scan; two query routines only skimmed).

## Pipes and the Z-pass counters

- **Two pipes, per-pipe state.** `SU_REG_DEST` (0x42c8) decides which pipe a register write reaches ([su](../su/README.md#pipes-and-register-broadcast)). The ZB keeps per-pipe Z-pass counters and Hi-Z RAMs.
- **`ZB_ZPASS_DATA` (0x4f58).** The count of passed Z components since it was last written, per pipe; writing sets the count to the value written. Established (R3xx pages 97 and 98). Whether a component is a sample, a pixel or a quad lane is not stated: **unknown**, settled by an AMD document on the occlusion counter.
- **`ZB_ZPASS_ADDR` (0x4f5c).** Writing a dword address (bits 31:2) makes each selected pipe store its `ZB_ZPASS_DATA` to memory at that address. A broadcast write makes both pipes store to the same address in no guaranteed order, so software selects pipe 0 with `SU_REG_DEST`, writes one address, selects pipe 1, writes a different address and re-enables both. Established (R3xx page 97). Mesa does that: zero the count at query start, one pipe-select and address pair per pipe at consecutive dwords at query end, and add the words on the host (**established**, Mesa `r300_emit.c`, `r300_query.c`).
- **How counts divide between the pipes** depends on the tile assignment in `GB_TILE_CONFIG`, which AMD does not describe: **unknown**, and no public source gives it. A driver that sums the per-pipe counts cannot tell; software that reads one pipe alone would. Would be settled by an AMD document describing the tile-to-pipe assignment.
- **The store is a bus-master write.** Its byte order on this host is **unknown** ([byte order](#interrupts-dma-and-byte-order)); the address space it uses is the same question as the ring's ([cp](../cp/README.md#cp-dma-descriptors)).

## Hi-Z RAM

Hi-Z (hierarchical Z) keeps one 8-bit coarse Z per 4x4 block in an on-chip RAM, one per pipe, read by the scan converter to reject quads early. It needs both `SC_HYPERZ_EN.HZ_EN` and `ZB_BW_CNTL.HIZ_ENABLE` ([sc](../sc/README.md#what-the-unit-does)).

| Register | Offset | Behaviour | Grade |
|---|---|---|---|
| `ZB_BW_CNTL` | 0x4f1c | bit 0 `HIZ_ENABLE`, bit 1 `HIZ_MIN` | established (R3xx page 92) |
| `ZB_HIZ_OFFSET` | 0x4f44 | bits 16:2; per pipe, the RAM dword address for pixel (x, y) is `HIZ_OFFSET[16:3] + Y[11:3] * HIZ_PITCH[13:5] + X[11:5]`, 14 bits (the register fields are 15 bits wide, `HIZ_OFFSET` bits 16:2, so bit 2 of the offset is dropped by the address formula); a dword holds an 8-bit value for each of four 4x4 blocks | established (pages 95 and 96) |
| `ZB_HIZ_WRINDEX` | 0x4f48 | bits 16:2, dword-aligned start; each write to `ZB_HIZ_DWORD` advances it by two dwords because data is broadcast to both pipes; offset and pitch are not used on this path | established (page 96) |
| `ZB_HIZ_DWORD` | 0x4f4c | data port: four 8-bit values for a 2x2 group of 4x4 blocks; the byte for (X, Y) is at bit `16 * X[2] + 8 * Y[2]` | established (page 95) |
| `ZB_HIZ_RDINDEX` | 0x4f50 | bits 16:2; each read of `ZB_HIZ_DWORD` advances it by two | established (page 96) |
| `ZB_HIZ_PITCH` | 0x4f54 | bits 13:4 (the address formula uses only bits 13:5, so bit 4 has no stated use) | established (page 96) |

The host can write the RAM (broadcast) and read it back through the self-incrementing index. Which pipe a read returns when both are enabled and the RAM's size (the formula's address is 14 bits wide, so at most 16384 dwords per pipe; the index registers are 15 bits wide because each step is two dwords, one per pipe, which fits the same size, **inferred**) are **unknown**; settled by an AMD document that states them. The QEMU model's manual page (`docs/system/mips/sgi/hardware/ati-r300.rst` on `sgi-origami` at 632d1149b12c) gives 10240 dwords of Hi-Z per pipe from Mesa's chip table (**inferred**; not checked against Mesa here). Whether `SU_REG_DEST` steers reads is answered for the R5xx: the acceleration guide's HiZ example (R5xx rev 1.5 section 9.3, printed page 128) reads back a dword of pipeline 1 by writing `SU_REG_DEST.SELECT` = 1, then `ZB_HIZ_RINDEX` = 0 (the example's spelling of `ZB_HIZ_RDINDEX`), then reading `ZB_HIZ_DWORD` (**established** as AMD text for the R5xx, **inferred** for the R300 and R350). The example writes the value 1, which is bit 0 in both the R3xx assignment (bit 0 enables pipe 0, bit 3 pipe 1) and the R5xx one (bit n is logical pipe n), so it selects the first pipe; the comment's "pipeline 1" is read as that first pipe counted from one, **inferred** (the same example calls the other pipe "the second pipeline"). The read-back is therefore from pipe 0 by the register table's own encoding. Mesa programs the offset and pitch and clears Hi-Z with the clear-Hi-Z packet, never the index port ([engine facts](../../software/model-contract/r300-engine-facts.md#4-compression-hyper-z-z-mask-and-colour-mask), **inferred**). The same description with the per-pipe select is in the [pipes](../pipes/README.md#hi-z-ram) unit.

## Bring-up sequence and ordering

Programmed through the ring after the CP starts ([bring-up](../cp/README.md#bring-up-through-the-command-processor)). Z-mask and Hi-Z memory is carved out of local memory by the kernel before any draw. Ordering rules for the Z registers are under [Timing and ordering](#timing-and-ordering).

## Interrupts, DMA and byte order

The ZB raises no interrupt. It reads and writes the depth surface, the Z mask RAM and (by `ZB_ZPASS_ADDR`) a count by bus mastering through its cache. `ZB_DEPTHPITCH.DEPTHENDIAN` (20:19) swaps depth data: 0 none, 1 word, 2 dword, 3 half-dword (established as AMD text); IRIX writes 0 (no swap): the GL module's buffer validator builds the word from the record's pitch, tiling and microtiling bits and never touches bits 20:19, and no other writer sets them (**established**, constant-offset stores). `ZB_FORMAT` is likewise built there as 2 for a 24-bit depth buffer and 0 for 16-bit; `INVERT` and `PEQ8` are never set and other depths store nothing. Registers are 32-bit little-endian words ([byte order](../cp/README.md#byte-order)).

## Error behaviour

No register reports an error. Documented invalid cases (R5xx 10.4.4): Z fast fill and compression only work in micro-tiled mode; of the fast-fill, read-compression and write-compression combinations only four are valid (none; fast fill alone; fast fill with both compressions; fast fill with read compression only, to decompress), "all other combinations are invalid"; compression hangs 16-bit integer buffers with one or two samples. A Z and stencil buffer whose pitch or offset breaks the alignment rules gives wrong results (**inferred**). Established as AMD text for R5xx, **inferred** for the R300 and R350.

## Timing and ordering

- **Unpipelined** (stall the pipe until the ZB has drained; a run of them with no quad between costs one stall): `ZB_FORMAT`, `ZB_ZCACHE_CTLSTAT`, `ZB_BW_CNTL`, `ZB_DEPTHOFFSET`, `ZB_DEPTHPITCH`, `ZB_DEPTHCLEARVALUE`, `ZB_HIZ_OFFSET`, `ZB_ZPASS_DATA`, `ZB_ZPASS_ADDR`, `ZB_DEPTHXY_OFFSET`. **Pipelined:** `ZB_CNTL`, `ZB_ZSTENCILCNTL`, `ZB_STENCILREFMASK`, `ZB_HIZ_DWORD`.
- **`ZB_ZTOP`.** Switching it between 0 and 1 stalls the scan converter until every quad between it and the colour buffer has drained; writing the value it already holds costs nothing.
- **Cache flushes** take hundreds of cycles; flushing a clean cache takes one cycle (R5xx 10.5.3).
- Established as AMD text (R5xx 10.3.2.1), **inferred** for the R300 and R350 ([stalls](../cp/README.md#timing-and-ordering-of-3d-register-writes)).

## Revision differences

- **R300 and R350:** same ZB registers in public code (established). The R5xx guide (10.4.9) says 8x8 Z plane compression starts with the RV350, which makes the R300's 4x4; the R350 is not named, so its mode is **inferred** to be 4x4.
- **RV350 and later:** 8x8 Z plane compression, selected by `GB_Z_PEQ_CONFIG`; when compression is off the mode must be 4x4 so the GA and ZB agree on the plane equation (R5xx 10.4.9); `ZB_FORMAT.PEQ8` is marked unused in the R3xx table. Switching the subpixel mode (1/12 to 1/16) leaves a compressed Z buffer incompatible, so it must be re-initialised (R5xx 10.4.3).
- **R420:** four pipes make the per-pipe state four-way ([R420 over R300](../display/r350-r420-delta.md#r420-over-r300)). **R5xx:** double Z (10.1.15).

## Pixel formats and arithmetic

- **Depth formats:** 16-bit integer, 16-bit compressed 13E3 (by its name a float of 13 mantissa and 3 exponent bits, **inferred**; AMD says only that `INVERT` selects counting leading 0s or leading 1s), 24-bit integer with 8-bit stencil in the low bits. Established as AMD text ([formats](../../software/linux-sn2/r300-formats.md#31-zb_formatdepthformat)).
- **Hi-Z byte:** an 8-bit value per 4x4 block, minimum or maximum per `HIZ_MIN`, adjusted in the scan converter by `SC_HYPERZ_EN.HZ_ADJ`.
- **Plane equations and compression:** `PEQ8` is documented as unused, and its listed values would be 7 bytes per plane equation with 1 byte for stencil, or 8 bytes with none (R3xx and R5xx tables, the same words in both); the exact compression algorithm is **unknown**, settled by an AMD document describing it (the R5xx guide gives only the feature list). Where Z is bit-exact against the compare: **unknown** for the rounding of interpolated Z, settled by an AMD document defining the interpolation and compare precision; no shipped software depends on it.

## Algorithms

- **Z-top placement.** Z belongs at the top for performance; it has to be at the bottom when an alpha function is on, the shader uses texkill, chroma-key cull is on, or W-buffering is used. If the Z and stencil contents cannot change (Z test off or write mask off, and stencil off, write mask off or all operations keep), Z may stay at the top even with the first three (R5xx 10.4.5). Established as AMD text.
- **Fast clear.** With fast fill on, a block whose mask value is 0 reads as `ZB_DEPTHCLEARVALUE`; the Z mask is set to 0 for all 4x4 tiles of the drawing window and no explicit clear is needed ([compression](../../software/model-contract/r300-engine-facts.md#4-compression-hyper-z-z-mask-and-colour-mask)).
- **Colour-clear sharing.** `ZB_CB_CLEAR` lets the Z buffer clear half of a colour buffer while the colour buffer clears the other half, reaching full memory bandwidth, with `ZB_DEPTHOFFSET` at the midpoint of the colour buffer and the pitch matching; no dithering (R5xx 10.8.4).
- **Stencil and Z test:** compare per `ZFUNC` and `STENCILFUNC` against the reference and mask; the write follows the four fail, Z-fail and Z-pass operations per face.

## Errata and driver workarounds

- **Z fast fill and compression combinations** and the 16-bit integer compression hang above (R5xx 10.4.4). Drivers must avoid the invalid combinations.
- **Subpixel mode switch** invalidates compressed Z (R5xx 10.4.3).
- **Dithered 16-bit clears:** Z-buffer colour clears and fast mask clears are not dithered, so for a 16-bit buffer with dithering on, a clear colour that dithering would change needs a full-window rectangle write (R5xx 10.4.7).
- No ZB erratum is recorded for the R300 or R350 in public Linux or Mesa code; Mesa leaves Hyper-Z off unless the environment turns it on ([out of scope](../../software/linux-sn2/r300-out-of-scope.md#32-hyper-z-and-the-z-mask-off-unless-the-environment-turns-it-on)).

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

## Cold read

Last read at af708b447d60 on 2026-12-24: 3 gaps fixed, 7 hardware-only, 7 model approximations listed below.

- Interpolated Z rounding: the model rounds to the nearest value of the buffer's width, because no source gives the rounding. Partial: the rounding of interpolated Z, unsettled.
- Hi-Z and Z-mask RAM are not modelled: draws with `HIZ_ENABLE`, fast fill or a compression bit are refused, and the Hi-Z and Z-mask clears do nothing.
- `ZB_CB_CLEAR` writes only the covered pixels; the untouched part of a micro-tile that this page calls undefined is not modelled, and depth or stencil test with the bit set is refused.
- Occlusion: `ZB_ZPASS_DATA` and `ZB_ZPASS_ADDR` are stored but nothing is counted and no result is written. Partial: whether a count is a sample, pixel or quad lane, the split of counts between pipes, and the byte order of the result store.
- `ZC_FLUSH` and `ZC_FREE` do nothing and the cache has no timing, so the hundreds-of-cycles flush cost is not modelled.
- Byte-swapped depth (`DEPTHENDIAN` 1 to 3) is refused; the model draws only no-swap surfaces.
- `ZB_FORMAT` 1 (13E3 compressed) is refused, and no compression memory exists. Partial: the compression algorithm and `PEQ8` layout.
