# cp: command processor and the facts every 3D unit shares

The command processor (CP) is the front end of the 3D engine in the R3xx-class FireGL chips (R300 in the FireGL X1, R350 in the X2). Other names: the PM4 engine (its packets are "PM4"), the microengine (ME), the command stream queue (CSQ), the ring buffer and its indirect buffers, `CP_*` in the public headers. In the IRIX X module the routines `PM4LoadMicroCode`, `FGLInitCP`, `FGLStartCP`, `r200_RegisterRingBufferLocation`, `r200_EnableCommonBusMaster` and `r200_SetPm4OperationMode` start it, `R200EngineReset` and `_r6x_resetPM4` reset it, and `aPM4_Microcode_R300` is its microcode table; Linux calls the same work `r100_cp_init`, `r100_cp_load_microcode` and `r300_ring_start`.

This unit's registers are the ones the [display](../display/README.md) unit does not carry: the DMA, indirect-buffer, queue-debug and aperture registers. The ring (`CP_RB_*`), microcode (`CP_ME_*`), `CP_CSQ_CNTL` and `CP_STAT` registers sit in the display unit's tables ([layouts](../display/bit-layouts.md)). The map is [registers.toml](registers.toml); [registers.md](registers.md) is the generated table.

This page is also where the nine other 3D units ([ga](../ga/README.md), [su](../su/README.md), [sc](../sc/README.md), [rs](../rs/README.md), [us](../us/README.md), [vap](../vap/README.md), [tx](../tx/README.md), [zb](../zb/README.md), [rb3d](../rb3d/README.md)) find what they share: access widths, reset, bring-up through the ring, interrupts, byte order, the stall rules for register writes and the 3D errata. Their pages link here instead of repeating it.

Grades follow [AGENTS.md](../../AGENTS.md) section 5. **Established** means a published AMD document was read for the statement; a whole shipped routine read is only a **software expectation**. AMD documents: *Radeon R3xx 3D Register Reference Guide* rev 1.0 (2008-02-25), "R3xx"; *Radeon R5xx Acceleration* rev 1.5 (2010-06-08), "R5xx". The R5xx guide says (section 1.1) that much of it applies to the R3xx and R4xx with caveats, and section 1.4 lists what changed, so a fact from it is **established as AMD text** and **inferred** for the R300 and R350. **Software expectation** is public Linux or Mesa code, never a statement about silicon.

## Register map and access widths

- **Offsets.** CP registers sit at 0x700 to 0x7fc; three push apertures at 0x1000 (primary, 128 dwords), 0x1200 (second indirect, 64) and 0x1300 (first indirect, 64); the 3D blocks start at 0x2000 (vertex), 0x4000 (raster pipe) and run to 0x4fff, with colour buffer registers from 0x4e00 and Z buffer from 0x4f00. Each unit's own map is on its page.
- **Width and access.** The R3xx guide lists every colour buffer, fog, setup, scan converter, rasterizer, texture, shader and Z register as read/write with 8, 16 or 32-bit access, and every vertex assembler (VAP) register as 32-bit only (70 read/write, 13 write-only ports). **Established** as AMD text. The R5xx guide gives 8, 16 or 32-bit access for the CP registers. Read-only: `CP_STAT`, the `CP_CSQ_STAT`, `CP_CSQ2_STAT` and `CP_CSQ_DATA` debug reads, and the read pointer field of `CP_RB_CNTL`; write-only: `CP_CSQ_ADDR`, the data apertures, and `ME_STEP`.
- **What IRIX uses.** Only 32-bit accesses, apart from two single-byte stores of a clock index ([byte order](../display/board-attachment.md#byte-order)). **Software expectation** for the kernel object and X module access tables ([bit-layouts.md](../display/bit-layouts.md#access-tables)).
- **Registers beyond the AMD documents.** The Z mask and colour mask RAM ports and the R420 additions carry Linux or Mesa names only; each unit page says so.

## Reset values

- **AMD default columns.** `CP_RB_CNTL`, `CP_RB_RPTR_ADDR`, `CP_RB_WPTR`, `CP_RB_WPTR_DELAY`, `CP_RB_RPTR_WR`, `CP_IB_BUFSZ`, `CP_IB2_BUFSZ`, `CP_CSQ_CNTL` and every `CP_VP_ADDR_CNTL` field are 0 (physical addresses); `CP_ME_CNTL` has `ME_MODE` = 1 (free-running) and `ME_STATMUX` 0, with `ME_STAT` and `ME_BUSY` undefined; `CP_RESYNC_ADDR` is 0. **Established** as AMD text (R5xx, printed pages 148 to 160), **inferred** for the R300 and R350.
- **No default stated.** `CP_RB_BASE`, `CP_RB_RPTR`, `CP_ME_RAM_*`, `CP_IB_BASE`, `CP_IB2_BASE`, `CP_GUI_*`, `CP_VID_*`, `CP_CSQ_MODE`, `CP_RESYNC_DATA` and the apertures. **Unknown**; drivers write all of them before use. Would be settled by an AMD register reference with default columns for the CP block or a published register dump of a freshly reset card; no public document read supplies either.
- **Not a reset value.** What the option ROM leaves in a register after it runs is separate from reset ([display](../display/board-attachment.md#reset-values)).
- **3D blocks.** The R3xx guide's default column is 0 for nearly every field and "none" for the rest. The exceptions are on each unit's page: `GB_TILE_CONFIG` (display unit), `SU_DEPTH_SCALE`, `SU_REG_DEST`, `RB3D_BLENDCNTL`, `RB3D_COLORPITCH`, `RB3D_COLOR_CHANNEL_MASK`, `VAP_CNTL`, `VAP_PVS_VTX_TIMEOUT_REG`, `VAP_VF_MAX_VTX_INDX`. `GA_SOFT_RESET` is 0 in its table and "def 256" in its text; see [ga](../ga/README.md#reset-values).

## Bring-up through the command processor

The 3D engine does nothing until the CP runs: every 3D register is written from the ring, from an indirect buffer or through an aperture, apart from the few direct register writes at attach and in the X module's engine reset.

1. **Kernel attach (before any ring).** Writes `GB_TILE_CONFIG` (0x4018) = 0x17 and `GA_SOFT_RESET` (0x429c) = 0x400, then `GB_TILE_CONFIG` = 0x17 again. It touches no CP register; **software expectation** for the constant-offset scan, which did not follow computed offsets ([attach sequence](../display/board-attachment.md#attach-sequence)).
2. **X module, microcode.** `CP_ME_CNTL` (0x7d0) = 0x401f0000 and `CP_ME_RAM_ADDR` (0x7d4) = 0, then 256 pairs written to `CP_ME_RAM_DATAH` (0x7dc) and `CP_ME_RAM_DATAL` (0x7e0) ([Microcode](#microcode)).
3. **Ring location.** `CP_RB_WPTR_DELAY` (0x718) keeping bits 31:28; `CP_RB_CNTL` (0x704) with bits 5:0 = log2 of a driver size word minus 1, bits 13:8 = 0x3f, bits 19:18 from driver settings, bits 17:16 kept; `CP_RB_BASE` (0x700); then 0x2000000 to `GEN_INT_STATUS` (0x44), which acknowledges the software interrupt bit. The size word is a byte count, divided by 4, and the whole initialisation fails below 0xd000 dwords (212,992 bytes). The routine accepts only chip codes 8, 47, 49, 44, 45 and 52 ("unsupported ASIC" otherwise); for 8, 47 and 49 only it ORs 0x110 into register 0x26ac, which has no public name; for every accepted code it writes 3 to `CACHE_CNTL` (0x1724), then writes 0 to 0x2140 (the vertex assembler's status word, [vap](../vap/README.md#byte-order)) and hands a 32-byte ring description to the kernel module through an ioctl. What the 0x26ac and 0x2140 writes do is **unknown**; settled by an AMD document naming 0x26ac or by tracing what the kernel does with the ring description. **Software expectation** (whole routines; [kernel-attach.md](../../software/kernel/kernel-attach.md#command-processor-start-up-x-server-module)).
4. **Bus master.** Clears bit 6 of `BUS_CNTL` (0x30); `AGP_BASE` (0x170) and `MC_AGP_LOCATION` (0x14c) are written 0xffffffff, parking the unused aperture at the top of the address space (**inferred** for the intent, **software expectation** for the stores).
5. **Queue mode.** `CP_CSQ_CNTL` (0x740) bits 31:28 = 8 (primary and indirect bus-master), then poll `RBBM_STATUS` until bits 16 and 9 clear.
6. **Write-back.** `CP_RB_RPTR_ADDR` (0x70c) = a status page address + 512, bit 27 (`RB_NO_UPDATE`) of `CP_RB_CNTL` cleared; `SCRATCH_UMSK` (0x770) = 0x3f, `SCRATCH_ADDR` (0x774), then four time stamps to 0x15ec down to 0x15e0.
7. **Start.** `CP_RB_WPTR` (0x714) is set to the current `CP_RB_RPTR` (0x710): an empty ring. Stop sets the queue mode to 0 instead. Both first wait for idle; a timeout is logged and ends the X server.
8. **Ring ownership.** The kernel object's only constant-offset accesses to the ring registers are reads of `CP_STAT` and `RBBM_STATUS`; none writes `CP_RB_WPTR`. The GL module writes packets into the ring itself and writes `CP_RB_WPTR` through a user mapping of the register window: there is no submit ioctl ([kernel contract](../../software/model-contract/r300-stream-kernel-contract.md#1-the-shape-of-the-contract)). **Software expectation.**

The order the callers impose between routines is **unknown** except that microcode loads first and the time stamps follow it. Which routine allocates the ring memory, and its bus address, is **unknown**; it would be settled by reading the X module's ring-set-up routine and the ioctl that hands the 32-byte ring description to the kernel.

Linux's order differs: it loads microcode, programs the ring and write-back, then writes `ISYNC_CNTL`, `GB_TILE_CONFIG`, a wait-until and `DST_PIPE_CONFIG` through the ring (**software expectation**, `r300_ring_start`; [rbbm](../rbbm/README.md#bring-up-sequence-and-ordering)).

## Microcode

- **Load mechanism.** Write `CP_ME_RAM_ADDR`, then for each word `CP_ME_RAM_DATAH` (bits 7:0, high part) followed by `CP_ME_RAM_DATAL` (32 bits); each `DATAL` write stores a 40-bit word and increments the address, an 8-bit field. `CP_ME_RAM_RADDR` (0x7d8) selects read mode with the same auto-increment: read `DATAH`, then `DATAL`. **Established** as AMD text (R5xx 5.12 and 5.13, printed page 27); **inferred** for the R300.
- **What IRIX loads.** Chip code 8, 47 or 49 loads the table equal to the public R200 image; 44, 45 and 52 load the R300 table; any other code loads nothing. Codes 44 and 52 are the R300 and R350 ([chip code table](../../software/xsgi/x-video-driver.md#chip-code-from-the-pci-device-id)), so both boards load the R300 table. **Software expectation** (whole routine).
- **How it differs from the public image.** Position for position the table matches `R300_cp.bin` in 66 of 256 pairs and `R420_cp.bin` in 62; aligned as sequences, 187 pairs equal (the shipped table has five extra pairs, which shifts later jump targets), 69 differ. Both counts are one comparison read two ways ([kernel-attach.md](../../software/kernel/kernel-attach.md#command-processor-start-up-x-server-module)); one other page quotes only the 69. **Software expectation** (file comparison, read).
- **Contents.** No AMD document gives the microcode or its opcode table beyond the packet formats below. Behaviour that depends on the microcode (which type-3 opcodes exist, their timing) is **unknown** beyond the packets IRIX and Linux emit; would be settled by disassembling the 256 words.

## Ring buffer

All fields **established** as AMD text (R5xx 5.4 and registers, printed pages 19 to 21 and 148 to 153), **inferred** for the R300.

- **`CP_RB_CNTL`.** `RB_BUFSZ` (5:0): the ring is 2^(RB_BUFSZ+1) dwords; 0 and 1 give 8 dwords, above 22 gives 22. `RB_BLKSZ` (13:8): log2 of the quadwords read between read-pointer updates. `BUF_SWAP` (17:16): 0 none, 1 16-bit, 2 32-bit, 3 half-dword swap, system-memory buffers only. `MAX_FETCH` (19:18): 32, 64, 128 or 256 bytes. `RB_NO_UPDATE` (27): suppress the write-back. `RB_RPTR_WR_ENA` (31): allow `CP_RB_RPTR_WR` to load the read pointer.
- **`CP_RB_BASE`** bits 31:2. **`CP_RB_WPTR_DELAY`**: `PRE_WRITE_TIMER` (27:0) and `PRE_WRITE_LIMIT` (31:28), a delay before a write-pointer update takes effect.
- **Pointers.** The host writes `CP_RB_WPTR` (dword index, 22:0); the chip writes its read pointer to the host address in `CP_RB_RPTR_ADDR` (bits 1:0 are `RB_RPTR_SWAP`) every block and when it finds the ring empty. One slot is always kept free so empty and full differ.
- **`RB_BLKSZ` = 0x3f.** IRIX writes it. Under AMD's field text that would mean 2^63 quadwords between updates, which is not a meaningful block size; whether the field is narrower on the R300 or the hardware saturates it is **unknown**. Would be settled by an AMD document stating the field width for the R3xx, or by the ring-setup routine's computation of the value.
- **Unit of the size word.** If the driver word behind `RB_BUFSZ` counts dwords, IRIX's encoding matches AMD's exactly; it was not traced, so **unknown**. Would be settled by reading the routine that computes the ring parameters.

## Packets

From R5xx section 6.1 (printed pages 29 to 32); **established** as AMD text, **inferred** for the R300 (Linux and Mesa drive it with the same formats).

| Type | Header | Body |
|---|---|---|
| 0 | bits 31:30 = 0; 29:16 count - 1; 15 `ONE_REG_WR`; 12:0 dword register index (byte address bits 14:2) | N values to consecutive registers, or all to one |
| 1 | 31:30 = 1; 21:11 second index; 10:0 first index | two values |
| 2 | 31:30 = 2 | none (filler) |
| 3 | 31:30 = 3; 29:16 count - 1; 15:8 opcode | opcode-specific |

IRIX emits type-0 (including the single-register form), type-2 padding and type-3 opcodes 0x10 (NOP), 0x1e (set scissors), 0x26 (wait for idle), 0x28, 0x2f, 0x32 to 0x38 (draw, vertex-pointer, index and clear), and in routines not read in full 0x1b, 0x2b and 0x2d. It pads with 0xc0001000 (NOP) and fills a wrapped ring tail with a 0xfffd1000 header ([packet contract](../../software/model-contract/r300-stream-pm4-packets.md#2-type-3-opcodes-one-by-one)). **Software expectation** for the routines read, **inferred** for the constant scan. Opcodes 0x2b and 0x2d have no public name.

## Indirect buffers and push mode

- **Three streams.** The ring is the primary stream; a packet there can start indirect buffer 1 (`CP_IB_BASE` 0x738, `CP_IB_BUFSZ` 0x73c), which can start indirect buffer 2 (`CP_IB2_BASE` 0x730, `CP_IB2_BUFSZ` 0x734); each returns to its caller when its size is used up. Writing the `BUFSZ` register starts the fetch, so the matching `BASE` is written first and `BUFSZ` is the last register of its type-0 packet. **Established** as AMD text (R5xx 5.6 and 5.10), and **software expectation** that IRIX emits this order (header 0x000101cc: base, then size). Full account: [engine facts](../../software/model-contract/r300-engine-facts.md#1-the-second-indirect-buffer-0x730-and-0x734-are-cp_ib2_base-and-cp_ib2_bufsz).
- **Queue mode.** `CP_CSQ_CNTL.CSQ_MODE` (31:28): 0 both streams off; 1 primary push (host writes), indirect off; 2 primary bus-master, indirect off; 3, 5, 7 primary push with indirect bus-master; 4, 6, 8 primary bus-master with indirect bus-master (the encodings follow the Rage128); 15 both push; 9 to 14 reserved. IRIX uses 8. `CP_CSQ_MODE` (0x744) sets where indirect queue 2 starts in the command cache; `CP_CSQ_AVAIL` (0x7b8) reports free dwords per queue (primary 9:0, indirect 19:10, indirect 2 29:20). **Established** as AMD text.
- **Push mode.** The apertures at 0x1000, 0x1200 and 0x1300 accept packet dwords written by the host. IRIX makes no access to them (none of the offsets the kernel object and X module reach is an aperture); **unknown** whether the GL module uses them, settled by a scan of that module for stores to those offsets.
- **Debug reads.** `CP_CSQ_ADDR` (0x7f0, bits 11:2) selects a queue location and `CP_CSQ_DATA` (0x7f4) reads it; `CP_CSQ_STAT` and `CP_CSQ2_STAT` hold the queue pointers. Not touched by IRIX.

## CP DMA descriptors

Two DMA engines in the CP, one for the GUI (`CP_GUI_*`, 0x720 to 0x728) and one for video capture (`CP_VID_*`, 0x7c4 to 0x7cc), move data between memory and registers. **Established** as AMD text (R5xx 5.7 and 5.14, printed pages 22 to 28), **inferred** for the R300.

| Dword | Name | Content |
|---|---|---|
| 0 | `SRC_ADDR` | source address |
| 1 | `DST_ADDR` | destination address |
| 2 | `COMMAND` | 31 `EOL` end of list; 30 `INTDIS` interrupt disable; 29 `DAIC` and 28 `SAIC` destination and source address increment control; 27 `DAS` and 26 `SAS` destination and source address space; 25:24 `DST_SWAP` and 23:22 `SRC_SWAP` endian swap; 20:0 `BYTE_COUNT` |
| 3 | reserved | |

A zero byte count does nothing. If either side is register space or non-incrementing, the unit is a dword and the low two bits of count and address are ignored. A descriptor table in frame-buffer memory starts when its address is written to the descriptor table address queue; the direct form writes the three entry registers (the `COMMAND` write starts it, with `EOL` forced true). **Whether IRIX uses either engine is unknown**: none of the 440 offsets the kernel object and X module reach is in those ranges, and the GL module was not matched against them; settled by a scan of the GL module for stores to 0x720 to 0x728 and 0x7c4 to 0x7cc. The ring read, read-pointer write-back, scratch write-back and occlusion-count stores are the other bus-master traffic ([DMA](../display/board-attachment.md#dma)).

## Scratch registers and time stamps

- **Mechanism.** Scratch registers 0 to 5 start at 0x15e0. A write to scratch register n makes the CP store its value to `SCRATCH_ADDR` + n when bit n of `SCRATCH_UMSK` is set (R5xx 5.9, printed page 24). **Established** as AMD text; the R5xx adds a scratch-compare interrupt (below) and the resync pair `CP_RESYNC_ADDR` (2:0) and `CP_RESYNC_DATA`, which writes a scratch register when the back-end sync pulses arrive from the colour buffers (R5xx 5.13, printed page 27).
- **IRIX.** Four time stamps at attach (0x15ec down to 0x15e0); each submit writes the previous stamp, a wait for idle and the new stamp (registers 0x15e0, 0x15e8, 0x15f0; stamp stored at status page + 8). Colour and depth caches are flushed first by writing `RB2D_DSTCACHE_CTLSTAT` (0x342c) = 0xf and `WAIT_UNTIL` (0x1720). **Software expectation** for the routines read ([fences](../../software/model-contract/r300-stream-3d-state.md#6-fences-scratch-and-the-timeline)).
- **Which fence signals completion** is the stamp read back from the status page, polled by the GL module; there is no interrupt wait ([interrupts](#interrupts)).

## Reset and idle

- **Clean CP soft reset.** AMD's sequence: write `CP_CSQ_CNTL` and `CP_CSQ_MODE` to 0; assert and release the CP soft reset in the RBBM; optionally load `CP_RB_RPTR_WR` with `RB_RPTR_WR_ENA` set; write `CP_RB_WPTR` to match; restore the queue mode. The read pointer resets to 0 unless `CP_RB_RPTR_WR` is used. **Established** as AMD text (R5xx 5.8, printed page 24), **inferred** for the R300. Linux's `r300_asic_reset` warns the CP reset can lock the host (**software expectation**).
- **IRIX X module engine reset.** Reads PLL register 0x0d, ORs in 0x1fff8000 (sclk clock-force bits, **inferred** from Linux names); writes 0 to `CP_CSQ_CNTL`; writes `RBBM_SOFT_RESET` (0xf0) = 0x79 then 0 (bits 0, 3, 4, 5 and 6, which `r300d.h` names the CP, RE, PP, E2 and RB resets), reading it back each time; polls `RBBM_STATUS` bit 31 clear with no counter; waits for `MC_STATUS` (0x150) bit 4 (chip codes 44, 45, 52) or bit 2 (others), and restores the PLL. **Software expectation** ([display control](../display/board-attachment.md#display-control)).
- **IRIX kernel recovery.** Spins on `CP_STAT` bit 30 (`CMDSTRM_BUSY`), then `RBBM_STATUS` bit 31, with no limit; queues two small packet sequences with a marker. **Inferred** (decompiler reading only).
- **`CP_STAT` busy bits.** 0 `MRU`, 1 `MWU`, 2 `RSIU`, 3 `RCIU`, 9 primary fetcher, 10 indirect-1 fetcher, 11 and 12 primary and indirect queues, 13 interpreter, 14 and 15 indirect-2 fetcher and queue, 28 GUI DMA, 29 video DMA, 30 `CMDSTRM_BUSY`, 31 `CP_BUSY`. **Established** as AMD text (R5xx page 154).
- **Idle wait.** IRIX writes `RB2D_DSTCACHE_CTLSTAT` = 0xf and `WAIT_UNTIL` = 0x70000, then polls up to 2,000,000 times before sleeping ([polled waits](../display/interrupts-and-waits.md#polled-waits)).
- **3D pipe reset.** Different from the CP reset; see [ga](../ga/README.md#reset-values) for `GA_SOFT_RESET`.

## Interrupts

- **Source in the CP.** The CP-related interrupt the public Linux driver uses is the software interrupt, `GEN_INT_STATUS` bit 25 (`SW_INT_TEST`; written 1 raises it through bit 26, `SW_INT_FIRE`) (**software expectation**, [interrupts](../../software/linux-sn2/r300-interrupts.md#1-the-registers)). A DMA descriptor table can raise one when finished unless `INTDIS` is set (R5xx 5.7). The R5xx adds a scratch-compare interrupt (R5xx 10.1.13): a scratch pair written to memory at or above a driver-set pair asserts it; it is not part of the R300 documentation.
- **What IRIX does.** The ring-location routine writes 0x2000000 (acknowledge bit 25); the kernel connects one handler that handles only bit 2 (vertical sync). It enables no CP interrupt and waits for completion by polling ([interrupts](../display/board-attachment.md#interrupts), [what start-up waits on](../display/interrupts-and-waits.md)). **Software expectation** for the paths read; which other bits IRIX enables through the frame-lock and sync enable tables is **unknown**, settled by reading those two enable routines and their tables.
- **3D units.** None of the nine other 3D units raises an interrupt of its own.

## Byte order

The chip is little-endian on a big-endian host. The registers are plain 32-bit words that IRIX stores as words. The byte-swap controls of the 3D engine:

- **Ring and read-pointer:** `CP_RB_CNTL.BUF_SWAP` (17:16) and `CP_RB_RPTR_ADDR.RB_RPTR_SWAP` (1:0). **Established** as AMD text; the value IRIX leaves in `BUF_SWAP` is **unknown** (set outside the routine read).
- **DMA descriptors:** `SRC_SWAP` and `DST_SWAP`, each 0 none, 1 16-bit, 2 32-bit, 3 half-dword swap. **Established** as AMD text.
- **Vertex fetch:** `VAP_CNTL_STATUS.VC_SWAP` (1:0). **Established** ([vap](../vap/README.md#byte-order)).
- **Surfaces:** `RB3D_COLORPITCH.COLORENDIAN`, `ZB_DEPTHPITCH.DEPTHENDIAN`, `TX_OFFSET.ENDIAN_SWAP`, each 0 none, 1 word, 2 dword, 3 half-dword. **Established** as AMD text.
- **Bridge window:** the bridge swaps per window as well ([byte order](../display/board-attachment.md#byte-order)). Whether the ring, status page and surfaces need the chip swap or the bridge swap is **unknown** for IRIX, settled by the value the X module leaves in `BUF_SWAP` and the swap fields in its surface state.

## Error behaviour

- **No error status.** No CP or 3D register reports an error. The failure shapes are hangs and wrong output: a wait that never ends (the X module's idle and FIFO waits give up after 2,000,000 reads, reset the engine and loop; the kernel waits on `RBBM_STATUS` bit 31 have no bound) ([polled waits](../display/interrupts-and-waits.md#polled-waits)).
- **Undefined packets.** What the microcode does with an unknown type-3 opcode, a count that overruns the ring or a type-0 write to a read-only register is **unknown**; no AMD document states it. Would be settled by the microcode disassembly.
- **Bad state.** AMD notes specific invalid combinations (Z fast fill with compression, listed in [zb](../zb/README.md#errata-and-driver-workarounds)) and says the hardware can hang.

## Timing and ordering of 3D register writes

The R3xx guide marks each colour buffer register in its description; the R5xx driver notes (section 10.3.2) give the same lists with the stall rules. The notes describe the R5xx design; the R3xx marks are **established** as AMD text for the R3xx, and the R5xx rules are **inferred** for it.

- **Unpipelined registers** stall the pipe until the unit has drained: a write waits for every quad already in the unit, and a run of unpipelined writes with no quad between costs one stall. Colour buffer: `RB3D_CCTL`, `RB3D_COLOR_CLEAR_VALUE`, `RB3D_COLOROFFSET`, `RB3D_COLORPITCH`, `RB3D_DSTCACHE_CTLSTAT`, `RB3D_AARESOLVE_*`, `GB_TILE_CONFIG`, `GB_AA_CONFIG`. Z buffer: `ZB_FORMAT`, `ZB_ZCACHE_CTLSTAT`, `ZB_BW_CNTL`, `ZB_DEPTHOFFSET`, `ZB_DEPTHPITCH`, `ZB_DEPTHCLEARVALUE`, `ZB_HIZ_OFFSET`, `ZB_ZPASS_*`, `ZB_DEPTHXY_OFFSET`.
- **Partly pipelined** (stall about 15 cycles): `RB3D_ROPCNTL`, `RB3D_CLRCMP_FLIPE`, `RB3D_CLRCMP_CLR`, `RB3D_CLRCMP_MSK`. **Fully pipelined:** `RB3D_BLENDCNTL`, `RB3D_ABLENDCNTL`, `RB3D_COLOR_CHANNEL_MASK`, `RB3D_CONSTANT_COLOR`, `RB3D_DITHER_CTL`, `ZB_CNTL`, `ZB_ZSTENCILCNTL`, `ZB_STENCILREFMASK`, `ZB_HIZ_DWORD`.
- **Write unpipelined first** (R5xx 10.3.2.2): an unpipelined write waits on earlier pipelined ones.
- **Texture registers.** Global ones (`TX_INVALTAGS`, `TX_PERF`) make the shader unit wait for the texture unit to flush completely; per-stage ones wait until that stage is idle, so rotating through the 16 sets avoids stalls ([tx](../tx/README.md#timing-and-ordering)).
- **Flush rule.** Every 3D operation must end with a register write to the scan converter, shader or a later block; otherwise the scan converter and rasterizer never signal idle (R5xx 10.2.3).
- **Cache flushes** take hundreds of cycles; flushing a clean cache takes one cycle (R5xx 10.5.3).
- **IRIX.** Every submit ends with the cache flush, wait for idle and time stamp above ([fences](../../software/model-contract/r300-stream-3d-state.md#6-fences-scratch-and-the-timeline)); writing the 3D registers through the ring keeps them ordered with draws.

## Revision differences

- **R300 and R350.** Same ASIC table, same microcode (`R300_cp.bin`), two raster pipes (`1002:4144` and `1002:4148` are one-pipe variants) and the same CP registers in public code. The one 3D difference in the public drivers is the texture macro-tile switch comparison (`>=` on the R350, `>` on the R300; [tx](../tx/README.md#revision-differences)). **Software expectation** ([R350 over R300](../display/r350-r420-delta.md#r350-over-r300)).
- **RV350 and later.** `GB_TILE_CONFIG.PIPE_COUNT` 0 is the one-pipe setting; 8x8 Z plane compression and `GB_Z_PEQ_CONFIG` appear (R5xx 10.4.9). **Established** as AMD text for RV350.
- **R420.** Four-pipe `GB_PIPE_SELECT`, the 512-instruction fragment banks (`US_CODE_BANK`, `US_CODE_EXT`, `US_ALU_EXT_ADDR`), six vertex engines, the memory controller's indirect port, and resync errata around `CP_RESYNC_*`. **Software expectation** ([R420 over R300](../display/r350-r420-delta.md#r420-over-r300), [R420 delta](../../software/linux-sn2/r420-delta.md)).
- **R5xx** adds shader model 3, scratch-compare interrupts, new soft reset bits for the CP (0x32005 resets the GA, CP and VAP; R5xx 10.1.9 to 10.1.12) and host-request changes for `ISYNC_CNTL`, `RBBM_GUICNTL` and `WAIT_UNTIL` (R5xx 10.1.14). Not part of the R300 or R350.

## Software expectations

- **IRIX.** The state loaders and the draw, clear and fence paths of the GL module: see each unit page's "What IRIX does" and [the state loader readings](../../software/model-contract/r300-stream-state-loaders.md), [stream contract](../../software/model-contract/r300-stream-3d-state.md), [acceptance set](../../software/model-contract/r300-acceptance-set.md#3-command-processor-start-up) and [command stream](../../software/opengl/r300-command-stream.md#ring-protocol).
- **Linux and Mesa.** Linux's kernel checker accepts a fixed packet set and sets the pipe configuration at ring start; Mesa builds one command buffer per flush ([3D stream](../../software/linux-sn2/r300-3d-stream.md)).
- **Index ports, CP DMA, push mode, GART.** The kernel object and X module reach none of them by a constant offset, and the GL module was not scanned for them, so whether IRIX uses them is **unknown**. Linux and Mesa do not use the Z mask, Hi-Z and colour mask index ports, push mode or the GART either; that page covers the public stack only and reads no IRIX file ([out of scope](../../software/linux-sn2/r300-out-of-scope.md)).

## Errata and driver workarounds

- **GA raster reset.** After a hang, an RBBM reset of the GA, then `GA_SOFT_RESET` >= 0x200 (see [ga](../ga/README.md#errata-and-driver-workarounds)).
- **CP reset can lock the host** (Linux comment, software expectation); IRIX's kernel recovery spins on `CP_STAT` bit 30 first.
- **R420 resync.** After the CP starts, Linux writes `CP_RESYNC_ADDR` and `CP_RESYNC_DATA` (0xdeadbeef) as a two-register packet at the head of the ring on the R420 only (`r420_cp_errata_init`; [R420 delta](../../software/linux-sn2/r420-delta.md#27-where-the-init-order-differs)). Public code does it for no other chip, so it is a **software expectation** that the R300 and R350 do not need it.
- **Ring write pointer.** The user-space module writes `CP_RB_WPTR` itself; the status page offset +512 and the ring start rule above are the only fix-ups recorded. No erratum is recorded for the ring itself on the R300 or R350.

## Board wiring

Not covered by this page's units beyond the chip: the card sits behind a bridge and raises one shared interrupt; see [board attachment](../display/board-attachment.md#board-wiring).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map and access widths](#register-map-and-access-widths) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up through the command processor](#bring-up-through-the-command-processor) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [CP DMA descriptors](#cp-dma-descriptors) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering of 3D register writes](#timing-and-ordering-of-3d-register-writes) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | [Packets](#packets) (the processor moves packets and register values and computes no pixels; formats are in [rb3d](../rb3d/README.md), [tx](../tx/README.md) and [zb](../zb/README.md)) |
| algorithms | [Microcode](#microcode) (the packet decoder is the microcode; no hash, CRC or filter is programmed through these registers) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Used by

- [ga](../ga/README.md), [su](../su/README.md), [sc](../sc/README.md), [rs](../rs/README.md), [us](../us/README.md), [vap](../vap/README.md), [tx](../tx/README.md), [zb](../zb/README.md), [rb3d](../rb3d/README.md): link here for the shared facts above.
