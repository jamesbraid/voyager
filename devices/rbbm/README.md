# rbbm: register backbone manager registers

The register backbone manager (RBBM) is the block of the R3xx-class FireGL chips (R300 in the FireGL X1, R350 in the X2) that carries engine status, the engine soft reset and a few engine-wide controls. Other names: the "register backbone", "RB2D/RB3D idle", the engine status and reset block, `RBBM_*` in the public headers, and in the IRIX driver the idle and reset helpers `R200EngineReset`, `_r6x_resetPM4` and `__fglQSQuietDown`. This unit holds the two registers beyond the status, reset and wait registers the [display](../display/README.md) unit already carries: `RBBM_GUICNTL` (0x172c) and the idle-synchronisation word at 0x1724 (`ISYNC_CNTL` in the R5xx and Linux headers; this repository's access tables list it as `CACHE_CNTL`).

The register map is [registers.toml](registers.toml), graded inferred because names and offsets come from the public Linux radeon headers; [registers.md](registers.md) is the generated table. Grades follow [the evidence rules](../../AGENTS.md#5-evidence-software-only-any-source): established, inferred and unknown. **Established** is a prose label in this page for what public Linux code at pinned commit db2ddb871435 (`r100.c`, `r300.c`, `radeon_reg.h`, `r500_reg.h`) does, a cross-check and not proof of what the silicon or IRIX does; `registers.toml` and `registers.md` carry the same facts as inferred.

## What IRIX does

- **`ISYNC_CNTL` (0x1724).** **Established** as a store (the whole of `FGLInitCP` is read, and the write is a constant-offset one in the inventory, [mmio.jsonl](../../generated/inventory/mmio.jsonl)): the X module's command-processor initialisation (`FGLInitCP`, 0x42c4c0) writes the value 3 (`li` at 0x42c660, store at 0x42c664) with a register write, not a ring packet ([bit-layouts.md](../display/bit-layouts.md#registers-read-in-full), the 0x1724 entry). Nothing reads it back or changes it. The two bits set are, by the public names, `ANY2D_IDLE3D` (bit 0) and `ANY3D_IDLE2D` (bit 1) (**established**); that they make 3D work wait for 2D idle and the reverse is **inferred** from the names only.
- **`RBBM_GUICNTL` (0x172c).** No routine of the kernel object (`fglrx.o`) or the X module (`fglrx_drv.so`) reaches it by a constant offset (**established** for the constant-offset scan). The only computed-offset route to any register is the X module's register get and set requests of the vendor protocol extension (`ProcFGLGetRegisterValue` 0x42f400 and `ProcFGLSetRegisterValue` 0x42f500, requests 7 and 8): they take the offset from the request body, check only the screen number and bound nothing, so an X client could reach this register, but no shipped IRIX software was found that sends one (the remaining computed offsets, the display-detection GPIO routines, reach only 0x60 to 0x6c and the surface registers, 0xb04 to 0xb7c). **Established** for the routines; the absence of a caller is a search of the shipped binaries, not a proof. Linux defines the register (`radeon_reg.h`). A search of the `linux` tree at db2ddb871435 finds it only in header definitions and register lists, with no write, but the 2.4-era DRM in the `linux-mips` tree (8ef7d46c94d5) writes `RADEON_HOST_DATA_SWAP_32BIT` to it through the ring on big-endian hosts before a texture upload (`drivers/char/drm/radeon_state.c`, line 1097): **established** for those trees.
- **Status and reset registers the unit leaves to the display unit.** `RBBM_STATUS` (0xe40) and `RBBM_SOFT_RESET` (0xf0): [layouts](../display/bit-layouts.md#voyagerrbbm_status-at-0xe40) and [reset sequence](../display/board-attachment.md#display-control).

## Register map

- `RBBM_GUICNTL` bits 1:0 `HOST_DATA_SWAP`: 0 none, 1 16-bit, 2 32-bit, 3 half-dword swap (**established**, `radeon_reg.h`). What data the swap applies to (the host-data path of the 2D engine) is by the name only and **inferred**; no held AMD text describes it (the R5xx guide's 10.1.14 covers queueing only), so an AMD R3xx RBBM register reference would settle it.
- `ISYNC_CNTL` bits (**established**, `r500_reg.h`): 0 `ANY2D_IDLE3D`, 1 `ANY3D_IDLE2D`, 2 `TRIG2D_IDLE3D`, 3 `TRIG3D_IDLE2D`, 4 `WAIT_IDLEGUI`, 5 `CPSCRATCH_IDLEGUI`. The meaning of each is by the names only, and bits 2 to 5 are **inferred** to exist on the R300 because Linux names them; an AMD R3xx RBBM register reference would settle both.

## Reset values

**Unknown** for both registers: no AMD document or code read states a default, and IRIX writes `ISYNC_CNTL` without reading it first. The R3xx 3D Register Reference covers the 3D block only; the R5xx Acceleration guide (rev 1.5) names both registers once, in the host-request note in 10.1.14, with no default; M56 and RS690 list neither. Would be settled by an AMD register reference for the R3xx RBBM block with a default column, or by a published register dump of an idle R3xx chip.

## Bring-up sequence and ordering

- Linux writes `ISYNC_CNTL` first thing when it starts the ring, inside the ring (`PACKET0(RADEON_ISYNC_CNTL)`), with `ANY2D_IDLE3D | ANY3D_IDLE2D | WAIT_IDLEGUI | CPSCRATCH_IDLEGUI` (0x33), then writes `GB_TILE_CONFIG`, a wait-until for 2D and 3D idle-clean and `DST_PIPE_CONFIG` (**established**, `r300_ring_start`; `r100_ring_start` writes the same word). IRIX writes 3 by register write during its own CP initialisation, after the kernel's attach writes ([board-attachment.md](../display/board-attachment.md#attach-sequence)); the order relative to the other `FGLInitCP` writes is in [x-driver-functions.md](../../software/xsgi/x-driver-functions.md#command-processor-initialisation).
- Engine reset (`RBBM_SOFT_RESET`) is a pulse of the reset bits, read back after each write, then a poll of `RBBM_STATUS` bit 31 (GUI_ACTIVE) with no limit and a wait for the memory controller idle bit ([display control](../display/board-attachment.md#display-control); sequence, values and bits established there).
- Timing of the status bits and the length of a reset are **unknown**: the drivers poll with no timeout on the reset path and read no other state; a published timing from an AMD document would settle it.

## Byte order, DMA and interrupts

Both registers are 32-bit and little-endian; IRIX stores them as plain words ([byte order](../display/board-attachment.md#byte-order)). By its name `HOST_DATA_SWAP` is the chip's own swap of host data written to the engine and so the only byte-order control here (**established**). IRIX makes no constant-offset write to `RBBM_GUICNTL` (it does write `ISYNC_CNTL`, with 3), so the `HOST_DATA_SWAP` value is whatever reset or firmware left, **unknown** (see above). The unit has no DMA or descriptors: its two registers set how host register requests are queued and synchronised, and carry no address, length or list. The R5xx acceleration guide (rev 1.5, section 10.1.14) says `ISYNC_CNTL` and `RBBM_GUICNTL` apply only to queued host requests and that from the R5xx on host PIO requests are not queued, so the registers cannot be programmed that way there (**established** as AMD text for the R5xx; **inferred** for the R300 and R350, where the same section says requests in 0x1400-0x1EFF and 0x2000-0xFFFF were queued). The one interrupt tied to engine idleness is `GUI_IDLE` (bit 19 of `GEN_INT_CNTL` and `GEN_INT_STATUS`) in the public headers (**established**: Linux defines it and never enables it); IRIX never enables it and polls `RBBM_STATUS` instead ([polled waits](../display/interrupts-and-waits.md#polled-waits)). Which block raises it is **unknown**; would be settled by AMD's R3xx register reference text for that bit.

## Error behaviour

No register here signals an error; a stuck engine shows up only in the waits ([polled waits](../display/interrupts-and-waits.md#polled-waits)). In the X module, `R200WaitForFifoFunction` and `R200WaitForIdle` reset the engine after every 2,000,000 reads and loop again, `R200EngineFlush` gives up silently after 2,000,000 reads, and `R200EngineReset` and `r200_SetPm4OperationMode` (loop at 0x42c150 to 0x42c198) poll `RBBM_STATUS` with no bound. The kernel's `_r6x_resetPM4` waits on `RBBM_STATUS` bit 31 with no bound, and the free-space loop of `firegl_PM4Alloc` in `libfglrxdrm` waits on the ring read pointer in memory with no limit.

## Revision differences and errata

R300 and R350 carry the same registers in the public code. The R5xx headers keep `ISYNC_CNTL` at the same offset (Linux `rv515d.h`). **Established.** The R5xx guide (10.1.14, **inferred** for the R300) says that before the R5xx, host requests in the 0x1400 to 0x1eff and 0x2000 to 0xffff ranges were queued, and that `ISYNC_CNTL`, `RBBM_GUICNTL` and `WAIT_UNTIL` can be programmed only through queued requests; from the R5xx a host write cannot program them. That is why IRIX's plain register write of `ISYNC_CNTL` is expected to work on the R300 and R350. No erratum or driver workaround is recorded for either register.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | Unknown: no held AMD document states a default for `RBBM_GUICNTL` or `ISYNC_CNTL` (the R3xx, R5xx, M56, RV630, RS690 and M76 references name them only in prose or not at all) and IRIX writes the latter blind; would be settled by an AMD register reference with a default column for the R3xx RBBM block, or a published register dump of an idle R3xx chip. See [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence and ordering](#bring-up-sequence-and-ordering) |
| interrupts | [Byte order, DMA and interrupts](#byte-order-dma-and-interrupts) (the `GUI_IDLE` bit and why IRIX does not use it) |
| DMA and descriptor formats | [Byte order, DMA and interrupts](#byte-order-dma-and-interrupts): no DMA; the registers only control how host register requests are queued, as AMD's R5xx guide section 10.1.14 describes |
| byte order | [Byte order, DMA and interrupts](#byte-order-dma-and-interrupts) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Bring-up sequence and ordering](#bring-up-sequence-and-ordering) |
| revision differences | [Revision differences and errata](#revision-differences-and-errata) |
| software expectations | [What IRIX does](#what-irix-does) |
| errata and driver workarounds | [Revision differences and errata](#revision-differences-and-errata) |
| board wiring | [Board wiring](../cp/README.md#board-wiring) (the registers are inside the chip and have no pins of their own; the bus the chip faces is in [board-attachment.md](../display/board-attachment.md#bus-attachment)) |

Not applicable (algorithms, pixel formats and arithmetic): the registers synchronise and swap data and compute nothing.

Checklist: complete

## Cold read

Last read at af708b447d60 on 2026-12-24: 2 gaps fixed, 5 hardware-only, 3 model approximations listed below.

- Reset values of `ISYNC_CNTL` and `RBBM_GUICNTL` are 0 in the model, where the page says unknown. Partial: both reset values, which need an AMD default column or an idle-chip register dump.
- `ISYNC_CNTL` is a stored word with no 2D/3D idle wait, so bits 0 and 1 have no effect in the model. Partial: whether bits 0 and 1 make 3D wait for 2D idle, and what bits 2 to 5 do on R300.
- `RBBM_GUICNTL` `HOST_DATA_SWAP` is stored with no effect on host data. Partial: which host data the swap applies to.
