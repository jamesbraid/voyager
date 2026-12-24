# pipes: per-pipe select and Z-buffer registers

This unit holds the registers of the R3xx-class FireGL boards (R300 in the FireGL X1, R350 in the X2) that decide which of the chip's two pixel pipes a write reaches, and the hierarchical Z RAM and occlusion counters that each pipe keeps. Other names: per-pipe registers, pipe select, quad pipes, "raster pipes" (`GB_*`), register broadcast, Hi-Z (hierarchical Z, `HIZ`), Z-pass or occlusion counter, `ZPASS`; in the IRIX driver the routines `__R300FastZStencilClear`, `__R300LoadContext` and `__R300ResolveMultisampledColorBuffer` write them. The registers that arrive with later or four-pipe parts sit here too: `GB_PIPE_SELECT` (R420), `GB_Z_PEQ_CONFIG` (from the RV350, not on the R300 or R350) and `DST_PIPE_CONFIG` (which Linux also writes on the R300 and R350). The rest of the register file is the [display](../display/README.md) unit.

The register map is [registers.toml](registers.toml), with every item graded and sourced: the registers of the R300 and R350 from AMD's R3xx 3D register reference, `GB_PIPE_SELECT`, `GB_Z_PEQ_CONFIG` and `DST_PIPE_CONFIG` from the R5xx guide and Linux. [registers.md](registers.md) is the generated reference table; the C, Rust, Python, JSON and genxml forms are under [generated/](../../generated/).

## How it works

- `su_reg_dest` selects the pixel pipes that receive register writes. A write reaches both pipes unless this register restricts it.
- `zb_bw_cntl` switches hierarchical Z on and off.
- The hierarchical Z RAM is reached through an index and a data port. Each pipe has its own copy, so each write to the data port advances the index by two dwords, one for each pipe. `zb_hiz_offset` and `zb_hiz_pitch` locate a block in it; the byte for a block sits in the data dword by its X and Y block position (see the register descriptions in [registers.md](registers.md)).
- `zb_zpass_data` counts samples that passed the Z test since it was last written, separately in each pipe. Writing a dword address to `zb_zpass_addr` makes each selected pipe store its count at that address.

## Behaviour

Grades follow [AGENTS.md](../../AGENTS.md) section 5. **Established** here means AMD's R3xx 3D Register Reference rev 1.0 states it (page numbers given); a whole IRIX routine read establishes what the routine does, and for what the chip does it is only inferred; the R3xx reference describes the R3xx family, so for these two boards a fact from it is established as AMD text and the registers' reset grade in [registers.toml](registers.toml) stays inferred (the document is not a measurement of these boards). **Established** is public Linux or Mesa code (Mesa at commit cb0e78684ac5, Linux at db2ddb871435).

### Pipes and register broadcast

- **Two pixel pipes, broadcast writes.** The R300 has two pixel pipes. Register writes go to both unless `SU_REG_DEST` (0x42c8) restricts them. `SU_REG_DEST` bits 3:0 select the destination pipes: bit 0 enables pipe 0 and bit 3 enables pipe 1. Established (R3xx reference p. 45 and p. 97).
- **Which bit is the second pipe.** Mesa's r300 driver selects pipe 1 with bit 3 on RV380 and older and bit 1 on later two-pipe parts, and restores 0xf afterwards (established, `r300_emit.c`).
- **Pipe count.** See [Pipe count encoding](#pipe-count-encoding) below; the Z pipe count and the "eight pixel pipelines" remark are there too.
- **R420.** Four pipes read from `GB_PIPE_SELECT` (bits 13:12 plus one), `SU_REG_DEST` written `(1 << pipes) - 1`, and the per-pipe state below becomes four-way ([r350-r420-delta.md](../display/r350-r420-delta.md#r420-over-r300)).

### Pipe count encoding

- **The field.** `GB_TILE_CONFIG` (0x4018) bits 3:1, `PIPE_COUNT`: 0 is RV350 (one pipe), 3 is R300 (two pipes), 6 is R420 with three pipes and 7 is R420 with four. Established (R3xx page 30 lists 0 and 3; R5xx 10.3.4.1 adds 6 and 7 and says hardware reduces the written value to the fused pipe count and reads the reduced value back). The field is the number of pipes, not a count of attached cards or pipe records: "pipe count 3" in the attach sequence means field value 3, which is two pipes, not three.
- **What IRIX writes.** The whole word 0x17, twice, at attach: `ENABLE` 1, `PIPE_COUNT` 3, 16-pixel tiles ([board-attachment.md](../display/board-attachment.md#first-register-writes-at-attach)). That is the two-pipe setting on both boards, with no device-ID test in the attach path read (**established**). `SU_REG_DEST` bits 0 and 3 are the two pipes it selects between.
- **Which parts have two.** Linux sets two raster ("GB") pipes for R300 and R350 parts and one for the R300 part `1002:4144` and the R350 part `1002:4148`, for which it writes `PIPE_COUNT` 0 (whole word 0x11), the register's reset value; for the others it writes the same 0x17 as IRIX (established, `r300_gpu_init`). Whether the FireGL X1 and X2 are ever one-pipe parts is not shown; IRIX writing the two-pipe word to both is the only evidence (**inferred**).
- **Z pipes.** Linux's R300 setup sets one Z pipe (`num_z_pipes = 1`), while AMD's text on the ZPASS and Hi-Z registers speaks of two; what Linux's Z pipe count means for these registers is **unknown**, settled by an AMD document defining `RADEON_INFO_NUM_Z_PIPES` for the R3xx.
- **"Eight pixel pipelines".** SGI's porting guide's figure for the R350 counts pixels per clock, not these two register pipes (**inferred**).

### Occlusion counts

| Register | Offset | Behaviour | Grade |
|---|---|---|---|
| `ZB_ZPASS_DATA` | 0x4f58 | count of Z-passed samples since it was last written, kept per pipe; a write sets the count to the value written | established (R3xx p. 97 to 98) |
| `ZB_ZPASS_ADDR` | 0x4f5c | writing a dword address (bits 31:2) makes each selected pipe store its `ZB_ZPASS_DATA` to memory at that address; a broadcast write makes both pipes store to the same address in no guaranteed order | established (R3xx p. 97) |

Software selects pipe 0 with `SU_REG_DEST`, writes one address, selects pipe 1, writes a different address, then re-enables both. Mesa zeroes `ZB_ZPASS_DATA` at query start, then at query end issues one `SU_REG_DEST` and `ZB_ZPASS_ADDR` pair per pipe at consecutive dwords and sums the per-pipe words on the host (established). How samples divide between the pipes depends on the tile assignment in `GB_TILE_CONFIG`, whose pipe mapping AMD does not describe: **unknown**, and no public source gives it; software that sums, as Mesa does, cannot tell. The shipped IRIX software was not found writing `ZB_ZPASS_*` (no driver site in the inventory; the GL libraries that would use a query were not read for it: **unknown** whether IRIX uses them, settled by reading the direct-rendering driver's query emission). The count goes to host memory by bus-master write; its byte order on this host is **unknown** ([byte order](../display/board-attachment.md#byte-order)).

### Hi-Z RAM

| Register | Offset | Behaviour | Grade |
|---|---|---|---|
| `ZB_BW_CNTL` | 0x4f1c | bit 0 `HIZ_ENABLE`, bit 1 `HIZ_MIN` | established (R3xx p. 92) |
| `ZB_HIZ_OFFSET` | 0x4f44 | bits 16:2; per pipe, the Hi-Z RAM dword address for pixel (x, y) is `HIZ_OFFSET[16:3] + Y[11:3] * HIZ_PITCH[13:5] + X[11:5]`, 14 bits (the register fields are 15 bits wide, `HIZ_OFFSET` bits 16:2, so bit 2 of the offset is dropped by the address formula); one dword holds an 8-bit value for each of four 4x4 blocks | established (p. 95 to 96) |
| `ZB_HIZ_WRINDEX` | 0x4f48 | bits 16:2, dword-aligned start; each write to `ZB_HIZ_DWORD` advances it by two dwords because the data is broadcast to both pipes; offset and pitch are not used on this path | established (p. 96) |
| `ZB_HIZ_DWORD` | 0x4f4c | the data port: four 8-bit values for a 2x2 group of 4x4 blocks; the byte for (X, Y) is at bit `16 * X[2] + 8 * Y[2]` | established (p. 95) |
| `ZB_HIZ_RDINDEX` | 0x4f50 | bits 16:2; each read of `ZB_HIZ_DWORD` advances it by two | established (p. 96) |
| `ZB_HIZ_PITCH` | 0x4f54 | bits 13:4 (the address formula uses only bits 13:5, so bit 4 has no stated use) | established (p. 96) |

The Hi-Z RAM is on chip, one per pipe; the host can write it (broadcast) and read it back through a self-incrementing index. Which pipe a read returns when both are enabled and the RAM's size (the formula's address is 14 bits wide, so at most 16384 dwords per pipe; the index registers are 15 bits wide because each step is two dwords, one per pipe, which fits the same size, **inferred**) are **unknown**; settled by an AMD document that states them. Mesa's chip table gives 10240 dwords per pipe for the R300, R350 and R420 (Mesa 26.2.4, `r300_chipset.c`; [r300-out-of-scope.md](../../software/linux-sn2/r300-out-of-scope.md#31-what-the-chips-offer-per-mesa)); that is the size the driver assumes, so as a statement about the chip it is **inferred**. Whether `SU_REG_DEST` steers reads is answered for the R5xx: the acceleration guide's HiZ example (R5xx rev 1.5 section 9.3, printed page 128) reads back a dword of pipeline 1 by writing `SU_REG_DEST.SELECT` = 1, then `ZB_HIZ_RINDEX` = 0, then reading `ZB_HIZ_DWORD` (**established** as AMD text for the R5xx, **inferred** for the R300 and R350). The example writes the value 1, which is bit 0 in both the R3xx assignment (bit 0 enables pipe 0, bit 3 pipe 1) and the R5xx one (bit n is logical pipe n), so it selects the first pipe; the comment's "pipeline 1" is read as that first pipe counted from one, **inferred** (the same example calls the other pipe "the second pipeline"). The read-back is therefore from pipe 0 by the register table's own encoding. Mesa programs `ZB_HIZ_OFFSET` and `ZB_HIZ_PITCH` and clears Hi-Z with the Type-3 `3D_CLEAR_HIZ` packet instead of the index port (**inferred** from Mesa not using the port).

## What IRIX does

- The 3D driver loads these registers as command-stream packets, not register writes: `__R300LoadContext` writes `ZB_HIZ_OFFSET` and `ZB_HIZ_PITCH` and (with the other state loaders) `ZB_BW_CNTL`; `__R300FastZStencilClear` clears bit 0 of `ZB_BW_CNTL` around a clear (written with the shadow ANDed with 0xfffffffe, then restored) and emits `3D_CLEAR_ZMASK` and an optional `3D_CLEAR_HIZ`; `__R300ResolveMultisampledColorBuffer` writes `SU_REG_DEST` ([the clears](../../software/model-contract/r300-stream-3d-state.md#7-clears), [state loaders](../../software/model-contract/r300-stream-state-loaders.md)). **Established** for the routines read in part; the multisample resolve writes `SU_REG_DEST` once, with 0xf (both pipes, the reset value). The occlusion-query end and write-back routines write 1, then 2, then 0xf, steering one `ZB_ZPASS_ADDR` write to each pipe, but only when a device-configuration field in the board record selects that form (otherwise a single broadcast write). The value 2 is bit 1, which AMD's R3xx text does not give as the second pipe (bit 3 is, and Mesa selects it with `1 << 3` on the R300 and R350), so whether that form is meant for these boards, or its second write reaches no pipe on them, is **unknown**: settled by reading both query routines in full and the field's value for an X1 or X2 board record. No other writer exists in the 64-bit and both 32-bit GL modules (**established**, header scan). `ZB_ZPASS_DATA` is written only with 0 and `ZB_ZPASS_ADDR` only by the occlusion-query code with the address of a 32-byte result slot (the GL module polls memory and never reads the count through a register). `ZB_HIZ_WRINDEX`, `_DWORD`, `_RDINDEX`, `GB_PIPE_SELECT`, `GB_Z_PEQ_CONFIG` and `DST_PIPE_CONFIG` have no driver site in the inventory ([mmio.jsonl](../../generated/inventory/mmio.jsonl)).
- The kernel splits the card's local memory into Z mask, Hi-Z, colour mask and visible and invisible frame-buffer regions ([r300-engine-facts.md](../../software/model-contract/r300-engine-facts.md#4-compression-hyper-z-z-mask-and-colour-mask)); that is a split of memory, not a use of the index registers.
- Software that saved or restored Hi-Z through `ZB_HIZ_WRINDEX` and `ZB_HIZ_DWORD` would depend on the RAM being readable; Mesa and IRIX use the clear packet instead, so neither depends on that ([inferred](../../software/model-contract/r300-engine-facts.md#4-compression-hyper-z-z-mask-and-colour-mask)).

## Reset values

AMD's default columns (R3xx reference): `SU_REG_DEST` 0xf (p. 45), `ZB_BW_CNTL`, `ZB_HIZ_OFFSET`, `ZB_HIZ_WRINDEX`, `ZB_HIZ_DWORD`, `ZB_HIZ_RDINDEX`, `ZB_HIZ_PITCH`, `ZB_ZPASS_DATA` and `ZB_ZPASS_ADDR` 0 (p. 92 to 98). Established as AMD text; the TOML records them with grade inferred. `GB_PIPE_SELECT` is not in the R3xx guide and Linux reads it only on the R420, so its reset on the R300 and R350 is **unknown** (the TOML records reset 0 with grade unknown). The R5xx guide (10.3.4.2, printed page 137) says its reset values "depend on fuses" (pipe IDs often 0 to 3) and that a read after hard reset returns them; its register table lists `PIPE_MASK` 0, `MAX_PIPE` 3 and `BAD_PIPES` 0xF, which contradicts the prose for `BAD_PIPES`, so the value is **inferred** at best for a four-pipe R420; a measurement of a real R420 or an AMD statement of the fuse encoding would settle it. `GB_Z_PEQ_CONFIG` is 0 in the R5xx guide; Linux's command checker refuses the register before the RV350 and the R300 and R350 come before it in its family order, so the register is **inferred** absent on these boards (settled by an AMD R3xx statement that it does not exist). `DST_PIPE_CONFIG` has no stated default. Linux sets its auto-configure bit with a read-modify-write after `GB_TILE_CONFIG`.

## Bring-up, ordering and interrupts

Linux's ring start writes the pipe configuration first: `GB_TILE_CONFIG`, a wait for idle and `DST_PIPE_CONFIG`, then `SU_REG_DEST` on R420 only (established). IRIX writes `GB_TILE_CONFIG` = 0x17 twice around `GA_SOFT_RESET` at attach and makes no constant-offset write to `SU_REG_DEST` at attach or CP start-up ([attach writes](../display/board-attachment.md#first-register-writes-at-attach)). Register writes to the per-pipe blocks are ordered with the rest of the command stream; selecting one pipe is a state that stays until `SU_REG_DEST` is written back to 0xf, so a failure to restore it silently drops later writes on the other pipe (inferred from the broadcast rule). The unit has no interrupt source and no bus-master transfer except the occlusion-count store above. Registers are little-endian 32-bit words.

## Error behaviour, revision differences and errata

- No register here reports an error. The R3xx register reference (rev 1.0, `SU_REG_DEST`, `ZB_HIZ_RDINDEX`, `ZB_HIZ_WRINDEX` and `ZB_ZPASS_ADDR` entries, text read in full) states two hazards and nothing more: a Hi-Z read or write index "must start on a DWORD boundary", and a broadcast `ZB_ZPASS_ADDR` write makes both pipes write to the same address with "no guarantee which pipe will write last" (**established** as AMD text for the R3xx; **inferred** for the R350). The same text gives no behaviour for `SU_REG_DEST` = 0 (no pipe selected), an index past the 16384-dword RAM or a `ZB_ZPASS_ADDR` that is not a dword address (its field is bits 31:2, so the low two bits do not exist). Those three are **unknown**; settled by a different AMD document that covers them, none held (the M56, RV630, RS690 and M76 register references do not describe these R3xx registers, and the R5xx acceleration guide repeats the same field text).
- R300 and R350 differ only in clocks and the texture macro-tile switch in public code, none of it in this unit; R420 adds the four-pipe registers ([r350-r420-delta.md](../display/r350-r420-delta.md#r350-over-r300)). RV350 and later support 8x8 Z plane equations (`GB_Z_PEQ_CONFIG`); the R300 and R350 stay 4x4.
- No erratum or driver workaround is recorded for these registers on R300 or R350. Mesa's choice of bit 3 or bit 1 for the second pipe is a family-dependent encoding, not a workaround. Linux's `GA_ENHANCE` and CP errata on R420 are in [r350-r420-delta.md](../display/r350-r420-delta.md#r420-over-r300).

## Algorithms

The Hi-Z address formula and byte position above, and the occlusion sum Mesa performs. The assignment of screen tiles to pipes is not known (above).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up, ordering and interrupts](#bring-up-ordering-and-interrupts) |
| interrupts | [Bring-up, ordering and interrupts](#bring-up-ordering-and-interrupts) (the unit has no interrupt source of its own; the chip-wide sources are in [cp interrupts](../cp/README.md#interrupts)) |
| DMA and descriptor formats | [Occlusion counts](#occlusion-counts) |
| byte order | [Bring-up, ordering and interrupts](#bring-up-ordering-and-interrupts) |
| error behaviour | [Error behaviour, revision differences and errata](#error-behaviour-revision-differences-and-errata): no error reporting; AMD states the Hi-Z index alignment rule and the unordered broadcast `ZB_ZPASS_ADDR` write; the behaviour for `SU_REG_DEST` = 0 and out-of-range values is unknown there, with its route |
| timing and ordering | [Bring-up, ordering and interrupts](#bring-up-ordering-and-interrupts) |
| revision differences | [Error behaviour, revision differences and errata](#error-behaviour-revision-differences-and-errata) |
| software expectations | [What IRIX does](#what-irix-does) |
| pixel formats and arithmetic | [Hi-Z RAM](#hi-z-ram) |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Error behaviour, revision differences and errata](#error-behaviour-revision-differences-and-errata) |
| board wiring | Not applicable: the registers are inside the chip and have no pins |

Checklist: complete

## Used by

- [devices/display/bit-layouts.md](../display/bit-layouts.md): the driver's accesses to these registers.
- [software/opengl/readings/usr-X11R6-lib-modules-dri-fglrx_dri.so.md](../../software/opengl/readings/usr-X11R6-lib-modules-dri-fglrx_dri.so.md) and [software/diagnostics/readings/usr-diags-SG-bin-olsg.md](../../software/diagnostics/readings/usr-diags-SG-bin-olsg.md): instruction readings of the routines that write them.

## Cold read

Last read at af708b447d60 on 2026-12-24: 1 gaps fixed, 1 hardware-only, 6 model approximations listed below.

- R420 `GB_PIPE_SELECT` reads `0x3fe4` (BAD_PIPES 0) where the page rates a four-pipe R420's value no better than inferred, because AMD's table and prose disagree about BAD_PIPES. Partial: whether BAD_PIPES reads 0 or 0xf on a fused four-pipe part.
- Occlusion write-back (`ZB_ZPASS_ADDR`, 0x4f5c) is not modelled: the write is noted and no count is stored. Partial: which pipe stores which count, and the host byte order.
- The Hi-Z clear packet does nothing, and the Hi-Z data port (0x4f4c) is not a RAM: writes are noted and reads return the stored register. Partial: which pipe answers a read when both are enabled.
- `SU_REG_DEST` is stored but never restricts a write; every write is broadcast and there is no per-pipe state. Partial: tile-to-pipe assignment, which the page calls unknown with no public source.
- `DST_PIPE_CONFIG` (0x170c) is defined on the R420 (`state.rs` R420_REGS) and on a card with a monitor attached (`monitor.rs` REGS), so an R300 or R350 model without one refuses it; the page says Linux writes it on those boards.
- `GB_PIPE_SELECT` is undefined on the R300 and R350 in the model. Partial: its reset value on those boards, which the page calls unknown.
