# The R300 and R420 2D engine: reset state, tiling, coordinates, status and the copy packet

What a model of the Prism's FireGL X3-256 (R420) needs from the 2D engine that the [register table](registers.md) does not say. The R350 and R300 share the answers except where a row says otherwise. Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. A driver's writes and waits say what software expects, not what the silicon does.

## Sources

- AMD *Radeon R5xx Acceleration*, revision 1.5, 8 June 2010 ("R5xx"). It describes a later chip. Where it is used for R3xx and R4xx, a driver for those chips builds the same words, or the row says inferred.
- Linux `drivers/gpu/drm/radeon/` at the `references/code/linux` pin (`r100.c`, `r300.c`, `r420.c`, `radeon_asic.c`, `radeon_reg.h`, `reg_srcs/`), and the 2.6.30 user-mode-setting DRM (`radeon_state.c`, `r300_cmdbuf.c`).
- xf86-video-ati at the `references/code/xf86-video-ati` pin (EXA) and at 6.8.2 (XAA).
- IRIX 6.5.30 `fglrx_drv.so` ([routine readings](../../software/xsgi/fglrx-drv-functions.md), [register accesses](bit-layouts.md)).
- The Prism's X driver, `fglrx_drv.o` (ia64, sha256 `caf201a0910496945a08b18d2df5a663ef8c243d9c354efeba64fc87432ae52d`) from `fglrx-4.3.0-sgi306rp12.2.9.1.ia64.rpm` on the SGI ProPack 3 SP6 proprietary software CD: `R200EngineRestore` (text offset 0x760) and `R200EngineInit` (0xc20), disassembled with binutils.
- The R3xx 3D register guide and the M56 and RV630 register references do not describe the 2D block.

## Reset values

Every one is **unknown**: `DP_GUI_MASTER_CNTL` (0x146c), `DST_PITCH_OFFSET` (0x142c), `SRC_PITCH_OFFSET` (0x1428), `DEFAULT_OFFSET` (0x16e0), `DP_CNTL` (0x16c0), `DP_WRITE_MASK` (0x16cc), `DEFAULT_SC_BOTTOM_RIGHT` (0x16e8), `SC_TOP_LEFT` (0x16ec) and `SC_BOTTOM_RIGHT` (0x16f0). No reference above states them. The option ROM's init tables were not read for writes to them.

What the drivers write is a state after start-up, not a reset value:

| Writer | Writes at engine start | Rating |
|---|---|---|
| IRIX and Prism `fglrx` (`R200EngineRestore`, same sequence in both) | `RB2D_DSTCACHE_MODE` 0 (not on R300-class chip codes), `DEFAULT_OFFSET`, clears bit 29 of `DP_DATATYPE`, `DEFAULT_SC_BOTTOM_RIGHT` 0x1fff1fff, `DP_GUI_MASTER_CNTL` (depth code << 8, ORed with 0x100030d0), line registers 0, brush and source foreground all ones and background 0, `DP_WRITE_MASK` all ones | established |
| xf86-video-ati (`RADEONEngineRestore`) | `DEFAULT_OFFSET` or the two pitch-offset registers, the default scissor, `DP_GUI_MASTER_CNTL`, brush and source colours, `DP_WRITE_MASK` all ones | established |
| Linux `radeon` | `RB2D_DSTCACHE_MODE` bits 8 and 17 only, and none of the 2D drawing registers; its blit packet carries what it needs except `DP_CNTL` | established |

**Model rule.** Zero is as good as any value, and is a choice, with one trap: Linux's buffer move never writes `DP_CNTL`, so the [copy packet](#bitblt_multi) must not take its direction from a zeroed register.

## What differs from the R100 register set

| Item | Detail | Rating |
|---|---|---|
| Registers and packets | Linux moves buffers with the R100 routine (`r100_copy_blit`) on R300 and R420 and lets the same 2D registers through its command checker | established |
| `RB2D_DSTCACHE_MODE` (0x3428) | Linux sets bits 8 and 17 on R300 and R420; xf86-video-ati 6.8.2 says writing 0 hangs an R300 | established |
| Engine soft reset | xf86-video-ati resets only the CP, HI and E2 blocks on an R300-class chip | established |
| Pipes | the 2D engine draws through the pixel pipes (`DST_PIPE_CONFIG` auto-config, set by both drivers) | inferred |
| Larger pixels | R5xx section 1.4 lists "2D support for larger pixels (Pitch at 16b)" among the R3xx-to-R4xx changes and says no more; no driver read uses it | unknown |
| Host writes | before R5xx, writes in 0x1400 to 0x1eff and 0x2000 to 0xffff are queued in the command FIFO (R5xx section 10.1.14) | established |

## Tiling

| Fact | Rating |
|---|---|
| The pitch-offset word holds the offset in 1 KiB units (bits 21:0), the pitch in 64-byte units (29:22), macro tiling (30) and micro tiling (31), for source and destination alike (R5xx packet `SETUP_BODY`; Linux `radeon_reg.h`) | established |
| A macro-tiled 2D surface has the same layout as a colour buffer and the scan-out ([tiled surfaces](../../software/linux-sn2/r300-tiling.md)): the drivers render and scan out surfaces that the 2D engine copies with bit 30 set | inferred |
| A micro-tiled destination uses the same 32-byte micro block (4 by 2 pixels at 32 bits): R5xx defines one micro layout for memory, but its list of micro-tile users names no 2D engine | inferred |
| IRIX and Prism `fglrx` read the screen back to system memory with `BITBLT_MULTI` (control word `0x52cc30f3`), a source pitch-offset word with bits 30 and 31 both set and a linear staging destination. Both bits are set when the stereo word of the driver record is zero and a second word is nonzero (`R200CPReadPixmap` in both drivers, `R200CPReadDisplay` in the [IRIX readings](../../software/xsgi/fglrx-drv-functions.md)) | established for the words stored |
| So the silicon reads a micro- and macro-tiled source, in the layout of the screen buffer itself: the driver hands the staging rows to the client as screen pixels | inferred |
| Linux refuses a micro-tiled source (`r100_reloc_pitch_offset`, "Cannot src blit from microtiled surface"); R5xx gives the source word the same bit 31 (R5xx Acceleration v1.5, PDF page 37) | established |
| A micro-tiled source layout particular to blits: the R3xx register reference, R5xx Acceleration v1.1 to v1.5, M56 and RV630 guides describe none. The micro-block table of R5xx v1.5 (PDF page 9) names its users and lists no 2D engine | unknown |
| Which 16-bit micro block (8 by 2 or 4 by 4) the single micro bit selects | unknown |

**Model rule.** Use one tile address function for 2D, colour buffer and scan-out, micro-tiled sources included; bits 30 and 31 of the source word mean what they mean for the destination.

## Split offset and pitch registers

`DST_OFFSET` (0x1404), `DST_PITCH` (0x1408), `SRC_OFFSET` (0x15ac) and `SRC_PITCH` (0x15b0).

| Fact | Rating |
|---|---|
| IRIX `fglrx` writes `DST_OFFSET` with the frame buffer's card address (the word it also writes to `DISPLAY_BASE_ADDR`) and `DST_PITCH` with the display width times bits per pixel shifted right 3: both in bytes, not the 1 KiB and 64-byte units of the word. `SRC_OFFSET` and `SRC_PITCH` get the same two values | inferred (the fields are read from record offsets) |
| `DP_CNTL` bits 4:3 are named for the destination only (`RADEON_DP_DST_TILE_*` in Linux `radeon_reg.h`); no public header read names a source field, and no held AMD document (R3xx, R5xx, M56, RV630, RV670, RS690) describes `DP_CNTL` at all | established for the names |
| Both `fglrx` drivers, on a tiled screen, set bits 4:3 to the screen's tile mode (1 macro, 2 micro, 3 both), write that same number to the unnamed register 0x1700, then give source and destination through the split registers (`R200CPSetupForScreenToScreenCopy`) | established for the words stored |
| No path traced gives split source and destination different tiling: `R200CPSetupForScreenToScreenCopy` and the Prism `R200CPSetupForMono8x8PatternFill` point both at one surface, and the sources traced as tiled apart from their destination are given by pitch-offset words | inferred |
| So a split source on a tiled screen is read tiled. Whether `DP_CNTL` bits 4:3, register 0x1700 or both do that | unknown |
| The split registers and the pitch-offset word load the same engine state, so the last write wins: IRIX sets the pitch-offset control bits of `DP_GUI_MASTER_CNTL` and then writes only the split registers | inferred |
| Alignment the split registers require | unknown |

**Model rule.** A pitch-offset write sets offset = bits 21:0 << 10, pitch = bits 29:22 * 64 and that side's tile = bits 31:30; a split write sets the byte offset or byte pitch and leaves tiling alone. A `DP_CNTL` write sets both sides' tile from bits 4:3, so a later pitch-offset word replaces its own side. The source half of that is the model's choice. A `DP_GUI_MASTER_CNTL` write with a pitch-offset control bit clear loads that side from `DEFAULT_OFFSET`.

## Copy direction

| Fact | Rating |
|---|---|
| `DP_CNTL` bit 0 is left to right and bit 1 top to bottom, and `SRC_Y_X` and `DST_Y_X` name the first pixel in that direction: xf86-video-ati and both `fglrx` drivers add width - 1 or height - 1 when copying backwards | established |
| Drivers choose the direction from the overlap, so a wrong direction corrupts an overlapping copy by reading pixels already written | inferred |
| The exact smear (it depends on the engine's burst and cache size) | unknown |

**Model rule.** Copy pixel by pixel in the programmed direction with no snapshot of the source.

## Coordinates and scissors

| Fact | Rating |
|---|---|
| `DST_Y_X` and `SRC_Y_X` hold y in the high half and x in the low | established |
| Packet coordinates are signed 14-bit, -8192 to 8191, with bits 15:14 copying bit 13 (R5xx `PAINT` and `BITBLT`); the registers are read the same way | inferred |
| Widths and heights are unsigned 14-bit | established |
| `SC_TOP_LEFT` and `SC_BOTTOM_RIGHT` as registers: xf86-video-ati writes a negative value as sign and magnitude (bit 15 or 31 set, magnitude below), not two's complement | inferred |
| Top and left are inclusive; bottom and right are exclusive: xf86-video-ati adds 1 to each right and bottom bound the X server gives it (the server's own convention was not read) | inferred |
| `DP_GUI_MASTER_CNTL` bits 2 and 3 select the packet's source and destination scissors; clear means the default scissor, whose top left is 0,0 (R5xx) | established |

QEMU's generic ATI model treats bottom and right as inclusive; that is a model, not evidence.

**Model rule.** Draw x in [left, right) and y in [top, bottom); 0x1fff then still covers Linux's largest blit, 8191 rows.

## Status while the engine runs

| Fact | Rating |
|---|---|
| `RBBM_STATUS` (0xe40) bits 6:0 count free command FIFO entries. Linux, xf86-video-ati and IRIX wait for at least 64 before an idle wait, so an idle chip reports 64 | established (the waits), inferred (the FIFO depth) |
| Bit 31 (`GUI_ACTIVE`) is set while the engine or FIFO has work; drivers poll it until clear | established |
| Bits 18 (`RB2D_BUSY`) and 17 (`E2_BUSY`) are the 2D blocks; no 2D wait read tests them | inferred |
| Drivers then flush `RB2D_DSTCACHE_CTLSTAT` (0x342c) and wait for bit 31 to clear | established |

**Model rule.** A synchronous engine reads 0x00000040; bits 6:0 must never stay below 64, or every idle wait times out.

## BITBLT_MULTI

A type-3 packet, opcode 0x9b, header `0xc0009b00 | (body dwords - 1) << 16`. Fields follow in this order (R5xx section 6.2.2; Linux `r100_copy_blit`, the 2.6.30 DRM and IRIX `fglrx` build the same words):

| Dword | Present | Meaning | Rating |
|---|---|---|---|
| `GUI_CONTROL` | always | written to `DP_GUI_MASTER_CNTL` | established |
| source pitch-offset | bit 0 | else the default | established |
| destination pitch-offset | bit 1 | else the default | established |
| source scissor bottom right | bit 2 | right in 13:0, bottom in 29:16 | established |
| destination scissor top left, bottom right | bit 3 | same layout | established |
| brush data | brush type in bits 7:4; none for type 15 | | established |
| then per rectangle: source, destination | | x in the high half, y in the low (the reverse of `DST_Y_X`) | established |
| and size | | width in 29:16, height in 13:0 | established |

The rectangle triple repeats to the end of the packet. Source and destination name the top left corner (R5xx), and Linux's move never writes `DP_CNTL`, so the packet copies left to right and top to bottom, or its microcode sets the direction itself (**inferred**). What it does with an overlapping pair is **unknown**.

Linux's use: ARGB8888, ROP S, memory source, write mask and colour compare reset by `GUI_CONTROL` bits 30 and 28, pitch 4096 bytes, one row per page, at most 8191 rows a packet, then a 2D cache flush and `WAIT_UNTIL`.

**Model rule.** Execute each triple with top-left coordinates, left to right and top to bottom, whatever `DP_CNTL` holds.
