# rbbm: register backbone manager registers

The register backbone manager (RBBM) is the block of the R3xx-class FireGL chips (R300 in the FireGL X1, R350 in the X2) that carries engine status, the engine soft reset and a few engine-wide controls. Other names: the "register backbone", "RB2D/RB3D idle", the engine status and reset block, `RBBM_*` in the public headers, and in the IRIX driver the idle and reset helpers `R200EngineReset`, `_r6x_resetPM4` and `__fglQSQuietDown`. This unit holds the two registers beyond the status, reset and wait registers the [display](../display/README.md) unit already carries: `RBBM_GUICNTL` (0x172c) and the idle-synchronisation word at 0x1724 (`ISYNC_CNTL` in the R5xx and Linux headers; this repository's access tables list it as `CACHE_CNTL`).

The register map is [registers.toml](registers.toml), graded inferred because names and offsets come from the public Linux radeon headers; [registers.md](registers.md) is the generated table. Grades follow [the evidence rules](../../AGENTS.md#5-evidence-software-only-any-source): established, observed, software expectation, inferred, approximation and unknown. **Software expectation** is a prose label in this page for what public Linux code at pinned commit db2ddb871435 (`r100.c`, `r300.c`, `radeon_reg.h`, `r500_reg.h`) does, a cross-check and not proof of what the silicon or IRIX does; `registers.toml` and `registers.md` carry the same facts as inferred.

## What IRIX does

- **`ISYNC_CNTL` (0x1724).** **Established** as a store (the whole of `FGLInitCP` is read, and the write is a constant-offset one in the inventory, [mmio.jsonl](../../generated/inventory/mmio.jsonl)): the X module's command-processor initialisation (`FGLInitCP`, 0x42c4c0) writes the value 3 (`li` at 0x42c660, store at 0x42c664) with a register write, not a ring packet ([bit-layouts.md](../display/bit-layouts.md#registers-read-in-full), the 0x1724 entry). Nothing reads it back or changes it. The two bits set are, by the public names, `ANY2D_IDLE3D` (bit 0) and `ANY3D_IDLE2D` (bit 1) (**software expectation**); that they make 3D work wait for 2D idle and the reverse is **inferred** from the names only.
- **`RBBM_GUICNTL` (0x172c).** No routine of the kernel object (`fglrx.o`) or the X module (`fglrx_drv.so`) reaches it by a constant offset (**software expectation** for the constant-offset scan). The only computed-offset route to any register is the X module's register get and set requests of the vendor protocol extension (`ProcFGLGetRegisterValue` 0x42f400 and `ProcFGLSetRegisterValue` 0x42f500, requests 7 and 8): they take the offset from the request body, check only the screen number and bound nothing, so an X client could reach this register, but no shipped IRIX software was found that sends one (the remaining computed offsets, the display-detection GPIO routines, reach only 0x60 to 0x6c and the surface registers, 0xb04 to 0xb7c). **Software expectation** for the routines; the absence of a caller is a search of the shipped binaries, not a proof. Linux defines the register and does not use it.
- **Status and reset registers the unit leaves to the display unit.** `RBBM_STATUS` (0xe40) and `RBBM_SOFT_RESET` (0xf0): [layouts](../display/bit-layouts.md#voyagerrbbm_status-at-0xe40) and [reset sequence](../display/board-attachment.md#display-control).

## Register map

- `RBBM_GUICNTL` bits 1:0 `HOST_DATA_SWAP`: 0 none, 1 16-bit, 2 32-bit, 3 half-dword swap (**software expectation**, `radeon_reg.h`). What data the swap applies to (the host-data path of the 2D engine) is by the name only and **inferred**; no held AMD text describes it (the R5xx guide's 10.1.14 covers queueing only), so an AMD R3xx RBBM register reference would settle it.
- `ISYNC_CNTL` bits (**software expectation**, `r500_reg.h`): 0 `ANY2D_IDLE3D`, 1 `ANY3D_IDLE2D`, 2 `TRIG2D_IDLE3D`, 3 `TRIG3D_IDLE2D`, 4 `WAIT_IDLEGUI`, 5 `CPSCRATCH_IDLEGUI`. The meaning of each is by the names only, and bits 2 to 5 are **inferred** to exist on the R300 because Linux names them; an AMD R3xx RBBM register reference would settle both.

## Reset values

**Unknown** for both registers: no AMD document or code read states a default, and IRIX writes `ISYNC_CNTL` without reading it first. The R3xx 3D Register Reference covers the 3D block only; the R5xx Acceleration guide (rev 1.5) names both registers once, in the host-request note in 10.1.14, with no default; M56 and RS690 list neither. Would be settled by an AMD register reference for the R3xx RBBM block with a default column, or by a published register dump of an idle R3xx chip.

## Bring-up sequence and ordering

- Linux writes `ISYNC_CNTL` first thing when it starts the ring, inside the ring (`PACKET0(RADEON_ISYNC_CNTL)`), with `ANY2D_IDLE3D | ANY3D_IDLE2D | WAIT_IDLEGUI | CPSCRATCH_IDLEGUI` (0x33), then writes `GB_TILE_CONFIG`, a wait-until for 2D and 3D idle-clean and `DST_PIPE_CONFIG` (**software expectation**, `r300_ring_start`; `r100_ring_start` writes the same word). IRIX writes 3 by register write during its own CP initialisation, after the kernel's attach writes ([board-attachment.md](../display/board-attachment.md#attach-sequence)); the order relative to the other `FGLInitCP` writes is in [x-driver-functions.md](../../software/xsgi/x-driver-functions.md#command-processor-initialisation).
- Engine reset (`RBBM_SOFT_RESET`) is a pulse of the reset bits, read back after each write, then a poll of `RBBM_STATUS` bit 31 (GUI_ACTIVE) with no limit and a wait for the memory controller idle bit ([display control](../display/board-attachment.md#display-control); sequence, values and bits established there).
- Timing of the status bits and the length of a reset are **unknown**: the drivers poll with no timeout on the reset path and read no other state; a published timing from an AMD document would settle it.

## Byte order, DMA and interrupts

Both registers are 32-bit and little-endian; IRIX stores them as plain words ([byte order](../display/board-attachment.md#byte-order)). By its name `HOST_DATA_SWAP` is the chip's own swap of host data written to the engine and so the only byte-order control here (**software expectation**). IRIX makes no constant-offset write to `RBBM_GUICNTL` (it does write `ISYNC_CNTL`, with 3), so the `HOST_DATA_SWAP` value is whatever reset or firmware left, **unknown** (see above). The unit has no DMA or descriptors: its two registers set how host register requests are queued and synchronised, and carry no address, length or list. The R5xx acceleration guide (rev 1.5, section 10.1.14) says `ISYNC_CNTL` and `RBBM_GUICNTL` apply only to queued host requests and that from the R5xx on host PIO requests are not queued, so the registers cannot be programmed that way there (**established** as AMD text for the R5xx; **inferred** for the R300 and R350, where the same section says requests in 0x1400-0x1EFF and 0x2000-0xFFFF were queued). The one interrupt tied to engine idleness is `GUI_IDLE` (bit 19 of `GEN_INT_CNTL` and `GEN_INT_STATUS`) in the public headers (**software expectation**: Linux defines it and never enables it); IRIX never enables it and polls `RBBM_STATUS` instead ([polled waits](../display/interrupts-and-waits.md#polled-waits)). Which block raises it is **unknown**; would be settled by AMD's R3xx register reference text for that bit.

## Error behaviour

No register here signals an error. The only failure shape is a wait that never ends: the X module's idle and FIFO waits give up after 2,000,000 reads, then reset the engine and loop again, and the kernel waits on `RBBM_STATUS` bit 31 have no bound ([polled waits](../display/interrupts-and-waits.md#polled-waits)).

## Revision differences and errata

R300 and R350 carry the same registers in the public code. The R5xx headers keep `ISYNC_CNTL` at the same offset (Linux `rv515d.h`). **Software expectation.** The R5xx guide (10.1.14, **inferred** for the R300) says that before the R5xx, host requests in the 0x1400 to 0x1eff and 0x2000 to 0xffff ranges were queued, and that `ISYNC_CNTL`, `RBBM_GUICNTL` and `WAIT_UNTIL` can be programmed only through queued requests; from the R5xx a host write cannot program them. That is why IRIX's plain register write of `ISYNC_CNTL` is expected to work on the R300 and R350. No erratum or driver workaround is recorded for either register.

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
