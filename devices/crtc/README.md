# crtc: second display head, cursors, palette, DAC and panel link

The registers of the R3xx-class FireGL chips (R300 in the FireGL X1, R350 in the X2) that run the two display heads beyond what the [display](../display/README.md) unit holds: the second CRTC's timing, offset and pitch (CRTC2), the line and frame counters, the two hardware cursors, the palette index port, the DAC and display-output controls and the flat-panel (DVI, "FP") timing and stretch registers. Other names: second head, head 2, CRTC2, "dual-head", the RAMDAC palette (look-up table), the digital output (TMDS or DVI transmitter side), the `RADEON_CRTC2_*`, `RADEON_CUR*`, `RADEON_PALETTE_*` and `RADEON_FP_*` names of the public Linux header, and in the IRIX X module the routines `R200SaveCrtc2Registers`, `R200RestoreCrtc2Registers`, `R200SetCursorPosition`, `R200SetCursorColors`, `R200LoadCursorImage`, `FGLSetGammaData`, `R200SaveFPRegisters` and `R200RestoreFPRegisters`.

The register map is [registers.toml](registers.toml). Every item is graded inferred because names and offsets come only from the public Linux radeon header and no bit layout is carried; [registers.md](registers.md) is the generated table. Bit layouts of the registers IRIX reads in full (`CRTC_GEN_CNTL`, `CRTC2_GEN_CNTL`, `CRTC_OFFSET_CNTL`, `CRTC_STATUS`, `DAC_CNTL`, `FP2_GEN_CNTL`) are in the [display](../display/bit-layouts.md#bit-layouts) unit. Grades follow [AGENTS.md](../../AGENTS.md) section 5; **software expectation** means public Linux code (pinned commit db2ddb871435) and is a cross-check, not proof of what IRIX or the silicon does. Which registers IRIX reaches comes from the constant-offset inventory ([mmio.jsonl](../../generated/inventory/mmio.jsonl)); an access through a computed offset would not appear there.

## What IRIX does with each group

| Group (offsets) | Reached by | Grade |
|---|---|---|
| CRTC2 timing and geometry (0x300 to 0x30c, 0x324 to 0x32c) | `R200SaveCrtc2Registers`, `R200RestoreCrtc2Registers`, `R200SaveConsoleModeRegs`, and for offsets `R200AdjustFrame` and `R200CloneAdjustFrame` | software expectation that the accesses exist (constant offsets); their values and roles are by the public names, inferred |
| CRTC1 offset, right-eye offset and pitch (0x220, 0x224, 0x22c) | `R200AdjustFrame`, `R200Save/RestoreCrtcRegisters`, `ProcFGLCheckBuffers`; 0x220 also by the TMDS transmit routine | as above |
| Frame counter `CRTC_CRNT_FRAME` (0x214) | read by the second-head transmitter routine to wait for 2 or 3 frames ([board-attachment.md](../display/board-attachment.md#display-control)) | software expectation |
| Line counters (0x210, 0x310) and `GUI_TRIG_VLINE` (0x218, 0x318) | the image-sync driver writes the saved line value masked by 0x7ff to 0x210 and 0x310 ([board-attachment.md](../display/board-attachment.md#image-sync-option-board)); `SGIVC_set_gui_vline` writes the packed word `X \| ((X+1) << 16)` to 0x218, 0x318 or both | the accesses are software expectation; what X is, and that these are the trigger registers, is inferred ([hw-explanations](../../software/xsgi/hw-explanations-voyager-w1.md)) |
| Cursors (0x260 to 0x270, 0x360 to 0x370) | `R200SetCursorPosition` (writes position, offset and hot-spot words), `R200SetCursorColors` (two colour words), `R200LoadCursorImage`, `R200HideCursor`, `R200ShowCursor` | position and colour writes software expectation; the layout of the words inferred |
| Palette (0xb0, 0xb4, and the 30-bit data port at 0xb8) | `FGLSetGammaData`, `Rage6SetGamma16Correction`, `R200LoadPalette`, `R200SavePalette`, `R200RestorePalette` | software expectation ([x-driver-functions.md](../../software/xsgi/x-driver-functions.md#gamma-and-palette)) |
| Display output `DISP_OUTPUT_CNTL` (0xd64) | `R200CrtIsPhysicallyConnected`, `R200RestoreCrtc2Registers`, `R200Restore2ndTMDSRegisters`, the TMDS transmit routine | access software expectation, bits unknown |
| Panel link (0x284, 0x28c, 0x290, 0x2c4, 0x2c8) | `R200SaveFPRegisters`, `R200RestoreFPRegisters`, `R200EnableDisplay`, `R200DisplayPowerManagementSet`, `R200GetBIOSParameters` | access software expectation, bits inferred |
| `DISP_MISC_CNTL` (0xd00), `DAC_MACRO_CNTL` (0xd04), `DISP_PWR_MAN` (0xd08), `CRTC2_STATUS` (0x3fc), `CRTC2_CRNT_FRAME` (0x314) | no constant-offset access in the kernel object or X module | software expectation as a negative of the constant-offset scan (computed offsets not traced); no shipped access was found, so only the public names say what they are |

## Register map

The map is [registers.toml](registers.toml). Roles by the public names (software expectation, `radeon_reg.h`): `CRTC2_H_TOTAL_DISP`, `CRTC2_H_SYNC_STRT_WID`, `CRTC2_V_TOTAL_DISP` and `CRTC2_V_SYNC_STRT_WID` hold the second head's horizontal and vertical totals and sync positions; `CRTC2_OFFSET`, `CRTC2_OFFSET_CNTL` and `CRTC2_PITCH` the scan-out start address, its control and the line pitch (the same roles as the first head's registers in [tiled-scanout.md](../display/tiled-scanout.md#crtc_offset_cntl-0x228)); `CRTC2_STATUS` the second head's status. `CUR_*` and `CUR2_*` are the first and second head's cursor image address, position, hot-spot offset and two colours. `PALETTE_INDEX` and `PALETTE_DATA` are the palette port. The `FP_*` registers are the panel link's timing and stretch controls; `DISP_OUTPUT_CNTL`, `DISP_MISC_CNTL`, `DAC_MACRO_CNTL` and `DISP_PWR_MAN` route outputs and power. Which head the cursor words belong to follows a driver byte at record +0x5a: zero selects the 0x26x set and CRTC_GEN_CNTL, nonzero the 0x36x set and CRTC2_GEN_CNTL (read from `R200SetCursorColors` and `R200HideCursor`; **inferred** that nonzero means the second head).

Gap in the generated table: the 30-bit palette data port at 0xb8 (`PALETTE_30_DATA` in the public header) is written by IRIX and is not in [registers.toml](registers.toml); see [the gamma routine reading](../../software/xsgi/x-driver-functions.md#gamma-and-palette).

## Reset values

**Unknown** for every register in the unit: none of the three AMD documents held (R3xx, R5xx Acceleration, M56) lists these legacy display registers (no `CRTC2_*`, `CUR_*`, `PALETTE_*`, `FP_*` or `DISP_*` entry; [amd-register-match.tsv](../display/amd-register-match.tsv) shows 0x200 to 0x3fc as not listed), and IRIX never relies on one (the kernel clears the enable and cursor bits of both `CRTC_GEN_CNTL` words at attach and the X module programs the rest from the mode, [attach writes](../display/board-attachment.md#first-register-writes-at-attach)). What the option ROM leaves is the VESA mode 0x107 state described in [int10-vesa-services.md](../rom/int10-vesa-services.md#the-irix-vga-layers-mode-0x107) and is not a reset value. M56 lists only `CRTC_EXT_CNTL` at another offset and layout (DISPDEC 0xE054, page 2-196, VGA fields, default 0), a later part, so it settles nothing here. Would be settled by an AMD reference for the R300 display block with default columns or a published register dump of a freshly reset chip.

## Bring-up sequence

1. The kernel, at attach and again before it connects its interrupt, clears bit 25 (CRTC enable) and bit 16 (cursor enable) of the first head's `CRTC_GEN_CNTL` (0x50) and the second head's `CRTC2_GEN_CNTL` (0x3f8) ([first register writes](../display/board-attachment.md#first-register-writes-at-attach)). By the public bit names (software expectation) both heads are then off after attach.
2. The ROM sets VESA mode 0x107 (1280 by 1024, 8 bits, 256 colours) in the kernel's x86 emulation on the console board only ([attach sequence](../display/board-attachment.md#attach-sequence)).
3. The X module's mode switch sets tiling (`bR200SetTilingMode`: clears the eight surface windows on the first head, then the head's offset-control word), computes the scan-out start (`vCalcCRTCOffsetRegs`), programs the PLL through the index and data pair 0x8 and 0xc, loads the palette (`FGLSetGammaData`) and writes timing and offsets for each head; the routine-level order is in [x-driver-functions.md](../../software/xsgi/x-driver-functions.md#tiling-frame-offsets-and-mode-switch) and [fglrx-drv-functions.md](../../software/xsgi/fglrx-drv-functions.md#screen-set-up).
4. A second-head transmitter sync rewrites `CRTC2_GEN_CNTL` and waits 2 or 3 frames on the frame counter ([display control](../display/board-attachment.md#display-control)). Linux's order on the same chip (modes, then cursors, then enable) is in [radeon-r350-probe-and-modeset.md](../../software/linux-sn2/radeon-r350-probe-and-modeset.md#9-the-mode-set-and-the-framebuffer-client).

## Interrupts

The heads raise the vertical-sync interrupts through `GEN_INT_CNTL` and `GEN_INT_STATUS`, which are in the display unit: IRIX enables only the first head's source (bit 2 in 6.5.30, bit 0 in the 6.5.22 patch) and clears the second head's bit 6 on teardown; no shipped path enables the second head's ([interrupts](../display/board-attachment.md#interrupts), [interrupts-and-waits.md](../display/interrupts-and-waits.md#a-interrupt-sources-and-acknowledge)). Linux uses bits 0 and 9 for the two vertical blanks and the panel-link sense bits for hot-plug (software expectation, [r300-interrupts.md](../../software/linux-sn2/r300-interrupts.md#5-vertical-blank)). The status bit is inferred to latch at each vertical blank whether or not it is enabled, because `R200WaitForVerticalSync` polls it with nothing enabled (no caller was found).

## DMA and byte order

The heads read the frame buffer and the cursor images from the card's local memory; they are not bus masters on the host bus, so there are no descriptors (**inferred**: nothing written to these registers names a host address, and the frame buffer is in BAR 0). Registers are 32-bit little-endian words stored as plain words by IRIX. The 8-bit palette index store at 0xb3 and the PLL index store at 0xb are single-byte stores into dwords whose byte-lane handling through the bridge is **unknown** ([byte order](../display/board-attachment.md#byte-order)). Which byte order the heads expect for frame-buffer and cursor pixels is **unknown**: the BAR 0 word-values mapping and `CRTC_GEN_CNTL.CRTC_PIX_WIDTH` are the only controls found, and no swap setting was traced; settled by the surface swap controls (`SURFACE_CNTL`, 0xb00; values not read) that the X module writes.

## Pixel formats and arithmetic

- **Frame buffer.** `CRTC_PIX_WIDTH` selects 8-bit palette, ARGB1555, RGB565, RGB888 or ARGB8888 by the public header (inferred, [registers.md](../display/registers.md)); IRIX drives 8 bits a channel at every depth the X module serves, and 16 bits per pixel without the overlay flag uses a 64-entry palette form ([colour output chain](../display/README.md#colour-output-chain-and-the-default-gamma)). The address of a pixel in the tiled front buffer and how the head fetches it is [tiled-scanout.md](../display/tiled-scanout.md#address-formula).
- **Palette.** 256 entries of 3 by 10 bits written through `PALETTE_30_DATA` after the index; the gamma arithmetic that fills it is in [the colour output chain](../display/README.md#colour-output-chain-and-the-default-gamma) (software expectation, `FGLSetGammaData`).
- **Cursor.** The X module registers a 64 by 64 cursor (flag word 0x307), sizes an off-screen area for 1024 bytes and records two image offsets 1024 bytes apart. **Inferred**: 1024 bytes for 64 by 64 pixels is two bits per pixel, so the image is the source/mask form and the two colour registers give the two cursor colours, not ARGB; that the two offsets are one per head is also inferred. The bit order and the use of the flag word are **unknown**; reading the copy loops of `R200LoadCursorImage` (0x40dc00) against the XFree86 cursor flag definitions would settle them ([fglrx-drv-functions.md](../../software/xsgi/fglrx-drv-functions.md#acceleration-hooks-overlay-cursor-and-read-back)).

## Error behaviour, timing and ordering

- No register here reports an error. A wrong mode shows as a blank or unsynchronised head.
- The kernel's restart of both heads clears the CRTC enable bit on the first head then the second, then writes the originals back in that order, with a `sync` after every store; the second-head transmitter sync waits 2 or 3 frames on `CRTC_CRNT_FRAME` ([display control](../display/board-attachment.md#display-control)).
- The overlay and cursor merge points relative to the palette are **unknown** (the overlay routines were not traced to a palette stage); settled by reading the `FIREGL_Overlay*` routines against the DAC registers.
- When a `CRTC_OFFSET` write takes effect (immediately or latched at vertical blank) is **unknown**; no AMD document held lists the register. Settled by an AMD display reference for the R300, or by the order of the X module's offset writes and frame-counter waits in `R200AdjustFrame`.

## Revision differences, errata and algorithms

R300 and R350 use the same display block in the public code; no difference is recorded. Public Linux shows no R300 register that R420 moved ([r350-r420-delta.md](../display/r350-r420-delta.md#r420-over-r300)). The IRIX-specific `CRTC_OFFSET_CNTL` bits 20:17 and the 0x294 field used for stereo are not documented by any public source read ([stereo](../display/board-attachment.md#display-control)). No erratum is recorded for these registers. The only algorithms are the gamma curve (above) and the tiled address formula.

## Board wiring

Two DVI-I connectors per card, one per head, with DDC lines and DAC assignments from the option ROM connector table; which connector is CRTC 1 or CRTC 2 and which DAC or the panel link drives it is **unknown** ([board wiring](../display/board-attachment.md#board-wiring)).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | Unknown: none of the six held AMD references (R3xx 3D, R5xx acceleration, M56, RV630, RS690, M76) lists these legacy display registers (no `CRTC2_*`, `CUR_*`, `PALETTE_*`, `FP_*` or `DISP_*` entry; the RV630 and later guides use the later display-controller block) and IRIX relies on no default; would be settled by an AMD reference for the R300 display block with default columns, or a published register dump of a freshly reset chip. See [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and byte order](#dma-and-byte-order) |
| byte order | [DMA and byte order](#dma-and-byte-order) |
| error behaviour | [Error behaviour, timing and ordering](#error-behaviour-timing-and-ordering) |
| timing and ordering | [Error behaviour, timing and ordering](#error-behaviour-timing-and-ordering) |
| revision differences | [Revision differences, errata and algorithms](#revision-differences-errata-and-algorithms) |
| software expectations | [What IRIX does with each group](#what-irix-does-with-each-group) |
| pixel formats and arithmetic | [Pixel formats and arithmetic](#pixel-formats-and-arithmetic) |
| algorithms | [Pixel formats and arithmetic](#pixel-formats-and-arithmetic) |
| errata and driver workarounds | [Revision differences, errata and algorithms](#revision-differences-errata-and-algorithms) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete
