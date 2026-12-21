# Register accesses of the FireGL kernel object and X module

Every memory-mapped register access that the kernel object `fglrx.o` and the X module `fglrx_drv.so` make
through a register aperture, by offset: width, direction, the routines that make it, and the public register at
that offset when there is one. The tables are generated from the binaries by the inventory tooling (the register-window
section of its configuration) and rebuilt by a table script in the shared tools checkout; the
per-offset inventory rows are in [inventory/mmio.jsonl](../../generated/inventory/mmio.jsonl).

Offsets are byte offsets from the start of the register aperture: BAR 2, the 64 KB register window the kernel
attach path maps with the word-values flag ([kernel-attach.md](../../software/kernel/kernel-attach.md), step 5). The X module maps the
same BAR itself.

## Sources

- The shipped objects: `fglrx.o` (a 64-bit relocatable MIPS object) and `fglrx_drv.so` (an n32 shared object).
  The kernel object is read at its section offsets, the X module at its dynamic-symbol addresses.
- Public register names from the Linux radeon driver (`reg_srcs/r300`, `r300d.h`, `r100d.h`, `r300_reg.h`,
  `radeon_reg.h`) and Mesa's `r300_reg.h`, at the pins of the `references/code/linux/` and `references/code/mesa/` submodules.
  The two `r300_reg.h` files are different: Linux's is `drivers/gpu/drm/radeon/r300_reg.h`, Mesa's is
  `src/gallium/drivers/r300/r300_reg.h`, and for some offsets they use different names or only one has a name.
  A row that quotes a macro name from `r300_reg.h` puts the project in front of it when only that project's file defines
  the name; an unqualified one is defined at the same offset in both files. AMD's R3xx 3D
  register reference (listed in [sources/INDEX.md](../../references/documents/INDEX.md)) was not read for this table: it covers
  the 3D block, and the offsets here are mostly the display, interrupt, clock and engine-status registers.
  Linux and Mesa show what the public chips do, not what IRIX does on this board.

## How the code reaches the registers

All of it is established from the disassembly.

- **Kernel object, board record.** The board record holds the mapped register aperture as a 64-bit pointer at
  +656. `fglrx_attach` at 0xbdc, `fglrx_intr` at 0x964, `fglrx_exit` and `fglrx_dma_flush` load it and use
  constant offsets from it.
- **Kernel object, device record.** `firegl_addmap` at 0x1bc50 stores the mapped register aperture at device
  record +1000 (instruction 0x1c2b8) and reads the word at 0xf18 from it at once. It keeps the word's upper half at record +1008 and no routine of the object loads that back ([kernel-drm-functions.md](../../software/kernel/kernel-drm-functions.md)). The `_r6x_*` routines, `firegl_sync_dacs`
  and the interrupt routines load it from there.
- **Kernel object, accessors.** `FGLRXReadRegister` at 0x4908 and `FGLRXWriteRegister` at 0x4950 take a board
  index and a byte offset, look the board up in `fglrx_boards`, load the aperture from board record +656, and
  do one 32-bit load or store. `FGLRXWriteRegister8` at 0x49a0 has the same shape and also stores a 32-bit word,
  not a byte. All three return 5 when the board has no aperture. `FGLRXINPLL` at 0x49f0 takes a board index, a
  PLL index and the byte offsets of the index and data registers: it writes the index masked to six bits with
  `FGLRXWriteRegister8`, then reads the data register with `FGLRXReadRegister`. The addresses of these routines
  sit in `.rodata` at 0xc30 and 0xc38 (and those of the next pair at 0xe80 and 0xe90) as relocated pointers, so
  they are called through a table from outside the object; no routine of `fglrx.o` calls `FGLRXINPLL`.
- **Kernel object, dword accessors.** `fglrxReadMmRegister` at 0x5480 and `fglrxWriteMmRegister` at 0x554c take
  the aperture base and a dword index, scale it by four, and accept only the indexes 184, 185 and 186 (byte
  offsets 0x2e0, 0x2e4 and 0x2e8); any other index calls a helper with message strings and returns zero. `fglrxCompositorI2cRegRead` at 0x5738 is their
  only user (see Not in the tables).
- **X module, driver record.** The screen record's private pointer at +248 leads to the driver record, and the
  mapped aperture is the 32-bit pointer at +48 of that record (`lw s1,248(a0)` then `lw s0,48(s1)` at 0x4441e0
  and 0x4441e8 in `Set_MV_Mode`). Routines use constant offsets from it, with plain word loads and stores and
  no byte swapping in the code.
- **X module, PLL helpers.** `ulRC6PllReadUlong` at 0x42e940 and `vRC6PllWriteUlong` at 0x42e980 take the
  aperture base as their first argument and use the words at +8 and +12 as an index and data pair.
  `R200INPLL` at 0x410dc0 stores the index masked to six bits as a single byte at +11 (the last byte of the
  dword at 0x8) and reads the word at +12.

Narrow accesses are graded as a lane of the dword they sit in: the byte store at 0xb is a store to the index
register at 0x8, and the byte store at 0xb3 a store to the palette index register at 0xb0.

## Grades

The public-name grade compares the offset with the tables above.

- `exact`: one name at the offset in a table written for the R3xx (`reg_srcs/r300`, `r300d.h`, `r100d.h` or
  `r300_reg.h`) and no table disagrees.
- `common`: one name, found only in `radeon_reg.h` or Mesa. These are registers the earlier chips share, and
  Linux uses them for the R3xx.
- `conflict`: the tables put different names at the offset; all are listed. Behaviour in the code settles some
  of them below.
- `lane`: a byte or halfword access inside the named dword.
- `none`: no public table has the offset.

A grade says the offsets match. It does not say the code uses the register as the name suggests; the section
after the tables reads a set of registers against their bit definitions to check that.

## Access tables

The tables list every offset the access trace resolved. The trace follows each routine's register values from a known base address to every load and store it reaches. Each row stands for a register the code reaches through the
configured base. Rows of the X module count dummy reads (loads into register zero, used to flush a posted
write) as reads.

The last column says how far the register's role is read. `see below` means a section after the tables reads the
register against its bit definitions. `unknown` means no such section exists yet: the access count and the routine
name say where the register is reached, not what it is for. One test settles any `unknown` row. Read
the row's routine in the disassembly, and the further routines the inventory in `generated/inventory/`
lists for the offset. List the stores to the offset, with the constants and conditions that reach them, and compare each
stored mask or value with the public bit names for that offset (the AMD register references indexed in
`references/documents/INDEX.md`, Linux's `radeon_reg.h` and `r300_reg.h`). Then write the role up as an entry under
"Registers read in full"; regenerating the tables turns the cell to `see below`. A role that rests on board wiring or
silicon behaviour the code cannot show stays unknown until a vendor reference for this chip exists, and its entry says
so.

<!-- registers:begin -->
### `fglrx.o`

12 offsets, 56 access sites. Public-name grades: 7 exact, 4 common, 0 conflict, 0 lane, 1 none.

| Offset | Public name | Grade | Access | Sites | Routine | Further routines | Driver role |
|---|---|---|---|---|---|---|---|
| 0x28 | `BIOS_6_SCRATCH` | common | read 4 | 1 | `_r6x_CheckWSBoard` at 0x13aa8 | 0 | see below |
| 0x40 | `GEN_INT_CNTL` | exact | read 4, write 4 | 13 | `_r6x_close_irq` at 0x20e68 | 8 | see below |
| 0x44 | `GEN_INT_STATUS` | exact | read 4, write 4 | 10 | `_r6x_enable_framelock_irq` at 0x20d8c | 4 | see below |
| 0x50 | `CRTC_GEN_CNTL` | exact | read 4, write 4 | 7 | `fglrx_attach` at 0xbdc | 1 | see below |
| 0xe4 | `CONFIG_XSTRAP` | common | read 4 | 1 | `_r6x_CheckWSBoard` at 0x13aa8 | 0 | see below |
| 0x228 | `CRTC_OFFSET_CNTL` | common | read 4, write 4 | 4 | `_r6x_EnableStereo` at 0x13b4c | 0 | unknown |
| 0x294 | none | none | read 4, write 4 | 4 | `_r6x_EnableStereo` at 0x13b4c | 0 | see below |
| 0x3f8 | `CRTC2_GEN_CNTL` | exact | read 4, write 4 | 7 | `fglrx_attach` at 0xbdc | 1 | see below |
| 0x7c0 | `CP_STAT` | exact | read 4 | 1 | `_r6x_resetPM4` at 0x135fc | 0 | see below |
| 0xe40 | `RBBM_STATUS` | exact | read 4 | 5 | `_r6x_resetPM4` at 0x135fc | 0 | see below |
| 0x4018 | `GB_TILE_CONFIG` | exact | write 4 | 2 | `fglrx_attach` at 0xbdc | 0 | see below |
| 0x429c | `GA_SOFT_RESET` | common | write 4 | 1 | `fglrx_attach` at 0xbdc | 0 | see below |

### `fglrx_drv.so`

197 offsets, 1378 access sites. Public-name grades: 30 exact, 145 common, 9 conflict, 2 lane, 11 none.

| Offset | Public name | Grade | Access | Sites | Routine | Further routines | Driver role |
|---|---|---|---|---|---|---|---|
| 0x8 | `CLOCK_CNTL_INDEX` | common | read 4, write 4 | 135 | `QBS_FinishInit` at 0x43f1c0 | 8 | see below |
| 0xb | `CLOCK_CNTL_INDEX` | lane of 0x8 | write 1 | 75 | `QBS_FinishInit` at 0x43f1c0 | 4 | see below |
| 0xc | `CLOCK_CNTL_DATA` | common | read 4, write 4 | 115 | `QBS_FinishInit` at 0x43f1c0 | 9 | see below |
| 0x20 | `BIOS_4_SCRATCH` or `TV_PLL_FINE_CNTL` | conflict | read 4 | 2 | static code at 0x4112c0 | 1 | unknown |
| 0x24 | `BIOS_5_SCRATCH` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | see below |
| 0x28 | `BIOS_6_SCRATCH` | common | read 4, write 4 | 3 | `R200EnterVT` at 0x422cc0 | 1 | see below |
| 0x30 | `BUS_CNTL` or `PCIE_INDEX` | conflict | read 4, write 4 | 3 | static code at 0x4112c0 | 1 | see below |
| 0x40 | `GEN_INT_CNTL` | exact | read 4 | 1 | static code at 0x41bc00 | 0 | see below |
| 0x44 | `GEN_INT_STATUS` | exact | read 4, write 4 | 5 | `R200WaitForVerticalSync` at 0x410e00 | 0 | see below |
| 0x50 | `CRTC_GEN_CNTL` | exact | read 4, write 4 | 45 | `R200GetCRTCResetState` at 0x449540 | 2 | see below |
| 0x54 | `CRTC_EXT_CNTL` | exact | read 4, write 4 | 29 | static code at 0x40eb00 | 4 | unknown |
| 0x58 | `DAC_CNTL` | common | read 4, write 4 | 16 | `FGLSetGammaData` at 0x42fe00 | 5 | see below |
| 0x5c | `CRTC_STATUS` | common | read 4, write 4 | 8 | `FIREGL_ShowOverlay` at 0x43df00 | 1 | see below |
| 0x6c | `GPIO_MONIDB` or `GPIO_CRT2_DDC` | conflict | read 4, write 4 | 2 | static code at 0x4112c0 | 0 | unknown |
| 0x7c | `DAC_CNTL2` | common | read 4, write 4 | 51 | `FGLSetGammaData` at 0x42fe00 | 5 | see below |
| 0x94 | `I2C_CNTL_1` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | see below |
| 0xb0 | `PALETTE_INDEX` | common | read 4, write 4 | 6 | `FGLSetGammaData` at 0x42fe00 | 2 | see below |
| 0xb3 | `PALETTE_INDEX` | lane of 0xb0 | write 1 | 20 | `FGLSetGammaData` at 0x42fe00 | 4 | see below |
| 0xb4 | `PALETTE_DATA` | common | read 4, write 4 | 30 | static code at 0x4195c0 | 1 | unknown |
| 0xb8 | `PALETTE_30_DATA` | common | write 4 | 9 | `FGLSetGammaData` at 0x42fe00 | 2 | see below |
| 0xe0 | `CONFIG_CNTL` | common | read 4 | 3 | `R200LinuxCailInitCail` at 0x43ea80 | 2 | see below |
| 0xf0 | `RBBM_SOFT_RESET` | exact | read 4, write 4 | 6 | `R200EngineReset` at 0x40a5c0 | 1 | see below |
| 0xf8 | `CONFIG_MEMSIZE` | common | read 4 | 2 | static code at 0x4112c0 | 1 | see below |
| 0x148 | `MC_FB_LOCATION` or `MEM_ADDR_CONFIG` | conflict | write 4 | 2 | `R200EngineInit` at 0x40aa40 | 0 | see below |
| 0x150 | `MEM_STR_CNTL` or `MC_STATUS` | conflict | read 4 | 1 | `R200EngineReset` at 0x40a5c0 | 0 | see below |
| 0x158 | `SDRAM_MODE_REG` | common | read 4 | 1 | static code at 0x4112c0 | 0 | see below |
| 0x194 | none | none | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x198 | `GPIOPAD_MASK` | common | read 4, write 4 | 18 | `SGIGLXSwapBarrierInit` at 0x430740 | 2 | see below |
| 0x19c | `GPIOPAD_A` | common | read 4, write 4 | 10 | static code at 0x4112c0 | 1 | unknown |
| 0x1a0 | `GPIOPAD_EN` | common | read 4, write 4 | 16 | `SGIGLXSwapBarrierInit` at 0x430740 | 2 | see below |
| 0x1a4 | `GPIOPAD_Y` | common | read 4 | 11 | static code at 0x4112c0 | 1 | unknown |
| 0x1a8 | `MDGPIO_MASK` | common | read 4, write 4 | 12 | static code at 0x4112c0 | 1 | unknown |
| 0x1ac | `MDGPIO_A` | common | read 4, write 4 | 16 | static code at 0x4112c0 | 1 | unknown |
| 0x1b0 | `MDGPIO_EN` | common | read 4, write 4 | 12 | static code at 0x4112c0 | 1 | unknown |
| 0x200 | `CRTC_H_TOTAL_DISP` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x204 | `CRTC_H_SYNC_STRT_WID` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x208 | `CRTC_V_TOTAL_DISP` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x20c | `CRTC_V_SYNC_STRT_WID` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x214 | `CRTC_CRNT_FRAME` | common | read 4 | 4 | `R6TMDSTransmitLinux` at 0x445480 | 0 | see below |
| 0x218 | `CRTC_GUI_TRIG_VLINE` | common | write 4 | 1 | static code at 0x4195c0 | 0 | see below |
| 0x220 | `CRTC_OFFSET_RIGHT` | common | read 4, write 4 | 4 | `R200AdjustFrame` at 0x422680 | 1 | unknown |
| 0x224 | `CRTC_OFFSET` | common | read 4, write 4 | 6 | `R200AdjustFrame` at 0x422680 | 2 | unknown |
| 0x228 | `CRTC_OFFSET_CNTL` | common | read 4, write 4 | 25 | `QBS_EnableStereo` at 0x43f440 | 7 | unknown |
| 0x22c | `CRTC_PITCH` | common | read 4, write 4 | 4 | `R6TMDSTransmitLinux` at 0x445480 | 1 | unknown |
| 0x230 | `OVR_CLR` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | see below |
| 0x234 | `OVR_WID_LEFT_RIGHT` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | see below |
| 0x238 | `OVR_WID_TOP_BOTTOM` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | see below |
| 0x23c | `DISPLAY_BASE_ADDR` | exact | write 4 | 1 | `R200EngineInit` at 0x40aa40 | 0 | see below |
| 0x250 | `FP_CRTC_H_TOTAL_DISP` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x254 | `FP_CRTC_V_TOTAL_DISP` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x260 | `CUR_OFFSET` | exact | write 4 | 2 | static code at 0x40d200 | 0 | see below |
| 0x264 | `CUR_HORZ_VERT_POSN` | common | write 4 | 1 | static code at 0x40d200 | 0 | see below |
| 0x268 | `CUR_HORZ_VERT_OFF` | common | write 4 | 1 | static code at 0x40d200 | 0 | see below |
| 0x26c | `CUR_CLR0` | common | write 4 | 1 | static code at 0x40d200 | 0 | see below |
| 0x270 | `CUR_CLR1` | common | write 4 | 1 | static code at 0x40d200 | 0 | see below |
| 0x27c | `CRTC_MORE_CNTL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x280 | `DAC_EXT_CNTL` | common | read 4, write 4 | 9 | static code at 0x4112c0 | 0 | unknown |
| 0x284 | `FP_GEN_CNTL` | common | read 4, write 4 | 11 | static code at 0x4112c0 | 2 | unknown |
| 0x288 | `FP2_GEN_CNTL` | common | read 4, write 4 | 28 | `SGIGLXSwapBarrierInit` at 0x430740 | 2 | see below |
| 0x28c | `FP_HORZ_STRETCH` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x290 | `FP_VERT_STRETCH` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x294 | none | none | read 4, write 4 | 3 | `R6TMDSTransmitLinux` at 0x445480 | 0 | see below |
| 0x2a4 | `TMDS_TRANSMITTER_CNTL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x2a8 | `TMDS_PLL_CNTL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x2c4 | `FP_H_SYNC_STRT_WID` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x2c8 | `FP_V_SYNC_STRT_WID` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x2d0 | `LVDS_GEN_CNTL` | common | read 4, write 4 | 25 | static code at 0x40eb00 | 4 | unknown |
| 0x2d4 | `LVDS_PLL_CNTL` | common | read 4 | 1 | static code at 0x41bc00 | 0 | unknown |
| 0x300 | `CRTC2_H_TOTAL_DISP` | common | read 4, write 4 | 3 | static code at 0x41bc00 | 0 | unknown |
| 0x304 | `CRTC2_H_SYNC_STRT_WID` | common | read 4, write 4 | 3 | static code at 0x41bc00 | 0 | unknown |
| 0x308 | `CRTC2_V_TOTAL_DISP` | common | read 4, write 4 | 3 | static code at 0x41bc00 | 0 | unknown |
| 0x30c | `CRTC2_V_SYNC_STRT_WID` | common | read 4, write 4 | 3 | static code at 0x41bc00 | 0 | unknown |
| 0x318 | `CRTC2_GUI_TRIG_VLINE` | common | write 4 | 1 | static code at 0x4195c0 | 0 | see below |
| 0x324 | `CRTC2_OFFSET` | common | read 4, write 4 | 8 | `R200AdjustFrame` at 0x422680 | 2 | unknown |
| 0x328 | `CRTC2_OFFSET_CNTL` | common | read 4, write 4 | 21 | `R200AdjustFrame` at 0x422680 | 4 | unknown |
| 0x32c | `CRTC2_PITCH` | common | read 4, write 4 | 3 | static code at 0x41bc00 | 0 | unknown |
| 0x33c | `CRTC2_DISPLAY_BASE_ADDR` | exact | write 4 | 1 | `R200EngineInit` at 0x40aa40 | 0 | see below |
| 0x350 | none | none | read 4, write 4 | 2 | `R200AdjustFrame` at 0x422680 | 0 | unknown |
| 0x354 | none | none | read 4, write 4 | 2 | `R200AdjustFrame` at 0x422680 | 0 | unknown |
| 0x358 | none | none | read 4, write 4 | 4 | `R200AdjustFrame` at 0x422680 | 1 | unknown |
| 0x360 | `CUR2_OFFSET` | exact | write 4 | 2 | static code at 0x40d200 | 0 | see below |
| 0x364 | `CUR2_HORZ_VERT_POSN` | common | write 4 | 2 | static code at 0x40d200 | 0 | see below |
| 0x368 | `CUR2_HORZ_VERT_OFF` | common | write 4 | 2 | static code at 0x40d200 | 0 | see below |
| 0x36c | `CUR2_CLR0` | common | write 4 | 2 | static code at 0x40d200 | 0 | see below |
| 0x370 | `CUR2_CLR1` | common | write 4 | 2 | static code at 0x40d200 | 0 | see below |
| 0x3c4 | `FP_H2_SYNC_STRT_WID` or `SEQ8_IDX` | conflict | read 4, write 4 | 3 | static code at 0x41bc00 | 0 | unknown |
| 0x3c8 | `DAC_W_INDEX` or `FP_V2_SYNC_STRT_WID` | conflict | read 4, write 4 | 3 | static code at 0x41bc00 | 0 | unknown |
| 0x3f8 | `CRTC2_GEN_CNTL` | exact | read 4, write 4 | 95 | `R6TMDSTransmitLinux` at 0x445480 | 6 | see below |
| 0x400 | `OV0_Y_X_START` | common | write 4 | 2 | `FIREGL_ShowOverlay` at 0x43df00 | 1 | see below |
| 0x404 | `OV0_Y_X_END` | common | write 4 | 4 | `FIREGL_ShowOverlay` at 0x43df00 | 1 | see below |
| 0x3c4 | `SEQ8_IDX` | saved +204 written back | CRTC register reload | VGA sequencer index put back | at 0x41bde0 | Inferred |
| 0x3c8 | `DAC_W_INDEX` | saved +220 written back | CRTC register reload, palette | VGA DAC write index put back | at 0x41bdec | Inferred |
| 0x410 | `OV0_REG_LOAD_CNTL` | common | read 4, write 4 | 6 | static code at 0x437c3c | 0 | unknown |
| 0x420 | `OV0_SCALE_CNTL` | exact | read 4, write 4 | 12 | `FIREGL_HideOverlay` at 0x43db80 | 2 | see below |
| 0x424 | `OV0_V_INC` | common | write 4 | 2 | `FIREGL_ShowOverlay` at 0x43df00 | 1 | see below |
| 0x428 | `OV0_P1_V_ACCUM_INIT` | common | read 4, write 4 | 3 | `FIREGL_ShowOverlay` at 0x43df00 | 1 | unknown |
| 0x42c | `OV0_P23_V_ACCUM_INIT` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | unknown |
| 0x430 | `OV0_P1_BLANK_LINES_AT_TOP` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | see below |
| 0x434 | `OV0_P23_BLANK_LINES_AT_TOP` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | see below |
| 0x43c | `OV0_BASE_ADDR` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | unknown |
| 0x440 | `OV0_VID_BUF0_BASE_ADRS` | common | write 4 | 2 | `FIREGL_ShowOverlay` at 0x43df00 | 1 | unknown |
| 0x444 | `OV0_VID_BUF1_BASE_ADRS` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | see below |
| 0x448 | `OV0_VID_BUF2_BASE_ADRS` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | see below |
| 0x460 | `OV0_VID_BUF_PITCH0_VALUE` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | unknown |
| 0x470 | `OV0_AUTO_FLIP_CNTL` | common | read 4, write 4 | 4 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | see below |
| 0x474 | `OV0_DEINTERLACE_PATTERN` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | see below |
| 0x480 | `OV0_H_INC` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | unknown |
| 0x484 | `OV0_STEP_BY` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | unknown |
| 0x488 | `OV0_P1_H_ACCUM_INIT` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | unknown |
| 0x48c | `OV0_P23_H_ACCUM_INIT` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | unknown |
| 0x494 | `OV0_P1_X_START_END` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | unknown |
| 0x498 | `OV0_P2_X_START_END` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | unknown |
| 0x49c | `OV0_P3_X_START_END` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | unknown |
| 0x4a0 | `OV0_FILTER_CNTL` | common | read 4, write 4 | 2 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | see below |
| 0x4e4 | `OV0_VIDEO_KEY_CLR_LOW` | common | write 4 | 2 | static code at 0x43d100 | 0 | unknown |
| 0x4e8 | `OV0_VIDEO_KEY_CLR_HIGH` | common | write 4 | 2 | static code at 0x43d100 | 0 | unknown |
| 0x4f4 | `OV0_KEY_CNTL` | common | read 4, write 4 | 12 | static code at 0x43d100 | 0 | unknown |
| 0x4f8 | `OV0_TEST` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | see below |
| 0x540 | `SUBPIC_CNTL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x600 | `OV1_Y_X_START` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | unknown |
| 0x604 | `OV1_Y_X_END` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | unknown |
| 0x740 | `CP_CSQ_CNTL` or `CRC_CMDFIFO_ADDR` | conflict | read 4, write 4 | 2 | `R200EngineReset` at 0x40a5c0 | 0 | unknown |
| 0x800 | `TV_MASTER_CNTL` | common | read 4, write 4 | 41 | `RestoreTimingCode` at 0x4401c0 | 7 | unknown |
| 0x804 | `TV_RGB_CNTL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x80c | `TV_HTOTAL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x810 | `TV_HDISP` | common | read 4, write 4 | 3 | static code at 0x41bc00 | 0 | unknown |
| 0x818 | `TV_HSTART` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x820 | `TV_VTOTAL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x824 | `TV_VDISP` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x82c | `TV_FTOTAL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x834 | `TV_FRESTART` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x838 | `TV_HRESTART` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x83c | `TV_VRESTART` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x840 | `TV_HOST_READ_DATA` | common | read 4 | 1 | static code at 0x43f4c0 | 0 | unknown |
| 0x844 | `TV_HOST_WRITE_DATA` | common | write 4 | 1 | static code at 0x43f4c0 | 0 | unknown |
| 0x848 | `TV_HOST_RD_WT_CNTL` | common | read 4, write 4 | 12 | `Set_MV_Mode` at 0x4441c0 | 1 | unknown |
| 0x84c | `TV_VSCALER_CNTL1` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x850 | `TV_TIMING_CNTL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x854 | `TV_VSCALER_CNTL2` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x858 | `TV_Y_FALL_CNTL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x85c | `TV_Y_RISE_CNTL` | common | read 4, write 4 | 4 | `Set_MV_Mode` at 0x4441c0 | 1 | unknown |
| 0x860 | `TV_Y_SAW_TOOTH_CNTL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x870 | `TV_MODULATOR_CNTL1` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x874 | `TV_MODULATOR_CNTL2` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x878 | none | none | write 4 | 1 | `Set_MV_Mode` at 0x4441c0 | 0 | unknown |
| 0x87c | none | none | write 4 | 1 | `Set_MV_Mode` at 0x4441c0 | 0 | unknown |
| 0x880 | none | none | write 4 | 1 | `Set_MV_Mode` at 0x4441c0 | 0 | unknown |
| 0x884 | none | none | write 4 | 1 | `Set_MV_Mode` at 0x4441c0 | 0 | unknown |
| 0x888 | `TV_PRE_DAC_MUX_CNTL` | common | read 4, write 4 | 9 | static code at 0x4112c0 | 1 | unknown |
| 0x88c | `TV_DAC_CNTL` | common | read 4, write 4 | 51 | static code at 0x410ec0 | 3 | unknown |
| 0x8ac | `TV_UV_ADR` | common | read 4, write 4 | 17 | `RestoreTimingCode` at 0x4401c0 | 3 | unknown |
| 0x950 | `CAP0_TRIG_CNTL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0x9c0 | `CAP1_TRIG_CNTL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0xb00 | `SURFACE_CNTL` | common | read 4, write 4 | 12 | `R200ScreenInit` at 0x41a700 | 3 | unknown |
| 0xc40 | `VIPH_CONTROL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0xd14 | `DISP_HW_DEBUG` | common | read 4, write 4 | 4 | static code at 0x4112c0 | 1 | unknown |
| 0xd20 | `OV0_LIN_TRANS_A` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | see below |
| 0xd24 | `OV0_LIN_TRANS_B` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | see below |
| 0xd28 | `OV0_LIN_TRANS_C` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | see below |
| 0xd2c | `OV0_LIN_TRANS_D` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | see below |
| 0xd30 | `OV0_LIN_TRANS_E` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | see below |
| 0xd34 | `OV0_LIN_TRANS_F` | common | write 4 | 1 | `FIREGL_ShowOverlay` at 0x43df00 | 0 | see below |
| 0xd60 | `DISP_MERGE_CNTL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0xd64 | `DISP_OUTPUT_CNTL` | common | read 4, write 4 | 9 | static code at 0x4112c0 | 1 | unknown |
| 0xd68 | `DISP2_MERGE_CNTL` | common | read 4, write 4 | 2 | static code at 0x41bc00 | 0 | unknown |
| 0xd6c | `DISP_TV_OUT_CNTL` | common | read 4, write 4 | 4 | static code at 0x41bc00 | 0 | unknown |
| 0xe40 | `RBBM_STATUS` | exact | read 4 | 22 | `R200EngineReset` at 0x40a5c0 | 6 | see below |
| 0xf08 | `REVISION_ID` | common | read 4 | 1 | static code at 0x4112c0 | 0 | unknown |
| 0x1404 | `DST_OFFSET` | common | write 4 | 1 | static code at 0x40ac40 | 0 | see below |
| 0x1408 | `DST_PITCH` | common | write 4 | 1 | static code at 0x40ac40 | 0 | see below |
| 0x1434 | `SRC_Y_X` | exact | write 4 | 1 | static code at 0x40ac40 | 0 | see below |
| 0x1438 | `DST_Y_X` | exact | write 4 | 3 | static code at 0x40ac40 | 0 | see below |
| 0x143c | `DST_HEIGHT_WIDTH` | exact | write 4 | 1 | static code at 0x40ac40 | 0 | see below |
| 0x146c | `DP_GUI_MASTER_CNTL` | exact | write 4 | 5 | `R200EngineRestore` at 0x40a780 | 1 | see below |
| 0x1478 | `DP_BRUSH_BKGD_CLR` | exact | write 4 | 1 | `R200EngineRestore` at 0x40a780 | 0 | see below |
| 0x147c | `DP_BRUSH_FRGD_CLR` | exact | write 4 | 3 | `R200EngineRestore` at 0x40a780 | 1 | see below |
| 0x1598 | `DST_WIDTH_HEIGHT` | exact | write 4 | 2 | static code at 0x40ac40 | 0 | see below |
| 0x15ac | `SRC_OFFSET` | common | write 4 | 1 | static code at 0x40ac40 | 0 | see below |
| 0x15b0 | `SRC_PITCH` | common | write 4 | 1 | static code at 0x40ac40 | 0 | see below |
| 0x15c0 | `CLR_CMP_CNTL` | exact | write 4 | 2 | static code at 0x40ac40 | 0 | see below |
| 0x15c4 | `CLR_CMP_CLR_SRC` | exact | write 4 | 2 | static code at 0x40ac40 | 0 | see below |
| 0x15cc | `CLR_CMP_MASK` | exact | write 4 | 2 | static code at 0x40ac40 | 0 | see below |
| 0x15d8 | `DP_SRC_FRGD_CLR` | exact | write 4 | 1 | `R200EngineRestore` at 0x40a780 | 0 | see below |
| 0x15dc | `DP_SRC_BKGD_CLR` | exact | write 4 | 1 | `R200EngineRestore` at 0x40a780 | 0 | see below |
| 0x1600 | `DST_LINE_START` | exact | write 4 | 1 | `R200EngineRestore` at 0x40a780 | 0 | see below |
| 0x1604 | `DST_LINE_END` | exact | write 4 | 1 | `R200EngineRestore` at 0x40a780 | 0 | see below |
| 0x16c0 | `DP_CNTL` | exact | write 4 | 5 | static code at 0x40ac40 | 0 | unknown |
| 0x16c4 | `DP_DATATYPE` | common | read 4, write 4 | 4 | `R200EngineRestore` at 0x40a780 | 1 | see below |
| 0x16cc | `DP_WRITE_MASK` | exact | write 4 | 5 | `R200EngineRestore` at 0x40a780 | 1 | see below |
| 0x16e0 | `DEFAULT_OFFSET` | common | read 4, write 4 | 7 | `R200ScreenInit` at 0x41a700 | 2 | unknown |
| 0x16e8 | `DEFAULT_SC_BOTTOM_RIGHT` | exact | write 4 | 1 | `R200EngineRestore` at 0x40a780 | 0 | see below |
| 0x1700 | none | none | write 4 | 1 | static code at 0x40ac40 | 0 | unknown |
| 0x1704 | `FLUSH_1` | common | write 4 | 1 | static code at 0x40ac40 | 0 | unknown |
| 0x1724 | `CACHE_CNTL` | common | write 4 | 1 | `FGLInitCP` at 0x42c4c0 | 0 | see below |
| 0x1c3c | `RB3D_CNTL` | common | write 4 | 1 | `R200EngineInit` at 0x40aa40 | 0 | unknown |
| 0x20 | `TV_PLL_FINE_CNTL` | read | saved with TV state | TV clock fine adjust | at 0x41d7fc | Inferred |
| 0x840 | `TV_HOST_READ_DATA` | read | encoder RAM read | returns one encoder RAM word | at 0x4400a8 | Inferred |
| 0xf08 | `REVISION_ID` | read | pre-init configuration | chip revision number | at 0x414e50 | Inferred |
| 0x2140 | `VAP_CNTL_STATUS` or `SE_CNTL_STATUS` | conflict | write 4 | 1 | `FGLInitCP` at 0x42c4c0 | 0 | see below |
| 0x26ac | none | none | read 4, write 4 | 2 | `FGLInitCP` at 0x42c4c0 | 0 | unknown |
| 0x3428 | `RB2D_DSTCACHE_MODE` | common | write 4 | 1 | `R200EngineRestore` at 0x40a780 | 0 | see below |
| 0x342c | `RB2D_DSTCACHE_CTLSTAT` | exact | read 4, write 4 | 4 | `R200EngineFlush` at 0x40a540 | 0 | see below |

### Offsets with no public name

| Offset | Binary | Access | Routine | Further routines |
|---|---|---|---|---|
| 0x194 | `fglrx_drv.so` | read 4, write 4 | ('static code at 0x41bc00', 0) |
| 0x294 | `fglrx.o` | read 4, write 4 | ('`_r6x_EnableStereo` at 0x13b4c', 0) |
| 0x294 | `fglrx_drv.so` | read 4, write 4 | ('`R6TMDSTransmitLinux` at 0x445480', 0) |
| 0x350 | `fglrx_drv.so` | read 4, write 4 | ('`R200AdjustFrame` at 0x422680', 0) |
| 0x354 | `fglrx_drv.so` | read 4, write 4 | ('`R200AdjustFrame` at 0x422680', 0) |
| 0x358 | `fglrx_drv.so` | read 4, write 4 | ('`R200AdjustFrame` at 0x422680', 1) |
| 0x878 | `fglrx_drv.so` | write 4 | ('`Set_MV_Mode` at 0x4441c0', 0) |
| 0x87c | `fglrx_drv.so` | write 4 | ('`Set_MV_Mode` at 0x4441c0', 0) |
| 0x880 | `fglrx_drv.so` | write 4 | ('`Set_MV_Mode` at 0x4441c0', 0) |
| 0x884 | `fglrx_drv.so` | write 4 | ('`Set_MV_Mode` at 0x4441c0', 0) |
| 0x1700 | `fglrx_drv.so` | write 4 | ('static code at 0x40ac40', 0) |
| 0x26ac | `fglrx_drv.so` | read 4, write 4 | ('`FGLInitCP` at 0x42c4c0', 0) |

<!-- registers:end -->

The offsets in the "no public name" table above are not in [generated/c/display.h](../../generated/c/display.h) except 0x294,
because the header lists only what it can ground to a name or a field layout. The access at each site is established
(the entries below cite the stores and loads). The grade of the reading, offset by offset:

| Offset | Grade of the role | Why |
|---|---|---|
| 0x194 | inferred | neighbouring pad registers and two save and restore sites; the name is a later part's |
| 0x294 | inferred | bits 13:12 switch together with stereo; carried in the header as `unnamed_0294` |
| 0x350, 0x358 | inferred | public tile-origin names (`common`), same value shape as the public driver writes |
| 0x354 | inferred | right-eye counterpart of 0x350 by pairing and by the stereo guard; no public name |
| 0x878, 0x87c, 0x880, 0x884 | inferred (block and per-standard values) | in the unnamed gap of the TV-encoder block (0x840 to 0x88c); no AMD guide or public header names the four; the stored constants follow the TV standard number |
| 0x1700 | inferred (neighbourhood) | unnamed flush-style slot before `FLUSH_1` (0x1704); written 0 beside `FLUSH_1` in `__R300BltData` and in a 2D-engine packet of `fglrx_dri.so`; no source names it |
| 0x26ac | no dependency for these boards | only chip codes 8, 47 and 49 run the write, not the codes 44, 45 and 52 of the R300 and R350; no source names it |

## Registers read in full

Each entry below was read against the bodies of the routines it cites and against the bit definitions in the
public headers it names. The entries for `fglrx.o` come first, then those for `fglrx_drv.so`, each in offset order.

- **0x28** in `fglrx.o`: a read of the scratch register the public headers call `BIOS_6_SCRATCH` (common).
  `_r6x_CheckWSBoard` at 0x13aa8 tests bit 13 of it, only when the board record's identifier at +28 equals
  0x85000004 or 0x8820ffff, and then sets flag 0x10 in the board record at +16. The public headers define no
  bit 13 for this register. Inferred.
- **0x40** in `fglrx.o`: the public `GEN_INT_CNTL` (exact). `fglrx_attach` at 0xbdc stores zero to it after
  programming the tile configuration, `fglrx_intr` at 0x964 clears bits 2 and 6 with the mask 0xffffffbb on the
  path taken when board record +792 or the board table slot is zero, and `_r6x_enable_vsync_irq` at 0x20cb0 ORs a word from the global `irq_table` (`.data` at 0x9b8, 624 bytes, 26 entries of 24 bytes, three words each) into it: the third word of entry 0, which is 1, so it sets bit 0. Bits 2 and 6 are the vertical-sync enables of the first and second CRTC in `r100d.h`, and bit 0 is `CRTC_VBLANK`; Linux's R300 code path uses the same layout (its R300 interrupt-set routine is the R100 one, which sets `CRTC_VBLANK` and `CRTC2_VBLANK`, bits 0 and 9, for a vertical-blank interrupt). AMD's R3xx 3D reference and R5xx acceleration guide do not list this register, and the M56 reference lists a `GEN_INT_CNTL` only in the video-input block at 0x100, without these display bits, so the names rest on the Linux and X.Org headers. Established for the offsets and bits read; the bit names are the public ones.
- **0x44** in `fglrx.o`: the public `GEN_INT_STATUS` (exact). `fglrx_intr` at 0x964 reads it, tests bit 2 (the
  first CRTC's vertical-sync status in `r100d.h`) and acknowledges by writing 4. `_r6x_service_irq_vsync_handler`
  at 0x20b08 reads it, ANDs the value with the first word of `irq_table` entry 0 (1) and, when that is nonzero, writes the
  value ORed with the entry's second word (1) back, so it tests and acknowledges bit 0 only (`CRTC_VBLANK_STAT` and its acknowledge in `r100d.h`). Established.
- **0x50** in `fglrx.o`: the public `CRTC_GEN_CNTL` (exact). `fglrx_attach` at 0xbdc reads it, ANDs it with
  0xfdfeffff and writes it back, which clears bit 25 (the CRTC enable) and bit 16 (the cursor enable) in `r100d.h`.
  `firegl_sync_dacs` at 0x1f5e8 reads and writes it too, with a mask that is not read. Established for
  `fglrx_attach`.
- **0xe4** in `fglrx.o`: a read of the public `CONFIG_XSTRAP` (common). `_r6x_CheckWSBoard` at 0x13aa8 tests bit 27
  of it and sets flag 0x10 in the board record at +16 when it is set. Established. The M56 Register Reference Guide (RRG-216M56-03oOEM, a later part) lists `CONFIG_XSTRAP` at VIPDEC 0xe4 (page 2-144) with fields only in bits 9:1; it defines no bit 27, so it neither confirms nor contradicts the test.
- **0x294** in `fglrx.o`: no public table has it. `_r6x_EnableStereo` at 0x13b4c sets bits 13 and 12 (0x3000)
  with a read-modify-write when its second argument is nonzero and board record flag 0x20 at +16 is set, clears
  them with the mask 0xffffcfff when the argument is zero, and issues a `sync` after each store. Established. The register's name is open.
- **0x3f8** in `fglrx.o`: the public `CRTC2_GEN_CNTL` (exact). `fglrx_attach` at 0xbdc applies the same 0xfdfeffff
  mask to it as to the first CRTC's register, clearing bit 25 (the second CRTC enable) and bit 16 (its cursor
  enable) in `r100d.h`; `firegl_sync_dacs` at 0x1f5e8 also reads and writes it. Established for `fglrx_attach`.
- **0x7c0** in `fglrx.o`: the public `CP_STAT` (exact). `_r6x_resetPM4` at 0x135fc re-reads it until bit 30
  clears (`CMDSTRM_BUSY` in `r300d.h`) before it touches the engine. Established.
- **0xe40** in `fglrx.o`: the public `RBBM_STATUS` (exact). `_r6x_resetPM4` at 0x135fc reads it five times and
  tests bit 31 (`GUI_ACTIVE` in `r300d.h`) after the command stream drains. All five reads use the same mask,
  0x80000000 (`lui a1,0x8000`, set at 0x136f4): the first read at 0x136f0 leaves the wait when the bit is clear,
  and the four reads at 0x13704, 0x13714, 0x13724 and 0x13734 are one loop unrolled four times, which repeats
  while the bit is set. No other bit of the register is tested in this routine. `__fglQSQuietDown` (0x11734,
  the callee at 0x136b8) tests the same bit. Established; the name of bit 31 is the public one, the mask is read
  from the code.
- **0x4018** in `fglrx.o`: the public `GB_TILE_CONFIG` (exact). `fglrx_attach` at 0xbdc stores 23 (0x17) to it
  twice, before and after another store; in `r300_reg.h` that value is the enable bit, the R300 pipe count
  (3 << 1) and the 16-pixel tile size (1 << 4). Established. AMD's R3xx 3D register reference (page 30) agrees: ENABLE is bit 0, PIPE_COUNT bits 3:1 (3 is R300, 0 is RV350) and TILE_SIZE bits 5:4 (1 is 16 pixels).
- **0x429c** in `fglrx.o`: the Mesa name `GA_SOFT_RESET` (common). `fglrx_attach` at 0xbdc stores the value 1024,
  set earlier at 0x13f4, to it between its two stores to 0x4018; Mesa's comment says the register holds the number
  of cycles to assert reset and also asserts the RB3D soft reset, and AMD's R3xx 3D register reference gives the same field (`SOFT_RESET_COUNT`, bits 15:0, default 256 cycles) and AMD's R5xx acceleration guide (a later chip) says a reset of the 3D pipe is a write of 0x200 or higher to `GA_SOFT_RESET`, so 0x400 is above that figure; the R3xx reference gives only the field and its default. Inferred from the Mesa comment and the two references.
- **0x8** in `fglrx_drv.so`: the public `CLOCK_CNTL_INDEX` (common), the PLL index register. `R200INPLL` at
  0x410dc0 stores the index masked with 0x3f to it; `vRC6PllWriteUlong` at 0x42e980 writes the index with bit 7
  (`PLL_WR_EN` in `radeon_reg.h`) set, performs the data update, then clears bit 7 and the index bits again.
  Established.
- **0xb** in `fglrx_drv.so`: byte 3 of the dword at 0x8, the lane `R200INPLL` at 0x410dc0 stores the six-bit PLL
  index to with `sb`. The store is one byte at +11 where the other helpers
  write the whole word. Established.
- **0xc** in `fglrx_drv.so`: the public `CLOCK_CNTL_DATA` (common), the PLL data register. `R200INPLL` at
  0x410dc0 reads it as a word after storing the index, and `vRC6PllWriteUlong` at 0x42e980 read-modify-writes it
  with an AND mask and an OR value. Established.
- **0x44** in `fglrx_drv.so`: `R200WaitForVerticalSync` at 0x410e00 writes 0x04 or 0x40 to it (bits 2 and 6, the
  vertical-sync status of the first or second CRTC, chosen by its second argument) and then polls the same bit up
  to 2000000 times (0x1e8480). Established.
- **0xe40** in `fglrx_drv.so`: `R200WaitForFifoFunction` at 0x40a300 masks it with 0x7f
  (`CMDFIFO_AVAIL` in `r300d.h`) and loops up to 2000000 times until the count reaches the requested number of
  entries; `R200WaitForIdle` at 0x40a3c0 loops up to 2000000 times until bit 31 (`GUI_ACTIVE`) clears.
  Established.

- **0x24** in `fglrx_drv.so`: the scratch word the public tables call `BIOS_5_SCRATCH` (common).
  The static code at 0x41bc00 stores the word at +2960 of its argument record into it, at the store at 0x41bf74 inside `R200ScreenInit`. The save path reads it back at 0x41d4a0 and writes it to +2960 of the record in a1 in the delay slot of the return at 0x41d4a4, so the two sites save and restore the word.
  Inferred.
- **0x94** in `fglrx_drv.so`: the I2C control word the public tables call `I2C_CNTL_1` (common).
  It is one of three registers restored together in `R200ScreenInit`.
  The words at +24, +28 and +32 of the argument record go to the registers at 0x540, 0xc40 and 0x94.
  The stores are at 0x41bc44, 0x41bc4c and 0x41bc54.
  The save path at 0x41d2e8 to 0x41d2fc copies the same three registers into the same offsets of the record, the reverse direction.
  Inferred. The M56 Register Reference Guide (RRG-216M56-03oOEM, a later part) lists `I2C_CNTL_1` at VIPDEC 0x94 (page 2-118: data and address byte counts, delay, enable at bit 17, time limit); the word is moved whole, so no field is tested. Agrees; the layout is that part's.
- **0x158** in `fglrx_drv.so`: the SDRAM mode word, named `SDRAM_MODE_REG` in the public tables (common).
  The static code at 0x4112c0 loads it at 0x414f0c and stores it unchanged to +60 of the record in s0 at 0x414f10.
  The copy has no mask or shift.
  Inferred.
- **0xf8** in `fglrx_drv.so`: the memory-size word named `CONFIG_MEMSIZE` in the public tables (common).
  The static code at 0x4112c0 loads it at 0x414f00, shifts it right by 10 bits and stores the result at +804 of the record in s1 (0x414f08).
  A second read at 0x42eba8 keeps the high half (shift right by 16) and stores it as a halfword at 20(sp).
  Inferred. The M56 Register Reference Guide (RRG-216M56-03oOEM, a later part) lists `CONFIG_MEMSIZE` at HIDEC 0xf8 (page 2-59) as a 32-bit size with bits 19:0 hardwired to zero, a scratch the BIOS leaves for the driver; the shift by 10 fits a byte count.
- **0x148** in `fglrx_drv.so`: the frame-buffer location word, named `MC_FB_LOCATION` by the public tables, with `MEM_ADDR_CONFIG` at the same offset in the other table (conflict).
  `R200EngineInit` writes it at 0x40ab88 with 0xffff0000 (the value of `lui` 0xffff), and again at 0x40abec with a word built from a doubleword by an and and an or.
  Inferred.
- **0xe0** in `fglrx_drv.so`: the configuration word named `CONFIG_CNTL` in the public tables (common).
  Three sites read bits 19:16 of it (mask 0xf0000 or shift right by 16, then and 0xf): the static code at 0x4112c0 (0x414e74), `R200ScreenInit` (0x41aff8, stored as a byte at +8144 of s1 at 0x41b00c) and `R200LinuxCailInitCail` (0x43eb94, where the four-bit value is incremented by one at 0x43ebac).
  Inferred. The M56 Register Reference Guide (RRG-216M56-03oOEM, a later part) lists `CONFIG_CNTL` at HIDEC 0xe0 (page 2-59) but marks bits 19:16 reserved, so it gives no meaning to the four-bit value read here.
- **0x214** in `fglrx_drv.so`: the current frame counter, `CRTC_CRNT_FRAME` in the public tables (common).
  `R6TMDSTransmitLinux` reads it four times.
  They run from 0x445548 to 0x44563c, in code order.
  Each read is ANDed with the mask in s0, and the code loops until the masked value passes a target held in s2, 3 above the first read.
  The loop counts start at 2000 (0x445538) and 1000 (0x445640).
  Inferred.
- **0x218** in `fglrx_drv.so`: `CRTC_GUI_TRIG_VLINE` in the public tables (common), a trigger line for the first CRTC. The store at 0x41a6b0 in `R200PreInit` writes a word whose low half is the value in a4 and whose high half is a4 plus one.
  The store is in the delay slot of the branch at 0x41a6ac, so it runs whether or not that branch is taken.
  Inferred.
- **0x318** in `fglrx_drv.so`: the second CRTC's trigger line, `CRTC2_GUI_TRIG_VLINE` in the public tables (common).
  The store at 0x41a6c8 writes the same packed word (a4 in the low half, a4 plus one in the high half) and sits in the delay slot of the return at 0x41a6c4.
  Inferred.
- **0x23c** in `fglrx_drv.so`: the display base address, `DISPLAY_BASE_ADDR` (exact).
  `R200EngineInit` loads the doubleword at +32 of s0 at 0x40ab94 and stores its low word to the register at 0x40ab98.
  Inferred.
- **0x33c** in `fglrx_drv.so`: the second CRTC's display base address, `CRTC2_DISPLAY_BASE_ADDR` (exact).
  `R200EngineInit` loads the doubleword at +32 of s0 into a3 at 0x40aba4 and stores its low word at 0x40aba8.
  Inferred.
- **0x260** in `fglrx_drv.so`: the hardware cursor image offset, `CUR_OFFSET` (exact).
  `R200AccelInit` stores a sum at 0x40d664, built from a6 and the word at +6400 of s0 (loaded at 0x40d658), and a second sum at 0x40d884 on the other path.
  Inferred.
- **0x264** in `fglrx_drv.so`: the cursor position word, `CUR_HORZ_VERT_POSN` (common).
  The store at 0x40d64c writes a word whose high half is s7 shifted left by 16 and whose low half is a5.
  The register s1 is zero on that path.
  Inferred.
- **0x268** in `fglrx_drv.so`: the cursor offset word, `CUR_HORZ_VERT_OFF` (common).
  The store at 0x40d630 writes the value in a0 in the delay slot of the branch at 0x40d62c, so the write happens on both paths through that branch.
  Inferred.
- **0x26c** in `fglrx_drv.so`: cursor colour 0, `CUR_CLR0` (common).
  The store at 0x40d238 writes the value in a1 with the base register a4.
  Inferred.
- **0x270** in `fglrx_drv.so`: cursor colour 1, `CUR_CLR1` (common).
  The store at 0x40d240 writes the value in a2 with the base register a4.
  Inferred.
- **0x360** in `fglrx_drv.so`: the second cursor's image offset, `CUR2_OFFSET` (exact).
  `R200AccelInit` stores a1 at 0x40d488 and t0 at 0x40d52c.
  Both stores use the base register s2.
  Inferred.
- **0x364** in `fglrx_drv.so`: the second cursor's position word, `CUR2_HORZ_VERT_POSN` (common).
  `R200AccelInit` stores a3 at 0x40d474 and t3 at 0x40d50c.
  Both stores use the base register s2.
  Inferred.
- **0x368** in `fglrx_drv.so`: the second cursor's offset word, `CUR2_HORZ_VERT_OFF` (common).
  `R200AccelInit` stores a0 at 0x40d458 and a7 at 0x40d4d4.
  Both stores use the base register s2.
  The word at 0x40d458 is built at 0x40d440 to 0x40d450 as the first value shifted left 16, ORed with the second and
  with 0x80000000. Each value is first limited to one less than a limit read from words +8 and +12 of the record in s3
  (0x40d414 to 0x40d438). Two clamped values and a set top bit fit an offset pair; the meaning of bit 31 is not
  checked against a public source here.
  Inferred.
- **0x36c** in `fglrx_drv.so`: the second cursor's colour 0, `CUR2_CLR0` (common).
  Two stores, at 0x40d210 and 0x40d224, write a1.
  The base register is a4.
  Inferred.
- **0x370** in `fglrx_drv.so`: the second cursor's colour 1, `CUR2_CLR1` (common).
  Two stores, at 0x40d214 and 0x40d22c, write a2.
  The base register is a4.
  Inferred.
- **0x1404** in `fglrx_drv.so`: the destination offset of the 2D engine, `DST_OFFSET` (common).
  `R200EngineInit` loads the doubleword at +32 of s0 at 0x40b290 and stores its low word at 0x40b294.
  Inferred.
- **0x1408** in `fglrx_drv.so`: the destination pitch, `DST_PITCH` (common).
  `R200EngineInit` shifts a value right by three at 0x40b2a4, multiplies it by ra (0x40b2a8), and stores the low word of the product at 0x40b2b0.
  Inferred.
- **0x1434** in `fglrx_drv.so`: the source origin, `SRC_Y_X` (exact).
  `R200EngineInit` stores a2 to it at 0x40b3f4, with the base register s7.
  Inferred.
- **0x1438** in `fglrx_drv.so`: the destination origin, `DST_Y_X` (exact).
  Three stores in `R200EngineInit` write it.
  The store at 0x40ae0c writes an OR of a1 and t0.
  The one at 0x40ae7c writes an OR of a4 and a5.
  The store at 0x40b3f8 writes a1.
  Inferred.
- **0x143c** in `fglrx_drv.so`: the destination height and width, `DST_HEIGHT_WIDTH` (exact).
  `R200EngineInit` stores a0 to it at 0x40b3fc, with the base register s7.
  Inferred.
- **0x1598** in `fglrx_drv.so`: the destination width and height in the other encoding, `DST_WIDTH_HEIGHT` (exact).
  `R200EngineInit` stores v0 at 0x40ae14, an OR of a4 and v0.
  It stores a1 at 0x40ae80.
  Inferred.
- **0x15ac** in `fglrx_drv.so`: the source offset, `SRC_OFFSET` (common).
  `R200EngineInit` loads the doubleword at +32 of s0 into a6 at 0x40b26c and stores its low word to the register at 0x40b270.
  Inferred.
- **0x15b0** in `fglrx_drv.so`: the source pitch, `SRC_PITCH` (common).
  `R200EngineInit` shifts a5 right by three at 0x40b27c, multiplies it by a4 at 0x40b280, and stores the low word of the product at 0x40b288.
  Inferred.
- **0x15c0** in `fglrx_drv.so`: the colour compare control, `CLR_CMP_CNTL` (exact).
  `R200EngineInit` writes the constant 0x1000004 (the `lui` of 0x100 and `ori` of 4) at 0x40b198 and again at 0x40b2f8.
  Inferred.
- **0x15c4** in `fglrx_drv.so`: the colour compare source colour, `CLR_CMP_CLR_SRC` (exact).
  `R200EngineInit` stores s2 to it at 0x40b17c and again at 0x40b2e4, with the base register s1.
  Inferred.
- **0x15cc** in `fglrx_drv.so`: the colour compare mask, `CLR_CMP_MASK` (exact).
  `R200EngineInit` stores a5 at 0x40b18c and s7 at 0x40b2e8.
  Both stores use the base register s1.
  Inferred.
- **0x1478** in `fglrx_drv.so`: the brush background colour, `DP_BRUSH_BKGD_CLR` (exact).
  `R200EngineRestore` writes zero to it at 0x40a890.
  Inferred.
- **0x147c** in `fglrx_drv.so`: the brush foreground colour, `DP_BRUSH_FRGD_CLR` (exact).
  `R200EngineRestore` writes all-ones (the `li` of -1 at 0x40a888) at 0x40a88c.
  `R200EngineInit` also writes s8 to it at 0x40acf0.
  The same write repeats at 0x40ad74.
  Inferred.
- **0x15d8** in `fglrx_drv.so`: the source foreground colour, `DP_SRC_FRGD_CLR` (exact).
  `R200EngineRestore` writes the all-ones value (t1 from the `li` at 0x40a888) at 0x40a894.
  Inferred.
- **0x15dc** in `fglrx_drv.so`: the source background colour, `DP_SRC_BKGD_CLR` (exact).
  `R200EngineRestore` writes zero to it at 0x40a898.
  Inferred.
- **0x1600** in `fglrx_drv.so`: the line start point, `DST_LINE_START` (exact).
  `R200EngineRestore` writes zero to it at 0x40a880.
  Inferred.
- **0x1604** in `fglrx_drv.so`: the line end point, `DST_LINE_END` (exact).
  `R200EngineRestore` writes zero to it at 0x40a884.
  Inferred.
- **0x16e8** in `fglrx_drv.so`: the default scissor corner, `DEFAULT_SC_BOTTOM_RIGHT` (exact).
  `R200EngineRestore` stores a3 at 0x40a844.
  The word in a3 has two 16-bit fields, both set to 0x1fff, from a `lui` and `ori` pair that forms 0x1fff1fff.
  Inferred.
- **0x1724** in `fglrx_drv.so`: the cache control word, `CACHE_CNTL` (common).
  `FGLInitCP` stores the value 3 (the `li` at 0x42c660) to it at 0x42c664, with the base register s2.
  Inferred.
- **0x7c** in `fglrx_drv.so`: the public `DAC_CNTL2` (common). `FGLSetGammaData` at 0x42fe00 sets bit 5 of the
  word at +124 of the aperture on one path (`ori` with 0x20 at 0x4302cc, store at 0x4302d4) and clears it on the
  common tail with the mask 0xffffffdf (`li` -33 at 0x43045c), storing the result at 0x430494. `radeon_reg.h` names
  bit 5 `RADEON_DAC2_PALETTE_ACC_CTL`. The routine at 0x4195c0 also ORs 0x20 into the word at 0x419630 and 0x4196f0.
  Inferred.
- **0xf0** in `fglrx_drv.so`: the public `RBBM_SOFT_RESET` (exact). `R200EngineReset` at 0x40a5c0 writes 121
  (0x79) to it at 0x40a66c, reads it back, writes zero at 0x40a674 and reads it again. In `r300d.h` the value 0x79
  is bits 0, 3, 4, 5 and 6: the CP, RE, PP, E2 and RB soft resets. After the pulse the routine polls the word at
  0xe40 (`RBBM_STATUS`) until bit 31 clears, with no counter. Around that pulse the routine also selects PLL
  register 0x0d through the index at 0x8 (index low bits 0x0d, then 0x8d with the write-enable bit), reads the
  data at 0xc, ORs 0x1fff8000 into it before the pulse (the `lui` 0x1fff and `ori` 0x8000 at 0x40a64c and
  0x40a654, the write at 0x40a65c) and writes the saved value back after the idle wait (0x40a728), then clears
  bit 7 of 0x8 (0x40a73c); it also writes zero to 0x740 (`CP_CSQ_CNTL`) at 0x40a660 before the pulse. PLL
  register 0x0d is `SCLK_CNTL` in the public Radeon headers, so the OR is inferred to force clocks on during the
  reset. Established for the writes; the clock-force reading is inferred.
- **0x150** in `fglrx_drv.so`: the public `RADEON_MC_STATUS` (`radeon_reg.h`), read at 0x40a6f4 in the delay slot
  of a branch in `R200EngineReset`. `radeon_reg.h` gives `RADEON_MC_IDLE` as bit 2 and `R300_MC_IDLE` as bit 4. The
  routine loads the word at +160 of the driver record and waits for the idle bit: bit 4 when that value is 44, 45 or
  52, bit 2 for any other value. Between polls it calls a delay helper with 500 (`li a0,500` at 0x40a75c), then
  reloads the record and the register. Established.
- **0x198** in `fglrx_drv.so`: the public `GPIOPAD_MASK` (common, `RADEON_GPIOPAD_MASK` in `radeon_reg.h`).
  `SGIGLXSwapBarrierInit` at 0x430740 reads it at 0x430858, sets bit 0 with `ori` and stores it back at 0x430864.
  These pad writes run only when the branch at 0x4307dc is not taken, that is when the word at +9340 of the driver
  record is nonzero. When it is zero, the branch goes to 0x43090c, which calls a helper and then branches to the
  epilogue at 0x4308a4 without touching either pad. The symbol's name points to the swap barrier, and the code shows
  no other use of this pad. Inferred. The M56 Register Reference Guide (RRG-216M56-03oOEM, a later part) lists `GPIOPAD_MASK` at VIPDEC 0x198 (page 2-147): GPIO_MASK in bits 17:0, GENERICD_MASK at 18, set to give a pad to GPIO use. Bit 0 set means pad 0 becomes a GPIO.
- **0x1a0** in `fglrx_drv.so`: the public `GPIOPAD_EN` (common, `RADEON_GPIOPAD_EN` in `radeon_reg.h`).
  `SGIGLXSwapBarrierInit` reads it at 0x430844, clears bit 0 with the mask 0xfffffffe (`li` -2 at 0x43084c) and
  stores it at 0x430854, on the same path as the 0x198 write above. Those two writes set bit 0 of 0x198 and clear
  bit 0 of 0x1a0. Inferred. The M56 Register Reference Guide (RRG-216M56-03oOEM, a later part) lists `GPIOPAD_EN` at VIPDEC 0x1a0 (page 2-147): GPIO_EN in bits 17:0, 1 enables the pad's output. Bit 0 cleared makes pad 0 an input.
- **0x19c** in `fglrx_drv.so`: the public `GPIOPAD_A` (common). AMD's M56 Register Reference Guide (RRG-216M56-03oOEM, a later part) lists it at VIPDEC 0x19c (page 2-147) as the
  output level of the GPIO pads: GPIO_A in bits 17:0 and GENERICD_A at bit 18, driven only where the mask (0x198) and
  enable (0x1a0) bits are set. The routine at 0x420f00 reads and writes it back with bit 12 cleared and bit 13 set
  (the `and` with 0xffffefff and the `ori` 0x2000 at 0x420f28 to 0x420f2c), or with bit 12 set and bit 13 cleared on
  the other path (0x420f84 to 0x420f94); it sets bits 13:12 of 0x198 and updates the same two bits of 0x1a0 beside it.
  The routine at 0x421000 sets bits 13:12 of 0x198, clears them in 0x19c and 0x1a0, and then clears them in 0x198
  again. Bits 13:12 are inside the 18-bit field. They drive pads 12 and 13. Inferred.
- **0x1a4** in `fglrx_drv.so`: the public `GPIOPAD_Y` (common). AMD's M56 Register Reference Guide (RRG-216M56-03oOEM, a later part) lists it at VIPDEC 0x1a4 (page 2-147) as the
  level read back from the GPIO pads, GPIO_Y in bits 17:0, read-only. The routine at 0x421080 clears bit 25 of
  `CRTC_GEN_CNTL` (0x50), reads 0x1a4 in repeated passes of five reads and tests bit 16 (the mask 0x10000 from `lui`
  at 0x42108c), waits for it to read clear and then set, and stores bit 25 back to 0x50 at 0x42116c: the CRTC is
  restarted on a rising edge of pad 16. The routine at 0x411d40 sets 0x198 to 4 and 0x1a0 to 0, reads 0x1a4 and tests
  bit 2 (`andi` 4 at 0x411dc0), then restores the two words it changed. `sg2flash` tests bits 7:6 of the same register
  to choose the ROM image
  ([option-roms.md](../../software/ucode/option-roms.md#what-the-irix-software-does-with-the-images-cross-reference)). All of these bits
  are inside the document's input field. Inferred, taking bit i as pad i. Unknown: the board wiring behind the pads.
- **0x288** in `fglrx_drv.so`: the public `FP2_GEN_CNTL` (common). When the word at +160 of the driver record is 44,
  `SGIGLXSwapBarrierInit` reads it at 0x4308f4, clears bit 25 with the mask 0xfdffffff (`lui` 0xfdff, `ori` 0xffff)
  and stores it at 0x430908 in the delay slot of the branch to the common tail. `radeon_reg.h` names bit 25
  `RADEON_FP2_DVO_EN`. Other values of the record skip this write. Established.
- **0x58** in `fglrx_drv.so`: the public `DAC_CNTL` (common). `FGLSetGammaData` at 0x42fe00 reads the word at +88
  of the aperture at 0x42fee8, ORs in 0x100 (bit 8, `RADEON_DAC_8BIT_EN` in `radeon_reg.h`), clears bit 14 with the
  mask 0xffffbfff and stores the word back at 0x42fef8. The DAC_CNTL definitions in `radeon_reg.h` name no bit 14.
  Inferred.
- **0xb0** in `fglrx_drv.so`: the public `PALETTE_INDEX` (common, `RADEON_PALETTE_INDEX` in `radeon_reg.h`). In
  `FGLSetGammaData` at 0x42fe00 the word is read at 0x43044c, ORed with 0xff and stored back at 0x430454, after the
  30-bit palette writes to 0xb8 and before the DAC_CNTL2 bit is cleared. The byte stores to 0xb3 in the same routine
  write this low byte as well. Inferred.
- **0xb3** in `fglrx_drv.so`: the low byte of the word at 0xb0 (the lane of `PALETTE_INDEX`, byte 3 of the dword in
  big-endian order). `FGLSetGammaData` at 0x42fe00 stores zero to it with `sb` at 0x43000c and 0x430198, and stores
  a register value to it with `sb` at 0x4303ac. Inferred.
- **0xb8** in `fglrx_drv.so`: the public `PALETTE_30_DATA` (common, `RADEON_PALETTE_30_DATA` in `radeon_reg.h`).
  `FGLSetGammaData` at 0x42fe00 stores a packed word to it at 0x4300c0, 0x430250, 0x430434 and 0x430448. The packed
  word at 0x4300c0 is three values combined at shifts 0, 10 and 20, which is a 10-bit-per-channel layout. Inferred.
- **0x5c** in `fglrx_drv.so`: the public `CRTC_STATUS` (common; `RADEON_CRTC_STATUS` in `radeon_reg.h`, where bit 0 is
  `RADEON_CRTC_VBLANK_CUR`). `FIREGL_ShowOverlay` at 0x43df00 reads the word at +92 of the aperture at 0x43e02c. If
  bit 0 is set it goes on to store the value built at 0x43e094 to the register at 0x420. Otherwise it loops: each
  pass reads the word at 0x43e03c, 0x43e04c, 0x43e05c, 0x43e06c and 0x43e07c, and the loop ends on the first read
  with bit 0 set. The loop has no counter, so the code does not bound the wait. Established.
- **0x230** in `fglrx_drv.so`: the public `OVR_CLR` (common, `RADEON_OVR_CLR` in `radeon_reg.h`). The static routine at
  0x41bc00 loads the word at +0 of its argument record and stores it here at 0x41bc24. The same routine copies ten
  record words to ten registers: +4 to 0x234 (0x41bc2c), +8 to 0x238 (0x41bc34), +12 to 0x420, +24 to 0x540, +28 to
  0xc40, +32 to 0x94, +40 to 0x950, +44 to 0x9c0 and +48 to 0x30, in that order. Inferred.
- **0x234** in `fglrx_drv.so`: the public `OVR_WID_LEFT_RIGHT` (common, `RADEON_OVR_WID_LEFT_RIGHT` in `radeon_reg.h`).
  The static routine at 0x41bc00 copies the word at +4 of its argument record to it at 0x41bc2c, in the sequence
  described under 0x230. Inferred.
- **0x238** in `fglrx_drv.so`: the public `OVR_WID_TOP_BOTTOM` (common, `RADEON_OVR_WID_TOP_BOTTOM` in `radeon_reg.h`).
  The static routine at 0x41bc00 copies the word at +8 of its argument record to it at 0x41bc34, in the sequence
  described under 0x230. Inferred.
- **0x30** in `fglrx_drv.so`: the public `BUS_CNTL` (`RADEON_BUS_CNTL` in `radeon_reg.h`; the PCI Express tables name
  the same offset `PCIE_INDEX`). The static routine at 0x41bc00 copies the word at +48 of its argument record to it,
  unchanged, at 0x41bc6c. The aperture pointer comes from the driver record's +48 at 0x41bc14. Inferred. The M56 Register Reference Guide (RRG-216M56-03oOEM, a later part) lists `PCIE_INDEX` at HIDEC 0x30 (page 2-106, 10:0) and `BUS_CNTL` at HIDEC 0x4c; it is a PCI Express part and cannot choose between the names for an R300 or R350.
- **0x342c** in `fglrx_drv.so`: the public `RB2D_DSTCACHE_CTLSTAT` (exact; `RADEON_RB2D_DSTCACHE_CTLSTAT` in
  `radeon_reg.h`, where `RADEON_RB2D_DC_FLUSH_ALL` is 0xf and `RADEON_RB2D_DC_BUSY` is bit 31).
  `R200EngineFlush` at 0x40a540 (92 bytes) reads it through the aperture in a5, ORs in 0xf and writes it back at
  0x40a560. It then polls the word with two reads per pass until bit 31 clears. The count runs to 2000000
  (0x1e8480), and the routine returns from the loop whether the bit cleared or the count ran out. The routine was
  read in full. Established.
- **0x3428** in `fglrx_drv.so`: the public `RB2D_DSTCACHE_MODE` (common; `RADEON_RB2D_DSTCACHE_MODE` in
  `radeon_reg.h`, which gives no bits for it). `R200EngineRestore` at 0x40a780 (468 bytes) writes zero to it at 0x40a7e4,
  through the aperture in s1. Inferred.
- **0x16cc** in `fglrx_drv.so`: the public `DP_WRITE_MASK` (exact; `RADEON_DP_WRITE_MASK` in `radeon_reg.h`).
  `R200EngineRestore` at 0x40a780 (468 bytes) stores all ones to it at 0x40a89c through the aperture in s1. The value is the
  register t1, which the `addiu` at 0x40a888 sets to -1.
  Four more stores reach it: 0x40acf4 and 0x40ad78 in the routine at 0x40ac40 (the value is the third argument, a3,
  spilled to the stack and reloaded; where the caller gets it is not traced) and 0x40b134 and 0x40b250 in
  `R200EngineInit` at 0x40aa40 (the value is a4, also reloaded from the stack and not traced). Inferred.
- **0x146c** in `fglrx_drv.so`: the public `DP_GUI_MASTER_CNTL` (exact; `RADEON_DP_GUI_MASTER_CNTL` in
  `radeon_reg.h`). `R200EngineRestore` at 0x40a780 (468 bytes) loads the word at +6428 of the driver record (s0) at 0x40a854,
  ORs in 0x30d0 at 0x40a860 and stores the result at 0x40a864. `radeon_reg.h` puts the solid-colour brush value
  (13 << 4) in bits 4 to 7 and the colour source data type (3 << 12) in bits 12 and 13, which is what 0x30d0
  sets. Inferred.
- **0x420** in `fglrx_drv.so`: the public `OV0_SCALE_CNTL` (exact; `RADEON_OV0_SCALE_CNTL` in `radeon_reg.h`, where
  bit 30 is `RADEON_SCALER_ENABLE`). `FIREGL_HideOverlay` at 0x43db80 (136 bytes) reads the word through the aperture pointer it
  keeps at sp+24 (the `lw` at 0x43dbc4, base ra), ANDs it with 0xbfffffff (`lui` at 0x43dbc0, `ori` at 0x43dbcc)
  and writes it back at 0x43dbdc. That clears the scaler enable bit. `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes) reads and
  writes the same register on several of its paths, with stores at 0x43e098, 0x43e100, 0x43e48c and 0x43e4fc.
  Inferred.
- **0x2140** in `fglrx_drv.so`: the public tables give two names for this offset, `VAP_CNTL_STATUS` (R300, in
  `reg_srcs/r300`) and `SE_CNTL_STATUS` (`RADEON_SE_CNTL_STATUS` in `radeon_reg.h`, where R200 uses the same offset).
  `FGLInitCP` at 0x42c4c0 (720 bytes) makes one access to it: a store of zero at 0x42c6b0 through the aperture in s2,
  with no read before it. The store clears the whole word during the command-processor start-up that the routine
  performs. AMD's R3xx 3D register reference (page 72) lists the register only as `VAP:VAP_CNTL_STATUS` (32 bits,
  read/write): VC_SWAP in bits 1:0 (the endian swap, 0 is none), PVS_BYPASS in bit 8 and read-only busy bits at 11 and
  24 to 31. The R200 name `SE_CNTL_STATUS` is not the R3xx register's name and is dropped for this chip. The store
  of zero therefore selects no swap and the vertex engine in use, and leaves the busy bits alone. Inferred (the
  routine's intent); the name and layout are established from the AMD document.
- **0xd20** in `fglrx_drv.so`: the public `OV0_LIN_TRANS_A` (common; `RADEON_OV0_LIN_TRANS_A` in `radeon_reg.h`,
  which has no comment for it). `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes) writes zero to it at 0x43dff0. That store sits in
  the straight-line code before the `beq` at 0x43e020. Inferred.
- **0xd24** in `fglrx_drv.so`: the public `OV0_LIN_TRANS_B` (common; `RADEON_OV0_LIN_TRANS_B`). `FIREGL_ShowOverlay`
  writes 0x10000000 to it at 0x43dff8. The value is the `lui` of 0x1000 at 0x43dff4, held in a1 for the stores at
  0xd24 and 0xd28. Inferred.
- **0xd28** in `fglrx_drv.so`: the public `OV0_LIN_TRANS_C` (common; `RADEON_OV0_LIN_TRANS_C`). The store at 0x43dffc
  puts the same a1 value, 0x10000000, into it, one instruction after the store to 0xd24. Inferred.
- **0xd2c** in `fglrx_drv.so`: the public `OV0_LIN_TRANS_D` (common; `RADEON_OV0_LIN_TRANS_D`). It gets zero at
  0x43e000, the fourth of the six overlay constants that `FIREGL_ShowOverlay` writes before the `beq` at 0x43e020.
  Inferred.

- **0x400** in `fglrx_drv.so`: the public `OV0_Y_X_START` (common; `RADEON_OV0_Y_X_START` in `radeon_reg.h`).
  `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes) writes zero to it at 0x43e62c, on the path the `beq` at 0x43e0e4 takes
  when the word at +120 of the driver record (s2) is zero. `R200AdjustFrame` at 0x422680 (1048 bytes) also writes zero
  to it, at 0x42283c. Inferred.
- **0x404** in `fglrx_drv.so`: the public `OV0_Y_X_END` (common; `RADEON_OV0_Y_X_END` in `radeon_reg.h`). On the same
  path `FIREGL_ShowOverlay` stores the value in a1 at 0x43e634. That value is formed at 0x43e0d0 to 0x43e0e0 as
  (s5 - 1) in the low half and (s0 - 1) in the high half. `R200AdjustFrame` stores to it at 0x422884, 0x4228e8 and
  0x4228f0 as well. Inferred.
- **0x470** in `fglrx_drv.so`: the public `OV0_AUTO_FLIP_CNTL` (common; `RADEON_OV0_AUTO_FLIP_CNTL` in `radeon_reg.h`,
  where bits 8 and 9 form the `VID_PORT_SELECT` field and bit 4 is `RADEON_OV0_AUTO_FLIP_CNTL_SOFT_BUF_ODD`).
  `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes) reads the word at 0x43e0a0 and ANDs it with the mask that the
  `addiu` of -817 at 0x43e0a4 builds, which clears bits 4, 5, 8 and 9. It ORs in 0x200 at 0x43e0ac and stores the
  result at 0x43e0b0, so the port select field becomes 2. Inferred.
- **0x474** in `fglrx_drv.so`: the public `OV0_DEINTERLACE_PATTERN` (common; `RADEON_OV0_DEINTERLACE_PATTERN` in
  `radeon_reg.h`). `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes) stores 0xaaaaa to it at 0x43e0c8. The value comes
  from a `lui` of 0xa at 0x43e0b8 and an `ori` of 0xaaaa at 0x43e0c4. Inferred.
- **0x4a0** in `fglrx_drv.so`: the public `OV0_FILTER_CNTL` (common; `RADEON_OV0_FILTER_CNTL` in `radeon_reg.h`, where
  the low four bits are `RADEON_FILTER_COEF_MASK` and 0xf is `RADEON_FILTER_HARDCODED_COEF`). `FIREGL_ShowOverlay` at
  0x43df00 (1900 bytes) reads the word at 0x43e0b4, ORs in 0xf at 0x43e0bc and stores it at 0x43e0c0. Inferred.
- **0x16c4** in `fglrx_drv.so`: the public `DP_DATATYPE` (common; `RADEON_DP_DATATYPE` in `radeon_reg.h`, where bit 29
  is `RADEON_HOST_BIG_ENDIAN_EN`). `R200EngineRestore` at 0x40a780 (468 bytes) reads the word at 0x40a818, ANDs it
  with a mask that clears bit 29 (`lui` of 0xdfff at 0x40a81c and `ori` of 0xffff at 0x40a820) and stores it at
  0x40a828. Inferred.
- **0xd30** in `fglrx_drv.so`: the public `OV0_LIN_TRANS_E` (common; `RADEON_OV0_LIN_TRANS_E`). `FIREGL_ShowOverlay` at
  0x43df00 (1900 bytes) stores 0x1000 to it at 0x43e008. The value is the `addiu` of 4096 at 0x43e004, held in a0.
  Inferred.
- **0xd34** in `fglrx_drv.so`: the public `OV0_LIN_TRANS_F` (common; `RADEON_OV0_LIN_TRANS_F`). It is the last of the
  six constants `FIREGL_ShowOverlay` stores before the `beq` at 0x43e020: `FIREGL_ShowOverlay` at 0x43df00 (1900
  bytes) writes zero to it at 0x43e00c. Inferred.

- **0x424** in `fglrx_drv.so`: the public `OV0_V_INC` (common; `RADEON_OV0_V_INC` in `radeon_reg.h`).
  `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes) shifts s7 right by 4 at 0x43e160, shifts the result left by 8 at
  0x43e168 and stores it at 0x43e16c. Inferred.
- **0x430** in `fglrx_drv.so`: the public `OV0_P1_BLANK_LINES_AT_TOP` (common; `RADEON_OV0_P1_BLANK_LINES_AT_TOP` in
  `radeon_reg.h`). `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes) ORs 0xfff into the word in a4 at 0x43e46c and stores
  the result at 0x43e470. Inferred.
- **0x434** in `fglrx_drv.so`: the public `OV0_P23_BLANK_LINES_AT_TOP` (common; `RADEON_OV0_P23_BLANK_LINES_AT_TOP`).
  The same routine ORs 0x7ff into the a4 word at 0x43e474, and stores the result at 0x43e478, two instructions after
  the 0x430 store. Inferred.
- **0x444** in `fglrx_drv.so`: the public `OV0_VID_BUF1_BASE_ADRS` (common; `RADEON_OV0_VID_BUF1_BASE_ADRS` in
  `radeon_reg.h`). `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes) stores zero to it at 0x43e4a8, which follows the
  store at 0x43e49c in the same straight-line block. Inferred.
- **0x448** in `fglrx_drv.so`: the public `OV0_VID_BUF2_BASE_ADRS` (common; `RADEON_OV0_VID_BUF2_BASE_ADRS`). The
  store at 0x43e4b4 of `FIREGL_ShowOverlay` (1900 bytes) writes zero to it, in the same block as the 0x444 store.
  Inferred.
- **0x4f8** in `fglrx_drv.so`: the public `OV0_TEST` (common; `RADEON_OV0_TEST` in `radeon_reg.h`). `FIREGL_ShowOverlay`
  at 0x43df00 (1900 bytes) stores zero to it at 0x43e484, two instructions before the read-modify-write of 0x420 at
  0x43e48c. Inferred.
- **0x200** in `fglrx_drv.so`: the public `CRTC_H_TOTAL_DISP` (common; `RADEON_CRTC_H_TOTAL_DISP` in `radeon_reg.h`,
  where bits 9:0 are the horizontal total and bits 24:16 the horizontal displayed count). The save routine at 0x41d3c0
  reads the word at 0x41d3e0 through the aperture and writes it to +84 of its record at 0x41d3e4. The restore routine
  at 0x41bd00 reads +84 at 0x41bd38 and writes the word to the aperture at 0x41bd3c. Neither side masks or shifts it,
  so every bit of the word round-trips. The trace finds only these two sites. Established.
- **0x204** in `fglrx_drv.so`: the public `CRTC_H_SYNC_STRT_WID` (common; `RADEON_CRTC_H_SYNC_STRT_WID` in
  `radeon_reg.h`, where bits 2:0 are `RADEON_CRTC_H_SYNC_STRT_PIX`, bits 12:3 `RADEON_CRTC_H_SYNC_STRT_CHAR`,
  bits 21:16 `RADEON_CRTC_H_SYNC_WID` and bit 23 `RADEON_CRTC_H_SYNC_POL`). Save side: 0x41d3c0 copies the aperture
  word at 0x41d3e8 into +88 with the store at 0x41d3ec. Restore side: 0x41bd00 takes +88 at 0x41bd40 and writes the
  aperture at 0x41bd44 unmasked. The four fields come back exactly as saved, because neither side tests a bit. Both
  bodies were read end to end, and the trace resolves no third site. Established.
- **0x208** in `fglrx_drv.so`: the public `CRTC_V_TOTAL_DISP` (common; `RADEON_CRTC_V_TOTAL_DISP` in `radeon_reg.h`,
  where bits 10:0 are `RADEON_CRTC_V_TOTAL` and bits 26:16 `RADEON_CRTC_V_DISP`). The leaf save at 0x41d3c0 loads the
  aperture word at 0x41d3f0 and keeps it in +92 (store at 0x41d3f4). Later the code at 0x41bd00 fetches +92 at 0x41bd48
  and stores it to the aperture at 0x41bd4c, copying all 32 bits. The vertical total and display count therefore pass
  through this pair as one value. The trace lists these two sites and no others. Established.
- **0x20c** in `fglrx_drv.so`: the public `CRTC_V_SYNC_STRT_WID` (common; `RADEON_CRTC_V_SYNC_STRT_WID` in `radeon_reg.h`,
  where bits 10:0 are `RADEON_CRTC_V_SYNC_STRT`, bits 20:16 `RADEON_CRTC_V_SYNC_WID` and bit 23
  `RADEON_CRTC_V_SYNC_POL`). At 0x41d3f8 the save body at 0x41d3c0 takes the aperture word and keeps it at +96 (store
  at 0x41d3fc). The restore body at 0x41bd00 fetches +96 at 0x41bd50 and writes it back at 0x41bd54 in full. The sync
  start, sync width and polarity bits go from the saved record to the register unchanged. Only these two sites reach
  this offset in the binary. Established.
- **0x27c** in `fglrx_drv.so`: the public `CRTC_MORE_CNTL` (common; `RADEON_CRTC_MORE_CNTL` in `radeon_reg.h`, where bit 2
  is `RADEON_CRTC_AUTO_HORZ_CENTER_EN`, bit 3 `RADEON_CRTC_AUTO_VERT_CENTER_EN`, bit 4
  `RADEON_CRTC_H_CUTOFF_ACTIVE_EN` and bit 5 `RADEON_CRTC_V_CUTOFF_ACTIVE_EN`). The save side moves the aperture word
  at 0x41d418 into +116 through the store at 0x41d41c. The restore side pulls +116 at 0x41bd78 and stores it to the
  aperture at 0x41bd7c, leaving the centring and cutoff enables as saved. Neither side tests a bit. Both bodies were
  read to the return. Established.
- **0xd60** in `fglrx_drv.so`: the public `DISP_MERGE_CNTL` (common; `RADEON_DISP_MERGE_CNTL` in `radeon_reg.h`, where
  bits 1:0 are `RADEON_DISP_ALPHA_MODE_MASK`, bit 8 `RADEON_DISP_RGB_OFFSET_EN`, bit 9
  `RADEON_DISP_LIN_TRANS_BYPASS`, bits 23:16 `RADEON_DISP_GRPH_ALPHA_MASK` and bits 31:24
  `RADEON_DISP_OV0_ALPHA_MASK`). The routine at 0x41d3c0 reads the aperture word at 0x41d420 and writes it to +136 at
  0x41d424. The restore at 0x41bd00 reads +136 at 0x41bd70 and writes the aperture at 0x41bd74, so the alpha-mode,
  offset-enable and alpha-mask fields are copied as whole bits. The trace finds two sites. Established.
- **0x540** in `fglrx_drv.so`: the public `SUBPIC_CNTL` (common; `RADEON_SUBPIC_CNTL` in `radeon_reg.h`, which carries a
  `/* ? */` comment on the offset and defines no bits). The routine at 0x41d2c0 takes the aperture word at 0x41d2e8 and
  writes it to +24 at 0x41d2ec. The routine at 0x41bc00 reads +24 at 0x41bc40 and writes the aperture at 0x41bc44 with
  no change. The code only copies the word in each direction. The save body was read to its return and the restore
  body through its tail jump. Established.
- **0xc40** in `fglrx_drv.so`: the public `VIPH_CONTROL` (common; `RADEON_VIPH_CONTROL` in `radeon_reg.h`, where bit 21
  is `RADEON_VIPH_EN` and the header also names the values 0, 1 and 2 as `RADEON_VIP_BUSY`, `RADEON_VIP_IDLE` and
  `RADEON_VIP_RESET`, with no field width). Save at 0x41d2c0 reads the aperture word at 0x41d2f0 and stores it at +28
  (0x41d2f4). Restore at 0x41bc00 reads +28 at 0x41bc48 and stores it to the aperture at 0x41bc4c, with no masking.
  The code never compares the word with any of the three values the header names. Established.
- **0x950** in `fglrx_drv.so`: the public `CAP0_TRIG_CNTL` (common; `RADEON_CAP0_TRIG_CNTL` in `radeon_reg.h`, which
  defines no bits for the offset). The routine at 0x41d2c0 copies the aperture word at 0x41d308 into +40 through the
  store at 0x41d30c. The routine at 0x41bc00 copies +40 back, loading at 0x41bc58 and storing at 0x41bc5c. Both copies
  move the whole word, and no bit is tested. Established.
- **0x9c0** in `fglrx_drv.so`: the public `CAP1_TRIG_CNTL` (common; `RADEON_CAP1_TRIG_CNTL` in `radeon_reg.h`, which
  defines no bits for the offset). At 0x41d310 the routine at 0x41d2c0 loads the aperture word, and at 0x41d314 it
  stores the word to +44. The routine at 0x41bc00 loads +44 at 0x41bc60 and stores it to the aperture at 0x41bc64.
  The code does not test any bit in either direction. Established.
- **0x250** in `fglrx_drv.so`: the public `FP_CRTC_H_TOTAL_DISP` (common, `radeon_reg.h`), with the horizontal
  total in bits 9:0 (mask 0x3ff) and the horizontal displayed count in bits 24:16 (mask 0x01ff0000). Two
  sites, one restore and one save. The restore at 0x41bf00 loads the word at +184 of its record in a1 at
  0x41bf10 and stores it to this register at 0x41bf14, with the aperture taken from +48 of the driver record.
  The save at 0x41d440 loads the register at 0x41d448 and stores it to +184 of its record at 0x41d44c.
  Inferred.
- **0x254** in `fglrx_drv.so`: the public `FP_CRTC_V_TOTAL_DISP` (common, `radeon_reg.h`), with the vertical
  total in bits 11:0 (mask 0xfff) and the vertical displayed count in bits 27:16 (mask 0x0fff0000). The
  restore at 0x41bf00 loads the word at +188 of its record at 0x41bf18 and stores it to this register at
  0x41bf1c. The save at 0x41d440 loads it at 0x41d450 and stores it to +188 of its record at 0x41d454.
  Inferred.
- **0x28c** in `fglrx_drv.so`: the public `FP_HORZ_STRETCH` (common, `radeon_reg.h`), and the header defines a
  ratio mask of 0xffff, a panel width field of 0x1ff << 16 and a stretch enable at bit 25. The routine
  sub_41bf00 takes the word at +208 of its record (load at 0x41bf40) and writes it to this register at
  0x41bf44. The routine sub_41d440 reads this register at 0x41d468 and copies it to +208 of its record,
  storing at 0x41d46c. Inferred.
- **0x290** in `fglrx_drv.so`: the public `FP_VERT_STRETCH` (common, `radeon_reg.h`), whose header field
  VERT_PANEL_SIZE is bits 23:12 (mask 0xfff << 12). In sub_41bf00 the register is written at 0x41bf4c from the
  record word at +224, loaded at 0x41bf48. In sub_41d440 the register is read at 0x41d478, and its value goes
  to +224 at 0x41d47c. Inferred.
- **0x2a4** in `fglrx_drv.so`: the public `TMDS_TRANSMITTER_CNTL` (common, `radeon_reg.h`), which defines the
  PLL enable as value 1 and the PLL reset as value 2. The routine sub_41bf00 loads +240 of its record at
  0x41bf38 and stores the value to this register at 0x41bf3c. the routine sub_41d440 loads this register at
  0x41d498 and stores the value to +240 at 0x41d49c. Inferred.
- **0x2a8** in `fglrx_drv.so`: the public `TMDS_PLL_CNTL` (common, `radeon_reg.h`). The header gives no field
  masks for it, so the entry describes only the copy. The restore at 0x41bf00 loads the word at +236 of its
  record at 0x41bf30 and stores it to this register at 0x41bf34. The save at 0x41d440 loads it at 0x41d490 and
  stores it to +236 at 0x41d494. Inferred.
- **0x2c4** in `fglrx_drv.so`: the public `FP_H_SYNC_STRT_WID` (common, `radeon_reg.h`). The header's
  flat-panel horizontal sync masks, FP_H_SYNC_STRT_CHAR (0x00001ff8) and FP_H_SYNC_WID (0x003f0000), fit this
  word. The restore at 0x41bf00 loads the word at +200 of its record at 0x41bf20 and stores it to this
  register at 0x41bf24. The save at 0x41d440 loads it at 0x41d460 and stores it to +200 at 0x41d464. Inferred.
- **0x2c8** in `fglrx_drv.so`: the public `FP_V_SYNC_STRT_WID` (common, `radeon_reg.h`). The header's
  flat-panel vertical sync masks, FP_V_SYNC_STRT (0x00000fff) and FP_V_SYNC_WID (0x001f0000), fit this word.
  The restore at 0x41bf00 loads the word at +216 of its record at 0x41bf28 and stores it to this register at
  0x41bf2c. The save at 0x41d440 loads it at 0x41d470 and stores it to +216 at 0x41d474. Inferred.
- **0x2d4** in `fglrx_drv.so`: the public `LVDS_PLL_CNTL` (common, `radeon_reg.h`), with HSYNC_DELAY in bits
  31:28 (mask 0xf << 28), LVDS_PLL_EN at bit 16 and LVDS_PLL_RESET at bit 17. The one site is a read in the
  save routine at 0x41d440: the word is loaded at 0x41d488 and stored to +232 of its record at 0x41d48c. The
  trace lists no store to this register. Inferred.
- **0x300** in `fglrx_drv.so`: the public `CRTC2_H_TOTAL_DISP` (common, `radeon_reg.h`), with the horizontal
  total in bits 9:0 (mask 0x3ff) and the horizontal displayed count in bits 24:16 (mask 0x1ff << 16). Three
  sites. The restore routine entered at 0x41be00 stores the word at +152 of its record in a1 to this register
  at 0x41be68, after loading it at 0x41be64. The save routine entered at 0x41d4c0 loads the register at
  0x41d4e8 and stores it to +152 at 0x41d4ec. The copy routine entered at 0x41da84 loads it at 0x41db18 and
  stores it to +596 of the driver record at 0x41db1c, on the path taken when the driver record's word at +24
  is zero and its byte at +90 is nonzero. Inferred.
- **0x304** in `fglrx_drv.so`: the public `CRTC2_H_SYNC_STRT_WID` (common, `radeon_reg.h`), with
  CRTC2_H_SYNC_STRT_PIX (mask 0x07), CRTC2_H_SYNC_STRT_CHAR (mask 0x3ff << 3), CRTC2_H_SYNC_WID (mask 0x3f <<
  16) and CRTC2_H_SYNC_POL at bit 23. Three sites, the same pattern as 0x300: the restore at 0x41be70 takes
  the word from +156 of its record (loaded at 0x41be6c), the save at 0x41d4f4 writes it to +156 (loaded at
  0x41d4f0), and the copy routine at 0x41da84 reads it at 0x41db20 and stores it to +600 of the driver record
  at 0x41db24. Inferred.
- **0x308** in `fglrx_drv.so`: the public `CRTC2_V_TOTAL_DISP` (common, `radeon_reg.h`), with CRTC2_V_TOTAL in
  bits 10:0 (mask 0x7ff). Three sites: the restore at 0x41be78 takes the word from +160 of its record (loaded
  at 0x41be74), the save at 0x41d4fc writes it to +160 (loaded at 0x41d4f8), and the copy routine at 0x41da84
  reads it at 0x41db28 and stores it to +604 of the driver record at 0x41db2c. Inferred.
- **0x30c** in `fglrx_drv.so`: the public `CRTC2_V_SYNC_STRT_WID` (common, `radeon_reg.h`), with
  CRTC2_V_SYNC_STRT in bits 10:0 (mask 0x7ff), CRTC2_V_SYNC_WID in bits 20:16 (mask 0x1f << 16) and
  CRTC2_V_SYNC_POL at bit 23. Three sites: the restore at 0x41be80 takes the word from +164 of its record
  (loaded at 0x41be7c), the save at 0x41d504 writes it to +164 (loaded at 0x41d500), and the copy routine at
  0x41da84 reads it at 0x41db30 and stores it to +608 of the driver record at 0x41db34. Inferred.
- **0x32c** in `fglrx_drv.so`: the public `CRTC2_PITCH` (common, `radeon_reg.h`). The header gives no field
  masks for it. Three sites: the restore at 0x41be98 takes the word from +176 of its record (loaded at
  0x41be94), the save at 0x41d51c writes it to +176 (loaded at 0x41d518), and the copy routine at 0x41da84
  loads it at 0x41db4c and stores it to +620 of the driver record in the delay slot of the call at 0x41db54,
  at 0x41db58. Inferred.
- **0xd68** in `fglrx_drv.so`: the public `DISP2_MERGE_CNTL` (common, `radeon_reg.h`), whose header defines
  DISP2_RGB_OFFSET_EN at bit 8. The restore at 0x41be00 loads the word at +140 of its record at 0x41be28 and
  stores it to this register at 0x41be2c. The save routine entered at 0x41d3c0 loads it at 0x41d428 and stores
  it to +140 at 0x41d430. Inferred.
- **0x804** in `fglrx_drv.so`: the public `TV_RGB_CNTL` (common, `radeon_reg.h`), whose header fields are
  SWITCH_TO_BLUE (bit 4), RGB_DITHER_EN (bit 5) and RGB_SRC_SEL (mask 0x3 << 8). Two sites. The restore
  routine entered at 0x41c080 loads the word at +360 of its record in a7 at 0x41c290 and stores it to this
  register at 0x41c294. There s0 holds the aperture, the base it also uses for the 0x8 index register at
  0x41c11c. The save routine entered at 0x41d7c0 copies its words only when the word at +180 of the driver
  record is 3 (the branch at 0x41d7dc). On that path it reads this register at 0x41d8cc and stores it to +360
  of its record in t0 at 0x41d8d0. Inferred.
- **0x80c** in `fglrx_drv.so`: the public `TV_HTOTAL` (common, `radeon_reg.h`). The header gives no field
  masks. The restore loads +268 of the record at 0x41c21c, subtracts one at 0x41c220 and stores the result to
  this register at 0x41c224, so the register takes the record value minus one. The save loads this register at
  0x41d838, adds one at 0x41d83c and stores it to +268 of its record at 0x41d840. Inferred.
- **0x810** in `fglrx_drv.so`: the public `TV_HDISP` (common, `radeon_reg.h`). The header gives no field
  masks. The restore takes the word at +276 of its record (loaded at 0x41c228) and stores it to this register
  at 0x41c22c. The save reads the register twice, at 0x41d844 and 0x41d84c, and copies both words to the
  record: to +272 at 0x41d848 and to +276 at 0x41d850. Inferred.
- **0x818** in `fglrx_drv.so`: the public `TV_HSTART` (common, `radeon_reg.h`). The header gives no field
  masks. In the restore, the record word at +280 (loaded at 0x41c230) reaches this register through the store
  at 0x41c234. In the save, the register is read at 0x41d854 and its value lands at +280 of the record with
  the store at 0x41d858. Inferred.
- **0x820** in `fglrx_drv.so`: the public `TV_VTOTAL` (common, `radeon_reg.h`). The header gives no field
  masks. The restore loads +284 of the record at 0x41c238, subtracts one at 0x41c240 and stores the result to
  this register at 0x41c244, so the register takes the record value minus one. The save reads the register at
  0x41d85c, adds one at 0x41d864 and stores it to +284 at 0x41d868. Inferred.
- **0x824** in `fglrx_drv.so`: the public `TV_VDISP` (common, `radeon_reg.h`). The header gives no field
  masks. The restore writes this register at 0x41c24c with the record word from +288, loaded at 0x41c248. The
  save side reads the register at 0x41d86c and writes the word to +288 at 0x41d870. Inferred.
- **0x84c** in `fglrx_drv.so`: the public `TV_VSCALER_CNTL1` (common, `radeon_reg.h`), with UV_INC in bits
  15:0 (mask 0xffff), Y_W_EN at bit 24, a Y_DEL_W_SIG shift of 26 and RESTART_FIELD at bit 29. Record word
  +296 (loaded at 0x41c258) is written here at 0x41c25c. The register at 0x41d87c is copied into +296 by the
  store at 0x41d880. Inferred.
- **0x850** in `fglrx_drv.so`: the public `TV_TIMING_CNTL` (common, `radeon_reg.h`), with H_INC in bits 11:0
  (mask 0xfff), REQ_Y_FIRST at bit 19, FORCE_BURST_ALWAYS at bit 21, UV_POST_SCALE_BYPASS at bit 23 and a
  UV_OUTPUT_POST_SCALE shift of 24. The restore stores to it at 0x41c254, fed by the load of +292 at 0x41c250.
  On the save side, the read at 0x41d874 feeds the store to +292 at 0x41d878. Inferred.
- **0x854** in `fglrx_drv.so`: the public `TV_VSCALER_CNTL2` (common, `radeon_reg.h`), with DITHER_MODE (bit
  0), Y_OUTPUT_DITHER_EN (bit 1), UV_OUTPUT_DITHER_EN (bit 2) and UV_TO_BUF_DITHER_EN (bit 3). The store at
  0x41c264 writes the value loaded from +300 at 0x41c260. The save reads the register at 0x41d884 and writes
  +300 at 0x41d888. Inferred.
- **0x858** in `fglrx_drv.so`: the public `TV_Y_FALL_CNTL` (common, `radeon_reg.h`), with Y_FALL_PING_PONG at
  bit 16 and Y_COEF_EN at bit 17. The restore fills it at 0x41c27c from record word +372 (load at 0x41c278).
  The save reads it at 0x41d8e4 and copies the value into +372 with the store at 0x41d8e8. Inferred.
- **0x860** in `fglrx_drv.so`: the public `TV_Y_SAW_TOOTH_CNTL` (common, `radeon_reg.h`). The header gives no
  field masks. The store to it is at 0x41c26c, and the record word it takes is at +364 (load at 0x41c268). The
  register read at 0x41d8d4 supplies the word stored to +364 at 0x41d8d8. Inferred.
- **0x870** in `fglrx_drv.so`: the public `TV_MODULATOR_CNTL1` (common, `radeon_reg.h`), with YFLT_EN (bit 2),
  UVFLT_EN (bit 3), ALT_PHASE_EN (bit 6), SYNC_TIP_LEVEL (bit 7), a BLANK_LEVEL shift of 8 and a SET_UP_LEVEL
  shift of 16. The record word +344 (loaded at 0x41c280) is written here at 0x41c284. In the save path, this
  register at 0x41d8b4 is copied into +344 at 0x41d8b8. Inferred.
- **0x874** in `fglrx_drv.so`: the public `TV_MODULATOR_CNTL2` (common, `radeon_reg.h`), with U_BURST_LEVEL
  (mask 0x1ff), V_BURST_LEVEL (mask 0x1ff) and a V_BURST_LEVEL shift of 16. Here the restore stores the value
  at 0x41c28c after loading +348 at 0x41c288. The save reads the register at 0x41d8bc and copies it to +348 at
  0x41d8c0. Inferred.
- **0x42c** in `fglrx_drv.so`: the public `OV0_P23_V_ACCUM_INIT` (common, `radeon_reg.h`).
  `FIREGL_ShowOverlay` at 0x43df00 in `fglrx_drv.so` (sha256 4f9aef0ff903012100fa6cafbd7a3123e5b987a2984acb1beb8a968dd5903416; 1900 bytes) stores at 0x43e320 the value ((w24 + (w28 << 5)) << 15) | 2. w24 and w28 are the words at sp+24 and sp+28 that the call at 0x43e2c0 leaves there, loaded at 0x43e2ec and 0x43e2e8; the shifted w28 is written back to sp+28 at 0x43e310.
  Bit 1 is set. The pinned tables give no field layout for this register. Inferred.
- **0x43c** in `fglrx_drv.so`: the public `OV0_BASE_ADDR` (common). In `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes), the store at 0x43e510, in the delay slot of the
  call at 0x43e50c, writes the low word of the doubleword at a5+176, loaded at 0x43e504. a5 is the doubleword at sp+96,
  loaded at 0x43e2f8. The store runs only when the word at +9204 of the record in s2 is nonzero; the branch at
  0x43e4d0 skips it otherwise. The pinned tables give no field layout. Inferred.
- **0x460** in `fglrx_drv.so`: the public `OV0_VID_BUF_PITCH0_VALUE` (common). In `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes), the store at 0x43e4bc writes
  ((low word of a0 >> 3) << 4) & 0x000ffff0. a0 is the doubleword at sp+40, loaded at 0x43e2c8, and nothing writes a0
  between that load and the store. The pinned tables give no field layout. Inferred.
- **0x480** in `fglrx_drv.so`: the public `OV0_H_INC` (common). In `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes), the store at 0x43e1c0 writes
  ((w8 & 0x3fff) << 16) | (w0 & 0x3fff), where w8 and w0 are the words at sp+8 and sp+0, loaded at 0x43e19c and
  0x43e1a0 after the call at 0x43e17c. Two 14-bit halves. Inferred.
- **0x484** in `fglrx_drv.so`: the public `OV0_STEP_BY` (common). In `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes), the store at 0x43e1f0 writes
  (w4 & 7) | ((w12 & 7) << 8), with w4 and w12 the words at sp+4 and sp+12, loaded at 0x43e1a8 and 0x43e1b8. The fields
  are bits 2:0 and bits 10:8. The pinned tables give no field layout. Inferred.
- **0x488** in `fglrx_drv.so`: the public `OV0_P1_H_ACCUM_INIT` (common). In `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes), the store at 0x43e22c writes
  (w24 << 15) | (w28 << 28), with w24 and w28 read from sp+24 and sp+28 at 0x43e20c and 0x43e200. Both reads come after
  the call at 0x43e1f8 and before the call at 0x43e230. The pinned tables give no field layout. Inferred.
- **0x48c** in `fglrx_drv.so`: the public `OV0_P23_H_ACCUM_INIT` (common). In `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes), the store at 0x43e24c writes the same shape,
  (w24 << 15) | (w28 << 28), from the words read at 0x43e23c and 0x43e238, after the call at 0x43e230. So 0x488 and
  0x48c take the stack slots before and after that call. The pinned tables give no field layout. Inferred.
- **0x600** in `fglrx_drv.so`: the public `OV1_Y_X_START` (common). In `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes), the store at 0x43e0ec writes zero. It runs only
  when the word at +120 of the record in s2 is nonzero; the branch at 0x43e0e4 skips it otherwise. Inferred.
- **0x604** in `fglrx_drv.so`: the public `OV1_Y_X_END` (common). In `FIREGL_ShowOverlay` at 0x43df00 (1900 bytes), the store at 0x43e0f0 writes a1, which the code
  builds at 0x43e0d0 to 0x43e0e0 as ((s0 - 1) << 16) | (s5 - 1). The high half is the s0 term and the low half the s5
  term, which follows the Y_X order of the name. It runs under the same condition as the store to 0x600. Inferred.
- **0x740** in `fglrx_drv.so`: the public `CP_CSQ_CNTL` (`R_000740_CP_CSQ_CNTL` in `r100d.h`). `radeon_reg.h` also
  names this offset `CRC_CMDFIFO_ADDR`, which is the conflict in the table above. In `R200EngineReset` at 0x40a5c0 (436 bytes),
  the store of zero at 0x40a660 is followed at 0x40a664 by a read of the same word into zero. The branch at 0x40a608
  either jumps to 0x40a630 or falls through a block that ends at 0x40a62c and reaches 0x40a630. The stretch from
  0x40a630 to 0x40a668 has no branch, so the store runs on every path through the routine. The fields are
  CSQ_CNT_PRIMARY (bits 7:0), CSQ_CNT_INDIRECT (bits 15:8) and CSQ_MODE (bits 31:28). Zero is mode 0,
  `RADEON_CSQ_PRIDIS_INDDIS` in `radeon_reg.h`, with both queue counts cleared. Established for the store, the
  read-back and the paths. The name is Inferred: the code clears every field of the CSQ register, and nothing in the
  access shows whether it means the CRC address.

The entries below cover the offsets in the "no public name" list above. Each one says which public header
was checked. The pinned Linux radeon headers (the Linux 2.6.30 tree has no `radeon_reg.h`), the Mesa 7.11.2
r300 headers and the xf86-video-ati 6.14.6 `radeon_reg.h` were searched for the offset in both spellings (`0x350` and
`0x0350`). A name found in `radeon_reg.h` or Mesa's header alone grades `common`, not `none`.

- **0x194** in `fglrx_drv.so`: **inferred** to be the GPIO pad drive-strength register.
  In `R200ScreenInit` at 0x41a700 in `fglrx_drv.so` (sha256 4f9aef0ff903012100fa6cafbd7a3123e5b987a2984acb1beb8a968dd5903416) the load at 0x41dc08 and the store at 0x41de58 save and restore it with the registers around it: the saving block loads, from one base pointer that it also uses for the words at 0x16c4, 0xf0, 0x8, 0x1a8 (`MDGPIO_MASK`), 0x288 and 0x88c, and stores each into the driver's saved-state area (the load of 0x194 goes to saved-state +512, and the matching `lw` at 0x41de54 reads it back); the restore block does the same in reverse through a pointer from the stack.
  A base that serves 0x16c4 and 0x8 is the register aperture, so these two are register accesses.
  The store at 0x42156c stores the word at +4 of the record in a0 (loaded at 0x421568) to register 0x194 through base register a6, which was not traced further.
  AMD's M56 register reference (a later chip) lists 0x194 as `GPIO_STRENGTH`, with an NMOS drive field in bits 3:0 and a PMOS field in bits 7:4, directly before `GPIOPAD_MASK` (0x198), `GPIOPAD_A` (0x19c), `GPIOPAD_EN` (0x1a0) and `GPIOPAD_Y` (0x1a4), the neighbours this module also accesses.
  That layout is the basis for the name here; it is not proved for the R300 or R350.
  The accesses at 0x421a10 and 0x4497c8 use other bases and are not claimed. The trace's two sites in the code at 0x41bc00 remain unplaced.
- **0x294** in `fglrx.o`: no public name. In `_r6x_EnableStereo` at 0x13b4c (260 bytes) the enable path ORs 0x3000
  into the word (the store at 0x13be8), and the disable path ANDs it with 0xffffcfff (the store at 0x13c40). Both
  use the aperture from device record +1000. So bits 13:12 form a field that stereo switches on and off as a unit.
  Inferred: the field's meaning is not read. Established for the two stores and their masks.
- **0x294** in `fglrx_drv.so`: no public name. `R6TMDSTransmitLinux` at 0x445480 (580 bytes) reads the word at 0x4454c0
  and writes it at 0x4454e8 or 0x445618. The value keeps every bit except 13:12 and 3:0 (the mask is 0xffffcff0), takes bits 3:0 from the low nibble of
  a3 (`andi`, 0xf), and on the path that the branch at 0x4454d4 takes when a1 is -1 (store at 0x445618) clears
  bits 13:12. On the other path bits 13:12 come from bits 1:0 of a4 shifted left 12 (store at 0x4454e8). The bits
  13:12 field is the one `_r6x_EnableStereo` switches. Inferred: the same field as the entry above; the
  meaning of a3 and a4 is not traced.
  Searched for a name (found none): the AMD R3xx 3D guide (rev 1.0), the R5xx *Acceleration* guide (rev 1.1 to 1.5) and the M56 reference (which has no register at 0x294 in any of its blocks) do not list the offset, and Linux, Mesa, xf86-video-ati (6.8.2, 6.14.6), radeonhd and avivo do not name it. It sits between the public `FP_VERT_STRETCH` (0x290) and `TMDS_TRANSMITTER_CNTL` (0x2a4, xf86-video-ati `radeon_reg.h` lines 903 and 1646), in the flat-panel and TMDS group, and `R6TMDSTransmitLinux` is a TMDS routine; that placement is **inferred**, the role stays unknown.
- **0x350** in `fglrx_drv.so`: the public `R300_CRTC_TILE_X0_Y0` (common: `radeon_reg.h` of the pinned Linux tree, line 532, and of
  xf86-video-ati 6.14.6, line 486). `R200AdjustFrame` at 0x422680 (1048 bytes) writes it at 0x4229f4 on the path that the branch at 0x422768
  takes when the byte at +90 of the record in s0 is zero, after a dummy read at 0x4229ec. The value is a0, which the
  code forms as (s3 << 16) | s4 at 0x422760 and 0x42276c. The second instruction is the delay slot of the branch at
  0x422768, so the value is set on both paths. The public driver writes `x | (y << 16)` to the same register under
  tiling on R300 (`radeon_driver.c`, around line 6125), so the IRIX word has the same shape. Inferred: the tile
  origin of the first CRTC. s4 is the routine's second argument and s3 its third (`move s4,a1` at 0x4226d0, `move s3,a2`
  at 0x4226c8), so with the public `AdjustFrame(scrnIndex, x, y, flags)` order the word is `x | (y << 16)`; the
  argument order is inferred from the routine's name.
- **0x354** in `fglrx_drv.so`: no public name in the pinned headers. In `R200AdjustFrame` the same value a0 is stored
  at 0x422a18, after the 0x350 store on the same path, and only when the word at +9208 of the record in s0 is
  nonzero (the branch at 0x4229fc skips it otherwise). **Inferred** role: the right-eye counterpart of 0x350. The
  same stereo word (+9208) guards three stores that treat the right eye separately: the word a0 goes to 0x354 (0x422a18);
  0x220 (`CRTC_OFFSET_RIGHT`, public) takes the frame start plus the difference of two driver doublewords (+7336 minus
  +7048, the stores at 0x422a14 and 0x4229b8); and the final `CRTC_OFFSET_CNTL` (0x228) update ORs 0x40 at 0x4229e4
  (bit 6, `R300_CRTC_X_Y_MODE_EN_RIGHT` in xf86-video-ati `radeon_reg.h`) when that word is nonzero, besides 0x200
  (bit 9, `R300_CRTC_X_Y_MODE_EN`), which the delay slot at 0x4229e0 sets every time. The public header has a left and a right bit for
  each of the tile-mode controls of 0x228 and one register, 0x350, for the left origin; no public header names 0x354,
  AMD's R3xx and R5xx references do not list it, and the M56 reference's use of 0x350 to 0x358 is a different layout.
  The pairing and the guard are the evidence; no other read shows the field layout.
- **0x358** in `fglrx_drv.so`: the public `R300_CRTC2_TILE_X0_Y0` (common: `radeon_reg.h` of the pinned Linux tree, line 533, and of
  xf86-video-ati 6.14.6, line 487). `R200AdjustFrame` writes a0 to it at 0x422788, after a dummy read at 0x422780, on the path the branch at
  0x422768 takes when the byte at +90 is nonzero. The public driver uses the same register for the second CRTC's tile
  origin. Inferred. `R200CloneAdjustFrame` also writes 0x358 (at 0x422c10); that routine is not read here.
- **0x878** in `fglrx_drv.so`: no public name. `Set_MV_Mode` at 0x4441c0 (540 bytes) stores at 0x4442cc the value
  (a5 << 6) | (a3 << 2). The two fields come from the word at +184 of the driver record (a2): a2 of 0, 2 or 5 gives
  a3 = 7 and a5 = 0 (value 0x1c); a2 of 1, 3 or 4 gives a3 = 6 and a5 = 1 (value 0x58); any other value gives 0. For a2 = 5
  the store of a3 = 7 sits in the delay slot of the branch at 0x44428c, so it runs before the branch lands. Unknown.
  Settling test: find every writer of the driver word at +184 and the configuration option that feeds it (the multi-view mode), then search the AMD R3xx and R5xx references and the Linux and X.Org register tables for offset 0x878 under any name; a match gives the fields a name and grades them inferred, and the mode-to-value table above becomes the evidence for each field.
  Named in no source searched (AMD R3xx and R5xx guides and M56 reference by offset; Linux, Mesa and the three X.Org trees by offset and by name). It sits in the TV-encoder block: xf86-video-ati `radeon_reg.h` names every offset from 0x840 to 0x874 (`TV_HOST_READ_DATA` to `TV_MODULATOR_CNTL2`) and then 0x888 and 0x88c, leaving 0x878 to 0x884 as the unnamed gap, and `Set_MV_Mode` also writes `TV_PRE_DAC_MUX_CNTL` (0x888) and `TV_DAC_CNTL` (0x88c); that block membership is **inferred**, the fields stay unknown.
- **0x87c** in `fglrx_drv.so` (sha256 4f9aef0f): no public name; one of four unnamed words in the TV-encoder block between
  `TV_MODULATOR_CNTL2` (0x874) and `TV_PRE_DAC_MUX_CNTL` (0x888). `Set_MV_Mode` at 0x4441c0 stores at 0x444260 the value
  w0 | (w1 << 2) | (w2 << 4) | (w3 << 6) | (w4 << 8), where w0 to w4 are the words at 0x469180, +4, +8, +12 and +16
  of a data table. `LoadTimingCode` fills that table (stores at 0x444080, 0x4440dc, 0x444114 and 0x444170) and
  picks the contents by the word at +184 of the driver record, which the parsing code at 0x4126a0 to 0x412bc8 sets to
  a standard number from 0 to 5 (from the BIOS TV information block, or from a configured standard name). Established.
  The routine brackets its stores with the TV master control register 0x800 (bits 1:0 set at 0x444204, the saved
  value restored at 0x444384) and with 0x848 and 0x85c, so the word is a per-standard TV encoder parameter. Inferred.
  The field boundaries inside the word are unknown; no public table lists this offset. Tabulating the stores of
  `LoadTimingCode` per standard would split the five table words.
- **0x880** in `fglrx_drv.so` (sha256 4f9aef0f): no public name; the next unnamed word of the TV-encoder block.
  `Set_MV_Mode` at 0x4441c0 stores at 0x444300 one of four constants chosen by the TV standard number at +184 of the
  driver record: 0x4d8d3030 for standards 1 and 4, 0x3f7f382d for 3, 5 and any other value, and for 0 and 2 either 0x4d8d382d or
  0x4d8d2d2d, according to the byte at +188 (0 or not; the byte is set to 1 at 0x412b6c next to standard 0). Established.
  The constants have a top half of 0x4d8d or 0x3f7f and a low half of 0x3030, 0x382d or 0x2d2d, which fits per-standard
  encoder settings, like its neighbours in the same routine. Inferred. Which bits carry which setting is unknown.
- **0x884** in `fglrx_drv.so` (sha256 4f9aef0f): no public name; the last unnamed word of the TV-encoder block.
  `Set_MV_Mode` stores at 0x444330 one of three 16-bit constants chosen by the TV standard number: 0xb7da for 0 and 2,
  0xb0cf for 1 and 4, 0xb7cf for 3 and 5 (the `ori` instructions at 0x4443d8, 0x4443d0 and 0x44430c). Established.
  The groups {0, 2}, {1, 4} and {3, 5} are the ones 0x880 uses and they split the standards differently from the two groups
  of 0x878, which fits a standard-dependent encoder parameter. Inferred. What each of the two bytes sets is unknown.
- **0x1700** in `fglrx_drv.so` (sha256 4f9aef0f): no public name. Scanning the module for register accesses places its one site in static code at
  0x40ac40, but the store is at 0x40b2bc inside `R200EngineInit` (at 0x40aa40). `sw t3,5888(s1)` writes the word that
  `lw t3,8236(s0)` loads from the driver record at 0x40b2b4. The store sits in the delay slot of the branch at
  0x40b2b8 (`beq s2,s7`, which compares the routine's sixth and third arguments: `move s2,a5` at 0x40b0c4, `move s7,a2`
  at 0x40b0b8), so it runs whether or not the branch is taken. s1 is the aperture pointer that 0x40b0b4 loads from +48
  of the driver record. The name `extSECAM_K` at 0x1700 in the Radeon driver stack header 6 belongs to the
  video-input register set, not this aperture, so it is not a match. Established.
  The 64-bit GL module also writes 0x1700, with the value 0, in `__R300BltData` (`fglrx_dri64.so` at 0x901660), in the same set-up as a zero write to `FLUSH_1` (0x1704); the public header names `FLUSH_1` to `FLUSH_7` (0x1704 to 0x171c) and nothing at 0x1700.
  The 32-bit GL module (`fglrx_dri.so`, sha256 f455f9d5) has the header 0x5c0 for this offset at 30 sites; at 0x8a2390 the zero data word is at 0x8a238c, inside a 2D-engine packet that also carries the `DST_OFFSET` and `DP_GUI_MASTER_CNTL` headers (0x501 and 0x51b). So 0x1700 is a flush-style trigger slot written with zero ahead of `FLUSH_1`. Inferred.
- **0x26ac** in `fglrx_drv.so` (sha256 4f9aef0f): no shipped software or published source depends on this register for the
  R300 or R350 boards. `FGLInitCP` at 0x42c4c0 (720 bytes) reads the word at 0x42c640, ORs 0x110 into it (bits 8 and 4)
  and writes it back at 0x42c648, then runs a sync, only when the word at +160 of the record in s3 equals 8, 47 or 49
  (compares at 0x42c620, 0x42c628 and 0x42c638). The R300 and R350 boards carry chip codes 44, 45 and 52
  ([x-driver-functions.md](../../software/xsgi/x-driver-functions.md)), which skip the write. Routes tried: the same offset in every other binary's access sites (none),
  the header constant 0x9ab in `fglrx_dri.so` and `fglrx_dri64.so` (none), AMD's R3xx register table (no entry
  at or near 0x26ac) and the public radeon register headers (no name). Established.
- **0x6c** in `fglrx_drv.so` (sha256 4f9aef0f): the DDC line register of the monitor port numbered 4. `R200DisplayDDCConnected`
  at 0x411300 maps its port argument 1, 2, 3 or 4 to the register offset 0x68, 0x64, 0x60 or 0x6c (constants at
  0x4116c4, 0x4116d0, 0x4116dc and 0x411410) and keeps it at +416 of the driver record. For port 4 it clears bits 1:0
  (0x411438), clears bit 17 and bit 16 in turn (0x411460, 0x411488) with waits of 13000 and 15000, samples bit 9
  (0x4114c8) up to five times, and on a hit sets bit 16 and bit 17 and clears bit 16 again (0x411534, 0x411558, 0x411580)
  before it calls the helper at 0x411590 with the word at +412 of the record. Established.
  The public headers give this offset two names, `GPIO_MONIDB` and `GPIO_CRT2_DDC`, which are aliases for one register,
  and place the data bits at 1:0, the input bits at 9:8 and the output enables at 17:16 (`radeon_reg.h` of xf86-video-ati). The sequence is a bit-banged DDC probe. Inferred.
- **0x774** in `fglrx_drv.so` (sha256 4f9aef0f): the scratch write-back address, `SCRATCH_ADDR` in AMD's guide. `r200_EnableTimeStampWriteBack`
  at 0x42c200 (32 bytes) stores the low 32 bits of the 8-byte word at +40 of its second argument at 0x42c204 and issues
  a `sync` at 0x42c208. Established. That the word is the bus address of the page the chip copies scratch values to comes from AMD's R5xx guide, a later chip: inferred for this one.
- **0x770** in `fglrx_drv.so` (sha256 4f9aef0f): the scratch update mask, `SCRATCH_UMSK` in AMD's guide. The same routine at 0x42c200
  stores 0x3f at 0x42c210, after the address store, and syncs again at 0x42c214, which enables the write-back of the low six scratch registers. Established.
  That six bits cover scratch registers 0 to 5 is the layout of AMD's R5xx guide, a later chip: inferred for this one.

## Bit layouts

This section records the bit layouts of the registers the shipped kernel object and X module reach, where a layout
can be stated. [generated/c/display.h](../../generated/c/display.h) carries the same layouts in the shared decode-header form, and
A consistency check in the shared tools checkout compares the header with this section row by row, so
a change to either side fails the check until the other follows.

Clearance: this section has not had the independent evidence review this repository's datasheet process asks for,
so nothing here is cleared yet.

How the layouts were derived and graded:

- Bit positions and names come from the public Linux radeon headers (`r100d.h`, `r300d.h`, `radeon_reg.h`,
  `r300_reg.h`) and Mesa's `r300_reg.h`, at the pins of the `references/code/linux/` and `references/code/mesa/` submodules. These describe public
  chips. They show what a public R3xx does, not what this board does.
- The shipped objects were then read at the sites listed in the sections above. Where the code touches a bit and the
  mask or value it uses agrees with the public layout, the field is **established** as what the code does with that
  bit; what the bit means in this chip is a software expectation unless an AMD document for the chip lists it. Where
  only the public layout describes a field, it is **inferred**. Fields that neither source describes are not listed, and are called out as
  unknown below.
- Every register here is a 32-bit word in the 64 KB register aperture. Reset values were not observed. The AMD R3xx
  guide's default column gives `GB_ENABLE`, `GB_MSPOS0`, `GB_MSPOS1` and `GB_TILE_CONFIG` a reset value, which is
  **established** for this chip. The ring registers and `CP_ME_CNTL` take their defaults from the R5xx acceleration
  guide, a later chip, so those are **inferred** ([board-attachment.md](board-attachment.md)). Every other register is
  **unknown** at reset. Access directions are those the code uses, widened to read-write for control registers the
  public headers treat as read-write.
- The grade on a register line in the header is the grade of the name bound to the offset, not of the access. The
  access (the shipped code reads or writes the offset) is established in the sections above for every register
  listed. A register line is **established** where the AMD R3xx register guide, which is for this chip family,
  gives the same name, offset and layout: `GB_ENABLE`, `GB_MSPOS0`, `GB_MSPOS1`, `GB_TILE_CONFIG`, `GA_SOFT_RESET` and
  `VAP_CNTL_STATUS`. It is also established, as a statement of what the code does, for the ten registers the shipped
  code only copies whole between a saved record and the register, with both routines read in full and no bit tested:
  0x200, 0x204, 0x208, 0x20c, 0x27c, 0x540, 0x950, 0x9c0, 0xc40 and 0xd60. For those ten the name is the public header's
  and what the register means in this chip is a software expectation. Every other register line is **inferred**: the
  name comes from public headers of other chips, or from the offset alone.
- The 0x294 word has no public name. The block name `unnamed_0294` is a label chosen here.
- Where `r100d.h` and `r300d.h` disagree on a bit name (bit 2 of the soft-reset and bit 20 of the engine status are
  the older chips' setup-engine bits and the R300's vertex-engine bits), the field is named for the position
  (`geometry`) and graded inferred.

| Register | Offset | Access | Public name |
|---|---|---|---|
| `VOYAGER.clock_cntl_index` | 0x8 | rw32 | `CLOCK_CNTL_INDEX` |
| `VOYAGER.clock_cntl_data` | 0xc | rw32 | `CLOCK_CNTL_DATA` |
| `VOYAGER.bios_6_scratch` | 0x28 | rw32 | `BIOS_6_SCRATCH` |
| `VOYAGER.gen_int_cntl` | 0x40 | rw32 | `GEN_INT_CNTL` |
| `VOYAGER.gen_int_status` | 0x44 | rw32 | `GEN_INT_STATUS` |
| `VOYAGER.crtc_gen_cntl` | 0x50 | rw32 | `CRTC_GEN_CNTL` |
| `VOYAGER.dac_cntl` | 0x58 | rw32 | `DAC_CNTL` |
| `VOYAGER.crtc_status` | 0x5c | r32 | `CRTC_STATUS` |
| `VOYAGER.dac_cntl2` | 0x7c | rw32 | `DAC_CNTL2` |
| `VOYAGER.config_xstrap` | 0xe4 | r32 | `CONFIG_XSTRAP` |
| `VOYAGER.rbbm_soft_reset` | 0xf0 | rw32 | `RBBM_SOFT_RESET` |
| `VOYAGER.mc_fb_location` | 0x148 | rw32 | `MC_FB_LOCATION` |
| `VOYAGER.mc_status` | 0x150 | r32 | `MC_STATUS` |
| `VOYAGER.crtc_offset_cntl` | 0x228 | rw32 | `CRTC_OFFSET_CNTL` |
| `VOYAGER.display_base_addr` | 0x23c | rw32 | `DISPLAY_BASE_ADDR` |
| `VOYAGER.fp2_gen_cntl` | 0x288 | rw32 | `FP2_GEN_CNTL` |
| `VOYAGER.unnamed_0294` | 0x294 | rw32 | none |
| `VOYAGER.crtc2_gen_cntl` | 0x3f8 | rw32 | `CRTC2_GEN_CNTL` |
| `VOYAGER.ov0_scale_cntl` | 0x420 | rw32 | `OV0_SCALE_CNTL` |
| `VOYAGER.cp_rb_base` | 0x700 | rw32 | `CP_RB_BASE` |
| `VOYAGER.cp_rb_cntl` | 0x704 | rw32 | `CP_RB_CNTL` |
| `VOYAGER.cp_rb_rptr_addr` | 0x70c | rw32 | `CP_RB_RPTR_ADDR` |
| `VOYAGER.cp_rb_wptr_delay` | 0x718 | rw32 | `CP_RB_WPTR_DELAY` |
| `VOYAGER.cp_csq_cntl` | 0x740 | rw32 | `CP_CSQ_CNTL` |
| `VOYAGER.cp_stat` | 0x7c0 | r32 | `CP_STAT` |
| `VOYAGER.cp_me_cntl` | 0x7d0 | rw32 | `CP_ME_CNTL` |
| `VOYAGER.cp_me_ram_addr` | 0x7d4 | rw32 | `CP_ME_RAM_ADDR` |
| `VOYAGER.cp_me_ram_datah` | 0x7dc | rw32 | `CP_ME_RAM_DATAH` |
| `VOYAGER.cp_me_ram_datal` | 0x7e0 | rw32 | `CP_ME_RAM_DATAL` |
| `VOYAGER.tv_master_cntl` | 0x800 | rw32 | `TV_MASTER_CNTL` |
| `VOYAGER.rbbm_status` | 0xe40 | r32 | `RBBM_STATUS` |
| `VOYAGER.rb2d_dstcache_ctlstat` | 0x342c | rw32 | `RB2D_DSTCACHE_CTLSTAT` |
| `VOYAGER.gb_tile_config` | 0x4018 | rw32 | `GB_TILE_CONFIG` |
| `VOYAGER.ga_soft_reset` | 0x429c | rw32 | `GA_SOFT_RESET` |

### `VOYAGER.clock_cntl_index` at 0x8

PLL index. Code access: read and write 4, plus a byte store to the top lane (offset 0xb).

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.clock_cntl_index.pll_div_sel` | 9:8 | inferred | public header only |
| `VOYAGER.clock_cntl_index.pll_wr_en` | 7:7 | established | set around a PLL data write, cleared afterwards |
| `VOYAGER.clock_cntl_index.pll_addr` | 5:0 | established | index masked to six bits by the X module and the kernel helper |

### `VOYAGER.clock_cntl_data` at 0xc

PLL data. Code access: read and write 4; whole-word data, no fields defined.

No fields are defined; the word is data.

### `VOYAGER.bios_6_scratch` at 0x28

Firmware scratch word 6. Code access: read 4 in the kernel object.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.bios_6_scratch.board_probe` | 13:13 | established | tested by the kernel object before it marks a workstation board; meaning unknown |

### `VOYAGER.gen_int_cntl` at 0x40

General interrupt enables. Code access: read and write 4; stored zero at attach.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.gen_int_cntl.viddma` | 31:31 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.guidma` | 30:30 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.dvi_i2c_int` | 29:29 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.hdcp_authorized_int` | 28:28 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.geyserville` | 27:27 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.sw_int_en` | 25:25 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.viph_int_en` | 24:24 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.gui_idle` | 19:19 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.i2c_int_en` | 17:17 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.dma_viph3_int_en` | 15:15 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.dma_viph2_int_en` | 14:14 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.dma_viph1_int_en` | 13:13 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.dma_viph0_int_en` | 12:12 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.vsync_diff_over_limit` | 11:11 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.fp2_detect` | 10:10 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.crtc2_vblank` | 9:9 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.snapshot2` | 7:7 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.crtc2_vsync` | 6:6 | established | cleared by the interrupt routine (mask 0xffffffbb) |
| `VOYAGER.gen_int_cntl.crtc2_vline` | 5:5 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.fp_detect` | 4:4 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.snapshot` | 3:3 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.crtc_vsync` | 2:2 | established | cleared by the interrupt routine (mask 0xffffffbb) |
| `VOYAGER.gen_int_cntl.crtc_vline` | 1:1 | inferred | public headers only |
| `VOYAGER.gen_int_cntl.crtc_vblank` | 0:0 | established | set by the vertical-blank enable path |

### `VOYAGER.gen_int_status` at 0x44

General interrupt status and acknowledge. Code access: read and write 4; writing a set bit acknowledges it.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.gen_int_status.viddma_stat` | 31:31 | inferred | public headers only |
| `VOYAGER.gen_int_status.guidma_stat` | 30:30 | inferred | public headers only |
| `VOYAGER.gen_int_status.dvi_i2c_int_stat` | 29:29 | inferred | public headers only |
| `VOYAGER.gen_int_status.hdcp_authorized_int_stat` | 28:28 | inferred | public headers only |
| `VOYAGER.gen_int_status.geyserville_stat` | 27:27 | inferred | public headers only |
| `VOYAGER.gen_int_status.sw_int_set` | 26:26 | inferred | public headers only |
| `VOYAGER.gen_int_status.sw_int` | 25:25 | established | `r200_RegisterRingBufferLocation` stores 0x2000000 to the status word (store at 0x42c044); the public layout has the software-interrupt acknowledge at that bit |
| `VOYAGER.gen_int_status.viph_int` | 24:24 | inferred | public headers only |
| `VOYAGER.gen_int_status.gui_idle_stat` | 19:19 | inferred | public headers only |
| `VOYAGER.gen_int_status.i2c_int` | 17:17 | inferred | public headers only |
| `VOYAGER.gen_int_status.dma_viph3_int` | 15:15 | inferred | public headers only |
| `VOYAGER.gen_int_status.dma_viph2_int` | 14:14 | inferred | public headers only |
| `VOYAGER.gen_int_status.dma_viph1_int` | 13:13 | inferred | public headers only |
| `VOYAGER.gen_int_status.dma_viph0_int` | 12:12 | inferred | public headers only |
| `VOYAGER.gen_int_status.vsync_diff_over_limit_stat` | 11:11 | inferred | public headers only |
| `VOYAGER.gen_int_status.fp2_detect_stat` | 10:10 | inferred | public headers only |
| `VOYAGER.gen_int_status.crtc2_vblank_stat` | 9:9 | inferred | public headers only |
| `VOYAGER.gen_int_status.cap0_int_active` | 8:8 | inferred | public headers only |
| `VOYAGER.gen_int_status.snapshot2_stat` | 7:7 | inferred | public headers only |
| `VOYAGER.gen_int_status.crtc2_vsync_stat` | 6:6 | established | X module waits on it, acknowledges by writing 0x40 |
| `VOYAGER.gen_int_status.crtc2_vline_stat` | 5:5 | inferred | public headers only |
| `VOYAGER.gen_int_status.fp_detect_stat` | 4:4 | inferred | public headers only |
| `VOYAGER.gen_int_status.snapshot_stat` | 3:3 | inferred | public headers only |
| `VOYAGER.gen_int_status.crtc_vsync_stat` | 2:2 | established | tested, acknowledged by writing 4 |
| `VOYAGER.gen_int_status.crtc_vline_stat` | 1:1 | inferred | public headers only |
| `VOYAGER.gen_int_status.crtc_vblank_stat` | 0:0 | established | tested and acknowledged by the vblank handler |

### `VOYAGER.crtc_gen_cntl` at 0x50

First CRTC general control. Code access: read and write 4.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.crtc_gen_cntl.crtc_disp_req_en_b` | 26:26 | established | the option ROM init routine at 0x9356 sets it (whole body read); the public layout has the display-request disable at that bit |
| `VOYAGER.crtc_gen_cntl.crtc_en` | 25:25 | established | cleared at attach (mask 0xfdfeffff) |
| `VOYAGER.crtc_gen_cntl.crtc_ext_disp_en` | 24:24 | inferred | public headers only |
| `VOYAGER.crtc_gen_cntl.crtc_cur_mode` | 22:20 | inferred | public headers only |
| `VOYAGER.crtc_gen_cntl.crtc_vstat_mode` | 18:17 | inferred | public headers only |
| `VOYAGER.crtc_gen_cntl.crtc_cur_en` | 16:16 | established | cleared at attach (mask 0xfdfeffff) |
| `VOYAGER.crtc_gen_cntl.crtc_icon_en` | 15:15 | inferred | public headers only |
| `VOYAGER.crtc_gen_cntl.crtc_pix_width` | 11:8 | inferred | public headers only |
| `VOYAGER.crtc_gen_cntl.crtc_c_sync_en` | 4:4 | inferred | public headers only |
| `VOYAGER.crtc_gen_cntl.crtc_interlace_en` | 1:1 | inferred | public headers only |
| `VOYAGER.crtc_gen_cntl.crtc_dbl_scan_en` | 0:0 | inferred | public headers only |

### `VOYAGER.dac_cntl` at 0x58

Primary DAC control. Code access: read and write 4; the gamma routine also clears bit 14, which no public header names.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.dac_cntl.dac_mask_all` | 31:24 | inferred | public header only |
| `VOYAGER.dac_cntl.dac_pdwn` | 15:15 | inferred | public header only |
| `VOYAGER.dac_cntl.dac_vga_adr_en` | 13:13 | inferred | public header only |
| `VOYAGER.dac_cntl.dac_8bit_en` | 8:8 | established | ORed in (0x100) by the gamma routine |
| `VOYAGER.dac_cntl.dac_cmp_en` | 3:3 | inferred | public header only |
| `VOYAGER.dac_cntl.dac_blanking` | 2:2 | inferred | public header only |
| `VOYAGER.dac_cntl.dac_range_cntl` | 1:0 | inferred | public header only |

### `VOYAGER.crtc_status` at 0x5c

First CRTC status. Code access: read 4 and write 4 in the tables.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.crtc_status.crtc_vblank_cur` | 0:0 | established | overlay routine polls it with no counter |

### `VOYAGER.dac_cntl2` at 0x7c

Second DAC control. Code access: read and write 4.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.dac_cntl2.dac2_cmp_en` | 7:7 | inferred | public header only |
| `VOYAGER.dac_cntl2.dac2_palette_acc_ctl` | 5:5 | established | set and cleared around palette programming by the gamma routine |
| `VOYAGER.dac_cntl2.dac2_dac2_clk_sel` | 1:1 | inferred | public header only |
| `VOYAGER.dac_cntl2.dac2_dac_clk_sel` | 0:0 | inferred | public header only |

### `VOYAGER.config_xstrap` at 0xe4

Strap bits. Code access: read 4.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.config_xstrap.board_strap` | 27:27 | established | tested by the kernel object before it marks a workstation board; meaning unknown |

### `VOYAGER.rbbm_soft_reset` at 0xf0

Engine soft reset. Code access: write 0x79, read back, write 0, read back.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.rbbm_soft_reset.soft_reset_idct` | 14:14 | inferred | public headers only |
| `VOYAGER.rbbm_soft_reset.soft_reset_ga` | 13:13 | inferred | public headers only |
| `VOYAGER.rbbm_soft_reset.soft_reset_cg` | 12:12 | inferred | public headers only |
| `VOYAGER.rbbm_soft_reset.soft_reset_disp` | 11:11 | inferred | public headers only |
| `VOYAGER.rbbm_soft_reset.soft_reset_vip` | 10:10 | inferred | public headers only |
| `VOYAGER.rbbm_soft_reset.soft_reset_aic` | 9:9 | inferred | public headers only |
| `VOYAGER.rbbm_soft_reset.soft_reset_mc` | 8:8 | inferred | public headers only |
| `VOYAGER.rbbm_soft_reset.soft_reset_hdp` | 7:7 | inferred | public headers only |
| `VOYAGER.rbbm_soft_reset.soft_reset_rb` | 6:6 | established | part of the 0x79 pulse written by the engine reset routine |
| `VOYAGER.rbbm_soft_reset.soft_reset_e2` | 5:5 | established | part of the 0x79 pulse written by the engine reset routine |
| `VOYAGER.rbbm_soft_reset.soft_reset_pp` | 4:4 | established | part of the 0x79 pulse written by the engine reset routine |
| `VOYAGER.rbbm_soft_reset.soft_reset_re` | 3:3 | established | part of the 0x79 pulse written by the engine reset routine |
| `VOYAGER.rbbm_soft_reset.soft_reset_geometry` | 2:2 | inferred | public headers only |
| `VOYAGER.rbbm_soft_reset.soft_reset_hi` | 1:1 | inferred | public headers only |
| `VOYAGER.rbbm_soft_reset.soft_reset_cp` | 0:0 | established | part of the 0x79 pulse written by the engine reset routine |

### `VOYAGER.mc_fb_location` at 0x148

Frame-buffer location word. The public tables name this offset `MC_FB_LOCATION` and also `MEM_ADDR_CONFIG` (the conflict in the access table), so the name is a label for the offset. Code access: write 4 by the engine start-up routine, first 0xffff0000, then the start and top of the frame buffer packed in two halves.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.mc_fb_location.mc_fb_top` | 31:16 | inferred | high half of the packed word the engine start-up writes; public header layout |
| `VOYAGER.mc_fb_location.mc_fb_start` | 15:0 | inferred | low half of the packed word the engine start-up writes; public header layout |

### `VOYAGER.mc_status` at 0x150

Memory controller status. Code access: read 4; the idle-bit choice depends on a chip-class word in the driver record.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.mc_status.mc_idle_r300` | 4:4 | established | waited on for the R300-class records |
| `VOYAGER.mc_status.mc_idle` | 2:2 | established | waited on for chips below the R300 value in the driver record |

### `VOYAGER.crtc_offset_cntl` at 0x228

First CRTC offset control. Code access: read and write 4.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.crtc_offset_cntl.stereo_aux` | 20:20 | inferred | set and cleared together with bit 17; no public header names bit 20 |
| `VOYAGER.crtc_offset_cntl.crtc_stereo_offset_en` | 17:17 | established | set and cleared with bit 20 by the kernel stereo routine |
| `VOYAGER.crtc_offset_cntl.crtc_offset_flip_cntl` | 16:16 | inferred | public header only |
| `VOYAGER.crtc_offset_cntl.crtc_tile_en` | 15:15 | inferred | public header only |

### `VOYAGER.display_base_addr` at 0x23c

First display base address, written by the engine start-up routine with the low word of a driver doubleword. Code access: write 4. The public header defines no bits.

### `VOYAGER.fp2_gen_cntl` at 0x288

Second flat-panel and DVO control. Code access: read and write 4.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.fp2_gen_cntl.fp2_dvo_en` | 25:25 | established | cleared with mask 0xfdffffff on one chip class |

### `VOYAGER.unnamed_0294` at 0x294

Stereo field word (no public name). Code access: read and write 4 in both objects.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.unnamed_0294.stereo_sel` | 13:12 | established | set and cleared as a pair by the kernel and X module; meaning inferred |
| `VOYAGER.unnamed_0294.mode_nibble` | 3:0 | inferred | X module loads the low nibble of an argument; meaning not traced |

### `VOYAGER.crtc2_gen_cntl` at 0x3f8

Second CRTC general control. Code access: read and write 4.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.crtc2_gen_cntl.crtc2_vsync_dis` | 29:29 | inferred | public headers only |
| `VOYAGER.crtc2_gen_cntl.crtc2_hsync_dis` | 28:28 | inferred | public headers only |
| `VOYAGER.crtc2_gen_cntl.crtc2_c_sync_en` | 27:27 | inferred | public headers only |
| `VOYAGER.crtc2_gen_cntl.crtc2_disp_req_en_b` | 26:26 | inferred | public headers only |
| `VOYAGER.crtc2_gen_cntl.crtc2_en` | 25:25 | established | cleared at attach (mask 0xfdfeffff) |
| `VOYAGER.crtc2_gen_cntl.crtc2_display_dis` | 23:23 | inferred | public headers only |
| `VOYAGER.crtc2_gen_cntl.crtc2_cur_mode` | 22:20 | inferred | public headers only |
| `VOYAGER.crtc2_gen_cntl.crtc2_cur_en` | 16:16 | established | cleared at attach (mask 0xfdfeffff) |
| `VOYAGER.crtc2_gen_cntl.crtc2_icon_en` | 15:15 | inferred | public headers only |
| `VOYAGER.crtc2_gen_cntl.crtc2_pix_width` | 11:8 | inferred | public headers only |
| `VOYAGER.crtc2_gen_cntl.crt2_on` | 7:7 | inferred | public headers only |
| `VOYAGER.crtc2_gen_cntl.crtc2_vsync_tristate` | 6:6 | inferred | public headers only |
| `VOYAGER.crtc2_gen_cntl.crtc2_hsync_tristate` | 5:5 | inferred | public headers only |
| `VOYAGER.crtc2_gen_cntl.crtc2_sync_tristate` | 4:4 | inferred | public headers only |
| `VOYAGER.crtc2_gen_cntl.crtc2_interlace_en` | 1:1 | inferred | public headers only |
| `VOYAGER.crtc2_gen_cntl.crtc2_dbl_scan_en` | 0:0 | inferred | public headers only |

### `VOYAGER.ov0_scale_cntl` at 0x420

Overlay scaler control. Code access: read and write 4.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.ov0_scale_cntl.ov0_soft_reset` | 31:31 | inferred | public header only |
| `VOYAGER.ov0_scale_cntl.ov0_overlay_en` | 30:30 | established | cleared with mask 0xbfffffff when the overlay is hidden |
| `VOYAGER.ov0_scale_cntl.ov0_int_emu` | 29:29 | inferred | public header only |
| `VOYAGER.ov0_scale_cntl.ov0_lin_trans_bypass` | 28:28 | inferred | public header only |
| `VOYAGER.ov0_scale_cntl.ov0_bandwidth` | 26:26 | inferred | public header only |
| `VOYAGER.ov0_scale_cntl.ov0_double_buffer_regs` | 24:24 | inferred | public header only |
| `VOYAGER.ov0_scale_cntl.ov0_burst_per_plane` | 22:16 | inferred | public header only |
| `VOYAGER.ov0_scale_cntl.ov0_crtc_sel` | 14:14 | inferred | public header only |
| `VOYAGER.ov0_scale_cntl.ov0_adaptive_deint` | 12:12 | inferred | public header only |
| `VOYAGER.ov0_scale_cntl.ov0_surface_format` | 11:8 | inferred | public header only |
| `VOYAGER.ov0_scale_cntl.ov0_gamma_sel` | 7:5 | inferred | public header only |
| `VOYAGER.ov0_scale_cntl.ov0_signed_uv` | 4:4 | inferred | public header only |
| `VOYAGER.ov0_scale_cntl.ov0_vert_pick_nearest` | 3:3 | inferred | public header only |
| `VOYAGER.ov0_scale_cntl.ov0_horz_pick_nearest` | 2:2 | inferred | public header only |
| `VOYAGER.ov0_scale_cntl.ov0_no_read_behind_scan` | 1:1 | inferred | public header only |

### `VOYAGER.cp_rb_base` at 0x700

Command processor ring base address, written with the low word of a driver doubleword. Code access: write 4. The public header defines no bits.

### `VOYAGER.cp_rb_cntl` at 0x704

Command processor ring control. Code access: read and write 4, as a read-modify-write that sets the size, block size and fetch fields and clears the write-back suppression bit.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.cp_rb_cntl.rb_no_update` | 27:27 | established | cleared by the read-pointer write-back routine, so the pointer is written to memory |
| `VOYAGER.cp_rb_cntl.max_fetch` | 19:18 | established | set from a driver field by the ring-location routine |
| `VOYAGER.cp_rb_cntl.buf_swap` | 17:16 | established | kept by the ring-location routine; its value is set elsewhere |
| `VOYAGER.cp_rb_cntl.rb_blksz` | 13:8 | established | set to 0x3f by the ring-location routine |
| `VOYAGER.cp_rb_cntl.rb_bufsz` | 5:0 | established | set to the base-2 log of the ring size by the ring-location routine |

### `VOYAGER.cp_rb_rptr_addr` at 0x70c

Address the command processor writes its ring read pointer to. Code access: write 4, a driver address plus 512. The public header defines no bits.

### `VOYAGER.cp_rb_wptr_delay` at 0x718

Ring write-pointer delay. Code access: read and write 4; the ring-location routine keeps the top four bits and replaces the rest. The public headers give the timer and limit fields different positions, so no field is listed.

### `VOYAGER.cp_csq_cntl` at 0x740

Command processor queue control. Code access: write 4 (zero, by the engine reset) and read-modify-write of the top four bits (by the operation-mode routine, which the stream start passes 8).

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.cp_csq_cntl.csq_mode` | 31:28 | established | set by the operation-mode routine and cleared by the engine reset |
| `VOYAGER.cp_csq_cntl.csq_cnt_indirect` | 15:8 | inferred | cleared with the rest of the word by the engine reset; public header layout |
| `VOYAGER.cp_csq_cntl.csq_cnt_primary` | 7:0 | inferred | cleared with the rest of the word by the engine reset; public header layout |

### `VOYAGER.cp_stat` at 0x7c0

Command processor status. Code access: read 4.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.cp_stat.cp_busy` | 31:31 | inferred | public headers only |
| `VOYAGER.cp_stat.cmdstrm_busy` | 30:30 | established | polled until clear before the engine reset |
| `VOYAGER.cp_stat.viddma_busy` | 29:29 | inferred | public headers only |
| `VOYAGER.cp_stat.guidma_busy` | 28:28 | inferred | public headers only |
| `VOYAGER.cp_stat.csq_indirect2_busy` | 15:15 | inferred | public headers only |
| `VOYAGER.cp_stat.csf_indirect2_busy` | 14:14 | inferred | public headers only |
| `VOYAGER.cp_stat.csi_busy` | 13:13 | inferred | public headers only |
| `VOYAGER.cp_stat.csq_indirect_busy` | 12:12 | inferred | public headers only |
| `VOYAGER.cp_stat.csq_primary_busy` | 11:11 | inferred | public headers only |
| `VOYAGER.cp_stat.csf_indirect_busy` | 10:10 | inferred | public headers only |
| `VOYAGER.cp_stat.csf_primary_busy` | 9:9 | inferred | public headers only |
| `VOYAGER.cp_stat.rciu_busy` | 3:3 | inferred | public headers only |
| `VOYAGER.cp_stat.rsiu_busy` | 2:2 | inferred | public headers only |
| `VOYAGER.cp_stat.mwu_busy` | 1:1 | inferred | public headers only |
| `VOYAGER.cp_stat.mru_busy` | 0:0 | inferred | public headers only |

### `VOYAGER.cp_me_cntl` at 0x7d0

Microengine control, written 0x401f0000 by the microcode loader before the table is written. Code access: write 4. The field meanings come from a later part's guide, so none is listed.

### `VOYAGER.cp_me_ram_addr` at 0x7d4

Microengine RAM write address, written zero by the microcode loader. Code access: write 4. The public header defines no bits.

### `VOYAGER.cp_me_ram_datah` at 0x7dc

Microengine RAM data, high word, written first for each table entry. Code access: write 4. The public header defines no bits.

### `VOYAGER.cp_me_ram_datal` at 0x7e0

Microengine RAM data, low word, written second for each table entry. Code access: write 4. The public header defines no bits.

### `VOYAGER.tv_master_cntl` at 0x800

TV encoder master control. Code access: read and write 4. The timing save routine (`SaveTimingCode`) stores 0x80000680 (0x4400fc), reads it back and rewrites it with bit 4 cleared and bit 0 set (the mask 0xffffffee and the or-in of 1, store at 0x440134): **established**, re-read from the routine's stores and constants. The restore routine writes it back; see [x-video-driver.md](../../software/xsgi/x-video-driver.md). The public header names only bit 30, which the code does not touch, so no field is listed.

### `VOYAGER.rbbm_status` at 0xe40

Engine status. Code access: read 4.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.rbbm_status.gui_active` | 31:31 | established | polled until clear |
| `VOYAGER.rbbm_status.cba2d_busy` | 27:27 | inferred | public headers only |
| `VOYAGER.rbbm_status.ga_busy` | 26:26 | inferred | public headers only |
| `VOYAGER.rbbm_status.tim_busy` | 25:25 | inferred | public headers only |
| `VOYAGER.rbbm_status.pb_busy` | 24:24 | inferred | public headers only |
| `VOYAGER.rbbm_status.tdm_busy` | 23:23 | inferred | public headers only |
| `VOYAGER.rbbm_status.tam_busy` | 22:22 | inferred | public headers only |
| `VOYAGER.rbbm_status.re_busy` | 21:21 | inferred | public headers only |
| `VOYAGER.rbbm_status.geometry_busy` | 20:20 | inferred | public headers only |
| `VOYAGER.rbbm_status.rb3d_busy` | 19:19 | inferred | public headers only |
| `VOYAGER.rbbm_status.rb2d_busy` | 18:18 | inferred | public headers only |
| `VOYAGER.rbbm_status.e2_busy` | 17:17 | inferred | public headers only |
| `VOYAGER.rbbm_status.cp_cmdstrm_busy` | 16:16 | inferred | public headers only |
| `VOYAGER.rbbm_status.eng_ev_busy` | 15:15 | inferred | public headers only |
| `VOYAGER.rbbm_status.cf_pipe_busy` | 14:14 | inferred | public headers only |
| `VOYAGER.rbbm_status.cfrq_in_rtbuf` | 13:13 | inferred | public headers only |
| `VOYAGER.rbbm_status.cprq_in_rtbuf` | 12:12 | inferred | public headers only |
| `VOYAGER.rbbm_status.hirq_in_rtbuf` | 11:11 | inferred | public headers only |
| `VOYAGER.rbbm_status.cfrq_on_rbb` | 10:10 | inferred | public headers only |
| `VOYAGER.rbbm_status.cprq_on_rbb` | 9:9 | inferred | public headers only |
| `VOYAGER.rbbm_status.hirq_on_rbb` | 8:8 | inferred | public headers only |
| `VOYAGER.rbbm_status.cmdfifo_avail` | 6:0 | established | masked with 0x7f and compared with a requested entry count |

### `VOYAGER.rb2d_dstcache_ctlstat` at 0x342c

2D destination cache control and status. Code access: read and write 4.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.rb2d_dstcache_ctlstat.dc_busy` | 31:31 | established | polled until clear |
| `VOYAGER.rb2d_dstcache_ctlstat.dc_free` | 3:2 | established | upper bits of the 0xf written by the engine flush routine |
| `VOYAGER.rb2d_dstcache_ctlstat.dc_flush` | 1:0 | established | low bits of the 0xf written by the engine flush routine |

### `VOYAGER.gb_tile_config` at 0x4018

Tile and pipe configuration. Code access: write 4 (twice).

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.gb_tile_config.tile_size` | 5:4 | established | value 1 in 0x17 |
| `VOYAGER.gb_tile_config.pipe_count` | 3:1 | established | value 3 in 0x17 |
| `VOYAGER.gb_tile_config.enable` | 0:0 | established | value 0x17 written at attach |

### `VOYAGER.ga_soft_reset` at 0x429c

Setup engine soft reset. Code access: write 4.

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.ga_soft_reset.soft_reset_count` | 15:0 | established | the AMD R3xx register guide defines the count in bits 15:0 (default 256); the driver writes 1024 |

### Registers listed without a full layout

These registers have a register line in the header because the shipped code reaches them at the sites the access
table and the option ROM chapter cite. Only `mc_agp_location` and `surface_cntl` carry fields. The name of 0x30 is
disputed between the older `BUS_CNTL` and a later part's `PCIE_INDEX`, so it has no register line yet
([the register match](amd-register-match.md) names the test). The 0xf18 word is not listed either.

| Register | Offset | Access | Public name |
|---|---|---|---|
| `VOYAGER.bios_4_scratch` | 0x20 | rw32 | `BIOS_4_SCRATCH` |
| `VOYAGER.bios_5_scratch` | 0x24 | rw32 | `BIOS_5_SCRATCH` |
| `VOYAGER.bios_7_scratch` | 0x2c | rw32 | `BIOS_7_SCRATCH` |
| `VOYAGER.config_memsize` | 0xf8 | rw32 | `CONFIG_MEMSIZE` |
| `VOYAGER.mem_cntl` | 0x140 | rw32 | `MEM_CNTL` |
| `VOYAGER.mc_agp_location` | 0x14c | rw32 | `MC_AGP_LOCATION` |
| `VOYAGER.agp_base` | 0x170 | rw32 | `AGP_BASE` |
| `VOYAGER.unnamed_0178` | 0x178 | rw32 | none |
| `VOYAGER.unnamed_017c` | 0x17c | rw32 | none |
| `VOYAGER.gpiopad_mask` | 0x198 | rw32 | `GPIOPAD_MASK` |
| `VOYAGER.gpiopad_a` | 0x19c | rw32 | `GPIOPAD_A` |
| `VOYAGER.gpiopad_en` | 0x1a0 | rw32 | `GPIOPAD_EN` |
| `VOYAGER.gpiopad_y` | 0x1a4 | r32 | `GPIOPAD_Y` |
| `VOYAGER.unnamed_01a8` | 0x1a8 | rw32 | none |
| `VOYAGER.mdgpio_a` | 0x1ac | rw32 | `MDGPIO_A_REG` |
| `VOYAGER.mdgpio_en` | 0x1b0 | rw32 | `MDGPIO_EN_REG` |
| `VOYAGER.dac_ext_cntl` | 0x280 | rw32 | `DAC_EXT_CNTL` |
| `VOYAGER.unnamed_02e0` | 0x2e0 | rw32 | none |
| `VOYAGER.unnamed_02e4` | 0x2e4 | rw32 | none |
| `VOYAGER.unnamed_02e8` | 0x2e8 | rw32 | none |
| `VOYAGER.surface_cntl` | 0xb00 | rw32 | `SURFACE_CNTL` |
| `VOYAGER.unnamed_0f10` | 0xf10 | r32 | none |
| `VOYAGER.dst_offset` | 0x1404 | w32 | `DST_OFFSET` |
| `VOYAGER.dst_pitch` | 0x1408 | w32 | `DST_PITCH` |
| `VOYAGER.dst_pitch_offset` | 0x142c | w32 | `DST_PITCH_OFFSET` (from the offset alone) |
| `VOYAGER.dst_y_x` | 0x1438 | w32 | `DST_Y_X` |
| `VOYAGER.dp_gui_master_cntl` | 0x146c | w32 | `DP_GUI_MASTER_CNTL` |
| `VOYAGER.dp_brush_frgd_clr` | 0x147c | w32 | `DP_BRUSH_FRGD_CLR` |
| `VOYAGER.dst_width_height` | 0x1598 | w32 | `DST_WIDTH_HEIGHT` |
| `VOYAGER.dp_cntl` | 0x16c0 | w32 | `DP_CNTL` |
| `VOYAGER.dp_write_mask` | 0x16cc | w32 | `DP_WRITE_MASK` |
| `VOYAGER.unnamed_1700` | 0x1700 | w32 | none |

| Field | Bits | Grade | Evidence |
|---|---|---|---|
| `VOYAGER.mc_agp_location.mc_agp_start` | 15:0 | inferred | public layout; the driver writes the aperture start in 64 KB units |
| `VOYAGER.mc_agp_location.mc_agp_top` | 31:16 | inferred | public layout; the driver writes the aperture top in 64 KB units |
| `VOYAGER.surface_cntl.surf_translation_dis` | 8:8 | established | the option ROM mode helper sets bit 8 of the register by an indexed byte write (whole body read); the public layout names that bit |

### Test values

Four values that this page already records are decoded by the header and checked against it: 0x17 written to
`gb_tile_config` at attach (enable, pipe-count field value 3 meaning two pipes, 16-pixel tiles), 0x79 written to
`rbbm_soft_reset` by the engine reset (the CP, RE, PP, E2 and RB resets), 0x3000 as the stereo pair of
`unnamed_0294`, and 0x120000 as the pair of bits the kernel stereo routine ORs into `crtc_offset_cntl` (bit 17 and bit 20).

### What is still unknown, and what would settle it

- **0x26ac.** The write runs only for chip codes 8, 47 and 49, which [x-video-driver.md](../../software/xsgi/x-video-driver.md#chip-code-from-the-pci-device-id) maps to R200, RV250 and RV280: it does not run for the R300 (44) or R350 (52) of the Onyx4, so for the Onyx4 chips this offset is **unknown: no shipped software that runs on them depends on it**. No source names it; the public 2D and rasteriser registers around it are `RE_TOP_LEFT` (0x26c0) and `RE_MISC` (0x26c4).
- **Reset values of every register.** No capture of a board at reset was read. A register dump on a powered board
  before the driver attaches, or the vendor reference for the same chip, would settle them.
- **Meaning of bits `board_probe` (0x28 bit 13) and `board_strap` (0xe4 bit 27).** The kernel object tests them to
  mark a workstation board; no public header defines them. A reference guide for this exact chip or a board with the
  bit forced would settle them. The later M56 guide defines no such bits.
- **Meaning of `stereo_sel` and `mode_nibble` in 0x294, and of `stereo_aux` (0x228 bit 20).** Both objects move the pair
  together with the stereo switch, which says they relate to stereo, not what each value selects. Tracing the
  arguments of the X module's transmitter routine to their callers, or a reference for the compositor stage, would
  settle them.
- **Bit 14 of `dac_cntl`.** The gamma routine clears it; no public header names it. A chip reference would settle it.
- **Whether the older-chip and R300 names for the same bit (setup engine, vertex engine) apply to this part.** They
  differ in the public headers. The chip identity in the driver record, once traced, or the part's own reference
  would settle it.
- **What the value 1024 written to `ga_soft_reset` is for.** AMD's R3xx reference defines the field (bits 15:0, default
  256), so the width is established. Why the driver picks 1024 is inferred: it is above the 0x200 that AMD's R5xx
  guide gives for resetting the 3D pipe, and the code writes no other value.
- **Pipe-count values other than 3** (`rv350`, `r420_3p`, `r420`) and **tile sizes other than 16** are inferred from the public
  headers (the R3xx guide lists values 0 and 3, the R5xx guide adds 6 and 7); the code writes only 0x17.
- **Words written by the loop path of the shader builders.** The fixed program's words are literal (the entries from
  0x462c to 0x49d0). The loop path of `__R300DPSetupShaderBasic` computes its address words per instruction from a mask
  word at +0xee4 of the context (the instruction count is the bit length of the mask), the render target (the counter
  modulo 4) and two base words held on the stack; only the header and target fields were decoded. Tracing the callers
  of the builders for the mask and the base words would settle the rest.
- **Field layout of the TV-encoder words.** The entries for 0x87c, 0x880 and 0x884 give the per-standard constants and
  the standards that share each. The M56 and R5xx references name none of the three offsets, so the bit fields inside
  the words stay open until a table of the encoder's registers is found.

## Not in the tables

- **The compositor I2C engine, 0x2e0, 0x2e4 and 0x2e8.** `fglrxCompositorI2cRegRead` at 0x5738 reaches them
  through the dword accessors by indexes 184 to 186, with the aperture loaded from board record +656 at 0x57a4. The
  trace does not resolve calls made through addresses built with `dsll32` and `dadd`, so these rows are absent
  from `mmio.jsonl`. `radeon_reg.h` names the three `DVI_I2C_CNTL_0`, `DVI_I2C_CNTL_1` and `DVI_I2C_DATA`
  (and, at the same offsets, `DDA_CONFIG`, `DDA_ON_OFF` and `VGA_DDA_CONFIG`; the I2C names fit the code). The
  routine writes the first as (old value AND 0xfbff) OR 0x0aff0327, the second as (old value AND 0xffffff80) OR
  0xff020011, then sets bit 12 of the first and polls its bits 2:0 up to ten times, calling a helper with 2000
  between polls. That layout is the one `radeon_reg.h` gives the
  multimedia I2C registers at 0x90 and 0x94: bits 0, 1 and 2 are done, nack and halt, bit 12 is go, and the
  second word carries a data count, an address count and the enable at bit 17. Inferred, from the layout match.
- **0xf18.** `firegl_addmap` at 0x1bc50 reads the word at 0xf18 of the aperture right after storing its
  address at device record +1000, keeps the high half and stores it at device record +1008. `radeon_reg.h` lists
  0xf18 as `REG_BASE` in the PCI configuration space, which is another address space. Role not decoded. Unknown: the
  read, its location and the high-half keep are established from the disassembly of that routine; the register's meaning is
  not. Next route: find where device record +1008 is used later (the aperture map size or bus address), and search the
  AMD references and the Linux and X.Org tables for offset 0xf18 in the aperture. No REG line until it is named.
- **Calls through the accessor table.** No routine of `fglrx.o` calls `FGLRXReadRegister`,
  `FGLRXWriteRegister`, `FGLRXWriteRegister8` or `FGLRXINPLL` (see above), so the offsets their callers use are
  outside the objects read here.
- **Pointers derived from the aperture.** `firegl_addmap` also stores the aperture plus 0x40 at device record
  +400 and the aperture plus 0x898 at device record +992. Loads through those fields are not resolved.
- **Unresolved sites.** The trace found accesses through a base it knows but with an offset it could not
  trace; `inventory/summary.json` counts them. The X module's routines that take the aperture as a parameter other
  than the two PLL helpers are among them.
- **Base rules match by field offset.** The trace takes any 32-bit load at +48 in `fglrx_drv.so` (and any
  64-bit load at +656 or +1000 in `fglrx.o`) as the aperture base, so a load of another record's field at the same
  displacement would also yield rows. 177 of the 197 offsets in the X module have a public register name (exact,
  common, or a lane of one), which a stray structure field would rarely do; the 9 conflicts and 11 offsets with no
  name are the ones to read first.
- **Aperture size.** The window in the config is 0x10000 bytes, the size of the register BAR the public
  drivers use. An access beyond it is dropped, not counted.
- **Static routines.** The X module's symbol table names only 177 routines; code between two names is read as
  one extent. The row text `static code at ADDR` names such a routine by its start address. Each lies inside the
  extent of the symbol before it: 0x40ac40 in `R200EngineInit`, 0x40d200 in `R200AccelInit`,
  0x40eb00 in `R200DGAInit`, 0x410ec0 in `R200WaitForVerticalSync`, 0x4112c0 in `R200MinBits`, 0x4195c0 in
  `R200PreInit`, 0x41bc00 in `R200ScreenInit`, 0x42eb00 in `vRC6ProgramHTOT_CNTL_EDGE`, 0x437c3c in
  `miRegionBreak`, 0x43d100 in `FIREGL_OverlayCollectUnderlayRegions` and 0x43f4c0 in `QBS_EnableStereo`.

Everything this page leaves open is in [open-questions.md](../../questions/open-questions.md), under "Register accesses".

## Specification registers of the R3xx 3D block

These are the 207 registers of the R3xx 3D block listed in the AMD *Radeon R3xx 3D Register Reference Guide*,
revision 1.0 (25 February 2008, the document named in [sources/INDEX.md](../../references/documents/INDEX.md)). The table in
[inventory/spec-registers.jsonl](../../generated/inventory/spec-registers.jsonl) takes its rows from that guide's register headers
(the `tools/config/inventory-config.json` `spec_registers` block), so the names and page numbers here are the guide's.
The field layouts come from the guide's field tables, read from its text layer; the guide's page numbers are the
printed ones.

Each entry gives the register's role and its fields in the guide's bit ranges. `r300_reg.h` is the Linux radeon
header at the pin in [sources/INDEX.md](../../references/documents/INDEX.md) (`references/code/linux/`, commit d89e1d18), read from the upstream file
at that commit. Where that header names the same offset with a different register, the entry says so, and the
guide's name is the one used. Where the header has no name for an offset, the entry says so too.

A register whose guide entry gives only a 32-bit data field, with no meaning beyond the name, is marked unknown in
its entry. No public source here describes what those registers hold. Settling them needs a fuller reference for
this chip or a test on the chip itself; the guide and the Linux header give no more.

The roles here are the guide's and the Linux header's. The voyager driver and kernel object are not a source for
the roles. An entry that cites a packet site uses it only to show that the register is programmed, and its
grade rests on that too. "Software expectation:" at the start of a sentence means seen in the shipped driver's code, not measured on
a board.

### Colour buffer (CB)

- **0x4e00** `RB3D_CCTL` register (R3xx p. 12; `r300_reg.h` none): unpipelined control.
  `NUM_MULTIWRITES` in bits 6:5 writes a quad to one to four buffers, `CLRCMP_FLIPE_ENABLE` in bit 7 turns on the flipped colour compare, `AA_COMPRESSION_ENABLE` in bit 9 turns on antialias colour compression, and bit 10 is reserved and written as zero.
  Linux v6.6 names no register at this offset. Software expectation: `__R300ReadPixels_UseLockUpload` in `fglrx_dri.so` at 0x8271f4 stores header 0x1380 and the constant 0 at 0x8271f8: one buffer, flip and compression off. Established.
- **0x4e04** `RB3D_BLENDCNTL` register (R3xx p. 8; `r300_reg.h` `R300_RB3D_CBLEND`): colour blend control.
  `ALPHA_BLEND_ENABLE` is bit 0, `SEPARATE_ALPHA_ENABLE` bit 1 selects `RB3D_ABLENDCNTL` for alpha, `READ_ENABLE` bit 2 lets blending read the destination, `DISCARD_SRC_PIXELS` bits 5:3, `COMB_FCN` bits 14:12, `SRCBLEND` bits 21:16 and `DESTBLEND` bits 29:24.
  The guide's factor codes run from 1 to 13, with 14 to 31 reserved. Software expectation: `__R300NoGCSetOverrideRendering` in `fglrx_dri.so` at 0x76d74c stores header 0x1381 and the constant 0x20200000 at 0x76d754, so both factors are 0x20 with blending off. v6.6 names 0x20 `R300_BLEND_GL_ZERO`, and the guide's table has no entry for 0x20. Inferred.
- **0x4e08** `RB3D_ABLENDCNTL` register (R3xx p. 5; `r300_reg.h` `R300_RB3D_ABLEND`):
  the blend-function fields for the alpha channel, used when `SEPARATE_ALPHA_ENABLE` is set: `COMB_FCN` bits 14:12, `SRCBLEND` bits 21:16 and `DESTBLEND` bits 29:24.
  Software expectation: `__R300LoadContext` in `fglrx_dri.so` at 0x787614 stores one header that covers this register and `RB3D_BLENDCNTL` (count 2, 0x11381); the word for 0x4e08 is loaded from the context at +291032, so the site gives no value.
  Inferred.
- **0x4e0c** `RB3D_COLOR_CHANNEL_MASK` (R3xx p. 14; Linux `r300_reg.h` `R300_RB3D_COLORMASK`): one write enable per channel, blue in bit 0, green bit 1, red bit 2 and alpha bit 3, all defaulting to 1. With every channel of the current format off, the colour buffer discards every quad. Established.
- **0x4e10** `RB3D_CONSTANT_COLOR` register (R3xx p. 15; `r300_reg.h` `R300_RB3D_BLEND_COLOR`): the constant colour the blender uses, one byte each: blue 7:0, green 15:8, red 23:16 and alpha 31:24.
  Software expectation: `__R300LoadContext` in `fglrx_dri.so` at 0x78762c stores header 0x1384 and then a context word at +291036; `__R300UpdateHWState` at 0x781b20 does the same. Inferred.
- **0x4e14** `RB3D_COLOR_CLEAR_VALUE` (R3xx p. 15; `r300_reg.h` none): the clear colour written when the colour mask is 00, in the same byte layout as the constant colour (blue 7:0 through alpha 31:24). Linux v6.6 names no register at this offset.
  Software expectation: `__R300ClearCMask` in `fglrx_dri.so` at 0x760494 stores header 0x1385 and then a context word at +291040, so the site gives no value. Inferred.
- **0x4e18** `RB3D_ROPCNTL` (R3xx p. 16; `r300_reg.h` none): `ROP_ENABLE` is bit 2, and with it clear the ROP is forced to code 0xC.
  `ROP` in bits 11:8 is the GDI ROP2 code, which is replicated into two nibbles to form the ROP3 code.
  Software expectation: `fglrx_dri.so` builds header 0x1386 at 0x76faa4 and reads the word behind it from the context block at +291148, so the driver chooses the ROP code at run time. Inferred.
- **0x4e1c** `RB3D_CLRCMP_FLIPE` (R3xx p. 13; `r300_reg.h` none): the flipped colour-compare value, all 32 bits, kept apart from the 2D register. The inventory's scan of packet headers in the driver images finds no write to it. Inferred.
- **0x4e20** `RB3D_CLRCMP_CLR` (R3xx p. 12; `r300_reg.h` none): the colour-compare colour, all 32 bits, kept apart from the 2D register. The inventory's scan of packet headers in the driver images finds no write to it. Inferred.
- **0x4e24** `RB3D_CLRCMP_MSK` (R3xx p. 13; `r300_reg.h` none): the colour-compare mask, all 32 bits, kept apart from the 2D register. The inventory's scan of packet headers in the driver images finds no write to it. Inferred.
- **0x4e28** `RB3D_COLOROFFSET[0-3]` (R3xx p. 13; `r300_reg.h` `R300_RB3D_COLOROFFSET0`): base address of each of four multibuffer targets, bits 31:5, 256-bit aligned. The cache must be empty before a change. Established.
- **0x4e38** `RB3D_COLORPITCH[0-3]` register (R3xx p. 13; `r300_reg.h` `R300_RB3D_COLORPITCH0`):
  `COLORPITCH` bits 13:1 in units of two pixels, `COLORTILE` bit 16 for macro tiling, `COLORMICROTILE` bits 18:17, `COLORENDIAN` bits 20:19 and `COLORFORMAT` bits 24:21 (default 6, ARGB8888). v6.6 puts the pitch mask at bits 12:3, the endian field at bit 18 and the format field at bit 22, and its own comments mark those names provisional.
  Software expectation: `__R300HWBlt_SetupPitchAndOffset` in `fglrx_dri.so` at 0x76e3c8 stores header 0x138e and then a word built from the routine's arguments, so no constant is read. The four-register packet header at 0x82331c in `__R300DrawPixelsBlt` also covers this offset.
  Targets 1 to 3 at 0x4e3c, 0x4e40 and 0x4e44 have the same fields.
  Software expectation: `__R300HWBlt_SetupPitchAndOffset` stores headers 0x138f, 0x1390 and 0x1391 at 0x76e3bc, 0x76e3d4 and 0x76e3ec, each followed by a word built from the arguments. v6.6 names them `R300_RB3D_COLORPITCH1` to `R300_RB3D_COLORPITCH3` and marks those names provisional too.
  The packet at 0x82331c covers them as well. Inferred.
- **0x4e4c** `RB3D_DSTCACHE_CTLSTAT` register (R3xx p. 15; `r300_reg.h` none):
  `DC_FLUSH` in bits 1:0 writes dirty 3D data out (2 or 3), `DC_FREE` in bits 3:2 invalidates the 3D tags (2 or 3), and `DC_FINISH` bit 4 sends a finish signal to the command processor. v6.6 has a comment that the register is set to 0x0a before 3D operations and to 0x02 afterwards.
  Software expectation: `CopyToSystem` in `fglrx_dri.so` at 0x86e410 stores header 0x1393 and then 3 at 0x86e450 (flush only); `__R300FlushCaches` at 0x8bd544 stores 2 at 0x8bd54c; `__R300ReadPixels_UseLockUpload` at 0x82716c and `__R300ClearCMask` at 0x760484 store 0x0a.
  Established.
- **0x4e50** `RB3D_DITHER_CTL` register (R3xx p. 15; `r300_reg.h` none):
  `DITHER_MODE` in bits 1:0 picks truncate (0), round (1) or lookup-table dither (2) for colour, and `ALPHA_DITHER_MODE` in bits 3:2 uses the same codes for alpha.
  Software expectation: `fglrx_dri.so` builds header 0x1394 at 0x786fa0 and reads the dither word behind it from the context block at +291140, so the driver chooses the mode at run time. Inferred.
- **0x4e80** `RB3D_AARESOLVE_OFFSET` (R3xx p. 5; `r300_reg.h` `R300_RB3D_AARESOLVE_OFFSET`): the resolve destination address, bits 31:5, 256-bit aligned. Established.
- **0x4e84** `RB3D_AARESOLVE_PITCH` (R3xx p. 5; `r300_reg.h` `R300_RB3D_AARESOLVE_PITCH`): the resolve destination pitch in bits 13:1, in units of two pixels, with its tiling control. Established.
- **0x4e88** `RB3D_AARESOLVE_CTL` register (R3xx p. 5; `r300_reg.h` `R300_RB3D_AARESOLVE_CTL`):
  `AARESOLVE_MODE` bit 0 sets resolve (1) or normal (0) operation, and `AARESOLVE_GAMMA` bit 1 picks a 1.0 or 2.2 gamma for the samples before and after filtering. v6.6 names the register only.
  Software expectation: `__R300LoadContext` in `fglrx_dri.so` at 0x787190 stores header 0x13a2 and then a context word at +294000; `__R300ResolveMultisampledColorBuffer` at 0x762000 stores the same header with a computed word. No constant is read. Inferred.

### Fog and fragment-stage fog (FG)

- **0x4bc0** `FG_FOG_BLEND` register (R3xx p. 18; Linux `r300_reg.h` `R300_RE_FOG_STATE`):
  `ENABLE` is bit 0 (0 passes the input colour through), and `FN` in bits 2:1 picks linear (0), exponential (1), exponential squared (2) or the constant fog factor (3).
  The `R300_FOG_MODE_*` values in v6.6 match.
  Software expectation: `__R300DrawPixelsBlt` in `fglrx_dri.so` at 0x822e04 stores header 0x12f0 and then the constant 0x7 at 0x822e0c, which is ENABLE on with FN 3; the next header writes `FG_FOG_FACTOR`. Established.
- **0x4bc4** `FG_FOG_FACTOR` (R3xx p. 18; `r300_reg.h` none): the constant fog factor, `FACTOR` in bits 9:0 as a (0.9) fixed-point value.
  Linux v6.6 names no register at this offset. Software expectation: `__R300DrawPixelsBlt` in `fglrx_dri.so` at 0x822e18 stores header 0x12f1, then the converted fog factor masked with 0x3ff at 0x822e20, which matches the ten-bit field. Established.
- **0x4bc8** `FG_FOG_COLOR_R` (R3xx p. 18; Linux `r300_reg.h` `R300_FOG_COLOR_R`): the red component of the fog colour, bits 9:0, (0.9) fixed point. Established.
- **0x4bcc** `FG_FOG_COLOR_G` (R3xx p. 18; Linux `r300_reg.h` `R300_FOG_COLOR_G`): the green component of the fog colour, bits 9:0, (0.9) fixed point. Established.
- **0x4bd0** `FG_FOG_COLOR_B` (R3xx p. 18; Linux `r300_reg.h` `R300_FOG_COLOR_B`): the blue component of the fog colour, bits 9:0, (0.9) fixed point. Established.
- **0x4bd4** `FG_ALPHA_FUNC` register (R3xx p. 17; Linux `r300_reg.h` `R300_PP_ALPHA_TEST`):
  `AF_VAL` bits 7:0 is the reference, `AF_FUNC` bits 10:8 the comparison (0 never, 1 less, 2 equal, 3 less or equal, 4 greater, 5 not equal, 6 greater or equal, 7 always), `AF_EN` bit 11 enables the test, `AM_EN` bit 16 enables alpha-to-mask, `AM_CFG` bit 17 picks 2/4 or 3/6 subsamples, and `DITH_EN` bit 20 enables RGB dithering. v6.6 uses the same comparison codes.
  Software expectation: `__R300CompleteOverrideRendering` in `fglrx_dri.so` at 0x76fa74 stores header 0x12f5 and then a word from the context block at +290976, so the site shows no field values. Inferred.
- **0x4bd8** `FG_DEPTH_SRC` (R3xx p. 17; `r300_reg.h` none): `DEPTH_SRC` bit 0 picks where depth comes from, the scan converter's plane equation (0) or the shader's four discrete values (1).
  Linux v6.6 names no register at this offset.
  Software expectation: `__R300DPSetOverrideRendering` in `fglrx_dri.so` at 0x820b34 stores header 0x12f6 and the constant 1 at 0x820b38; `__R300FastDPSetOverrideRendering` at 0x8235d0 and `__R300NoGCSetOverrideRendering` at 0x76d6b8 store 0. Established.

### Geometry assembly (GA)

- **0x4200** `GA_POINT_S0` (R3xx p. 22; Mesa `r300_reg.h` `R300_GA_POINT_S0`): AMD's R3xx 3D register reference (page 22) gives the S texture coordinate of vertex 0 for point texture stuffing as a 32-bit float.
  The `__R300LoadContext` header at 0x7873fc is 0x31080, a four-register write from 0x4200 to 0x420c, and the first data word is a run-time value. Inferred.
- **0x4204** `GA_POINT_T0` (R3xx p. 22; Mesa `r300_reg.h` `R300_GA_POINT_T0`): AMD's R3xx 3D register reference (page 22) gives the T texture coordinate of vertex 0 as a 32-bit float.
  It is the second data word of the four-register write at 0x7873fc in `__R300LoadContext`, a run-time value. Inferred.
- **0x4208** `GA_POINT_S1` (R3xx p. 22; Mesa `r300_reg.h` `R300_GA_POINT_S1`): AMD's R3xx 3D register reference (page 22) gives the S texture coordinate of vertex 2 as a 32-bit float.
  `__R300UpdateHWState` writes header 0x11082 at 0x781cf0, a two-register write from 0x4208 to 0x420c, and the first data word is a run-time value. Inferred.
- **0x420c** `GA_POINT_T1` (R3xx p. 23; Mesa `r300_reg.h` `R300_GA_POINT_T1`): AMD's R3xx 3D register reference (page 23) gives the T texture coordinate of vertex 2 as a 32-bit float.
  It is the second data word of the two-register write at 0x781cf0 in `__R300UpdateHWState`, a run-time value. Inferred.
- **0x4214** `GA_TRIANGLE_STIPPLE` (R3xx p. 24; Mesa `r300_reg.h` `R300_GA_TRIANGLE_STIPPLE`): AMD's R3xx 3D register reference (page 24) gives the same two fields, the shift applied to the integer position before float conversion.
  `__R300LoadContext` writes header 0x1085 at 0x7870f4 and a run-time value. Inferred.
- **0x421c** `GA_POINT_SIZE` (R3xx p. 22; Mesa `r300_reg.h` `R300_GA_POINT_SIZE`): AMD's R3xx 3D register reference (page 22) gives a half height in bits 15:0 and a half width in bits 31:16, both in 16.0 fixed point. Linux's header names the same bits Y and X.
  `__R300LoadContext` writes header 0x1087 at 0x7873e8 and a run-time value beside it. Inferred.
- **0x4230** `GA_POINT_MINMAX` (R3xx p. 22; Mesa `r300_reg.h` `R300_GA_POINT_MINMAX`): AMD's R3xx 3D register reference (page 22) defines the same two fields as the smallest and largest point or sprite radius, in subsamples.
  `__R300LoadContext` writes header 0x108c at 0x7873dc and a run-time value. Inferred.
- **0x4234** `GA_LINE_CNTL` (R3xx p. 20; Mesa `r300_reg.h` `R300_GA_LINE_CNTL`): AMD's R3xx 3D register reference (page 20) defines the same fields: width as a half width in 16.0 fixed point, and end type as horizontal, vertical, square or computed.
  `__R300LoadContext` writes header 0x108d at 0x7870c4 and a run-time value. Inferred.
- **0x4238** `GA_LINE_STIPPLE_CONFIG` (R3xx p. 21; Mesa `r300_reg.h` `R300_GA_LINE_STIPPLE_CONFIG`): AMD's R3xx 3D register reference (page 21) defines the reset at bits 1:0 (none, per line, per packet) and the scale at bits 31:2.
  `__R300LoadContext` writes header 0x108e at 0x787104 and a run-time value. Inferred.
- **0x4260** `GA_LINE_STIPPLE_VALUE` (R3xx p. 21; Mesa `r300_reg.h` `R300_GA_LINE_STIPPLE_VALUE`): AMD's R3xx 3D register reference (page 21) describes a 24-bit stipple accumulator in the low bits of the word.
  `__R300LoadContext` writes header 0x1098 at 0x787114 and a run-time value. Inferred.
- **0x4264** `GA_LINE_S0` (R3xx p. 21; Mesa `r300_reg.h` `R300_GA_LINE_S0`): AMD's R3xx 3D register reference (page 21) gives the S texture coordinate of vertex 0 of an antialiased line as a 32-bit float.
  `__R300LoadContext` writes header 0x1099 at 0x787124 and a run-time value. Inferred.
- **0x4268** `GA_LINE_S1` (R3xx p. 21; Mesa `r300_reg.h` `R300_GA_LINE_S1`): AMD's R3xx 3D register reference (page 21) gives the S texture coordinate of vertex 1 of an antialiased line as a 32-bit float.
  `__R300LoadContext` writes header 0x109a at 0x787134 and a run-time value. Inferred.
- **0x4274** `GA_ENHANCE` register (R3xx p. 20; Mesa `r300_reg.h` `R300_GA_ENHANCE`):
  AMD's R3xx 3D register reference (page 20) gives DEADLOCK_CNTL at bit 0 and FASTSYNC_CNTL at bit 1, and the Linux header uses the same bits.
  `__R300LoadContext` writes header 0x109d at 0x7871a0 and a run-time value. Inferred.
- **0x4278** `GA_COLOR_CONTROL` register (R3xx p. 19; Mesa `r300_reg.h` `R300_GA_COLOR_CONTROL`):
  AMD's R3xx 3D register reference (page 19) gives a two-bit shading mode (solid, flat, Gouraud) for each RGB and alpha pair from bit 0 to bit 15, and PROVOKING_VERTEX at bits 17:16. `__R300LoadContext` writes header 0x109e at 0x787280 and a run-time value. Inferred.
- **0x427c** `GA_SOLID_RG` register (R3xx p. 24; Mesa `r300_reg.h` `R300_GA_SOLID_RG`):
  AMD's R3xx 3D register reference (page 24) gives COLOR_GREEN at bits 15:0 and COLOR_RED at bits 31:16, both S3.12.
  `__R300LoadContext` writes header 0x109f at 0x7875f0 and a run-time value. Inferred.
- **0x4280** `GA_SOLID_BA` register (R3xx p. 24; Mesa `r300_reg.h` `R300_GA_SOLID_BA`):
  AMD's R3xx 3D register reference (page 24) gives COLOR_ALPHA at bits 15:0 and COLOR_BLUE at bits 31:16, both S3.12.
  `__R300LoadContext` writes header 0x10a0 at 0x787600 and a run-time value. Inferred.
- **0x4288** `GA_POLY_MODE` register (R3xx p. 23; Mesa `r300_reg.h` `R300_GA_POLY_MODE`):
  AMD's R3xx 3D register reference (page 23) gives POLY_MODE at bits 1:0 (0 disables polygon mode), FRONT_PTYPE at bits 6:4 and BACK_PTYPE at bits 9:7 (point, line or triangle).
  `__R300NoGCSetOverrideRendering` writes header 0x10a2 at 0x76d704 and the word 0 at 0x76d710; `__R300FastRPSetOverrideRendering` writes the same header at 0x826990 and the word 0 at 0x826994. Established.
- **0x428c** `GA_ROUND_MODE` register (R3xx p. 23; Mesa `r300_reg.h` `R300_GA_ROUND_MODE`):
  AMD's R3xx 3D register reference (page 23) gives GEOMETRY_ROUND at bits 1:0 and COLOR_ROUND at bits 3:2 (truncate or round to nearest), RGB_CLAMP at bit 4 and ALPHA_CLAMP at bit 5 (1 selects the range -7.9999 to 7.9999).
  `__R300AccumClear` writes header 0x10a3 at 0x763b10 and then the word at 0x763b3c, which is a word loaded from the stack with `ori` 0x30 applied, so bits 5 and 4 are set on that path, the rounding bits come from the run-time word, and the grade covers bits 5:4 only. Established.
- **0x4290** `GA_OFFSET` (R3xx p. 22; Mesa `r300_reg.h` `R300_GA_OFFSET`):
  AMD's R3xx 3D register reference (page 22) gives the same fields, in S15 subpixel format. `ColorBltFunc` at 0x768ac0 writes header 0x10a4 and then the word 0 at 0x768ac4, so no offset is applied on that path. Established.
- **0x4294** `GA_FOG_SCALE` (R3xx p. 20; Mesa `r300_reg.h` `R300_GA_FOG_SCALE`): AMD's R3xx 3D register reference (page 20) gives a 32-bit SPFP scale for fog.
  `__R300LoadContext` writes header 0x10a5 at 0x7871fc and a run-time value. Inferred.
- **0x4298** `GA_FOG_OFFSET` (R3xx p. 20; Mesa `r300_reg.h` `R300_GA_FOG_OFFSET`): AMD's R3xx 3D register reference (page 20) gives a 32-bit SPFP offset for fog.
  `__R300LoadContext` writes header 0x10a6 at 0x78720c and a run-time value. Inferred.
- **0x429c** `GA_SOFT_RESET` (R3xx p. 24; `r300_reg.h` none):
  `SOFT_RESET_COUNT` in bits 15:0 sets the number of cycles reset is held (default 256), and writing it also asserts the RB3D soft reset. Established.

### Graphics backend (GB)

- **0x4008** `GB_ENABLE` (R3xx p. 25; `r300_reg.h` `R300_GB_ENABLE`): AMD's R3xx 3D register reference (page 25) defines the stuffing enables for points, lines and triangles at bits 0 to 2, the stencil auto inc/dec mode at bits 5:4, and a two-bit texture-coordinate source for each of eight textures from bit 17 to bit 31.
  `__R300HWBltFunc` at 0x76ca60 writes header 0x1002 and then the word 0 at 0x76ca6c, so every enable and source is off. The reference gives the same default for each field. Established.
- **0x4010** `GB_MSPOS0` (R3xx p. 28; `r300_reg.h` `R300_GB_MSPOS0`): AMD's R3xx 3D register reference (page 28) puts the x and y subpixel positions of multisamples 0 to 2 in 4-bit fields from bit 0 to bit 23, and two bounding-box distances at bits 27:24 (y) and 31:28 (x); bit 3 of the x distance forces a bounding-box scan and should stay zero.
  `__R300ResolveMultisampledColorBuffer` at 0x761b88 writes header 0x1004 and then 0x66666666 at 0x761bdc, built from `lui`/`ori` pairs at 0x761bd0 to 0x761bd8. Every nibble is 6, so the bounding-box distance is 6 with bit 3 clear, as the reference requires. Established.
- **0x4014** `GB_MSPOS1` (R3xx p. 29; `r300_reg.h` `R300_GB_MSPOS1`): AMD's R3xx 3D register reference (page 29) gives the same 4-bit subpixel fields for multisamples 3 to 5 and a quad-scan distance at bits 27:24.
  `__R300ResolveMultisampledColorBuffer` stores 0x06666666 at 0x761bc4 and header 0x1005 at 0x761bf0, which puts 6 in every position field and in the distance at bits 27:24, with bits 31:28 clear. Established.
- **0x4018** `GB_TILE_CONFIG` register (R3xx p. 30; `r300_reg.h` `R300_GB_TILE_CONFIG`):
  `ENABLE` bit 0 turns tiling on, `PIPE_COUNT` in bits 3:1 gives the active pipes (3 for R300, 0 for RV350), `TILE_SIZE` in bits 5:4 is the square tile width (1 is 16 pixels), `SUPER_SIZE` bits 8:6, `SUPER_X` bits 11:9, `SUPER_Y` bits 14:12 and `SUPER_TILE` bit 15 place the chip in a multi-chip super tile, and `SUBPIXEL` bit 16 selects 1/12 or 1/16 subpixel precision.
  Established.
- **0x401c** `GB_SELECT` (R3xx p. 29; `r300_reg.h` `R300_GB_SELECT`): AMD's R3xx 3D register reference (page 29) gives the fog source at bits 2:0, the depth source at bit 3 and the W source at bit 4.
  `__R300LoadContext` writes header 0x1007 at 0x787144 and copies the data word from its context at run time. Inferred.
- **0x4020** `GB_AA_CONFIG` (R3xx p. 25; `r300_reg.h` `R300_GB_AA_CONFIG`): AMD's R3xx 3D register reference (page 25) defines the same two fields.
  `__R300ResolveMultisampledColorBuffer` writes header 0x1008 at 0x761bcc, then a word at 0x761be8 built as `((x & 3) << 1) | 1`, where x comes from a table. So bit 0 is always set and bits 2:1 carry the table value, which this reading does not decode. Established.
- **0x4024** `GB_FIFO_SIZE` (R3xx p. 27; `r300_reg.h` `R300_GB_FIFO_SIZE`):
  the sizes of the scan converter, rasterizer and shader FIFOs in two-bit fields from bit 1:0 up to 15:14, then the high-water marks `RS_HIGHWATER_COL` (18:16), `RS_HIGHWATER_TEX` (21:19), `US_OFIFO_HIGHWATER` (23:22) and `US_CUBE_FIFO_HIGHWATER` (27:24).
  The guide says this register must be written first. Established.

### Rasterizer (RS)

- **0x4300** `RS_COUNT` (R3xx p. 32; Linux `r300_reg.h` `R300_RS_CNTL_0`): input-packet layout: texture-address count, colour count, w presence and position, and the high-resolution enable.
  Software expectation: `__R300LoadCachedPSProgToHwRegs` (read in full) stores header 0x000110c0 at 0x6f9808 (two words, so a run starting at 0x4300), then two words from the program record. The data is a record value, not a literal. Established.
- **0x4304** `RS_INST_COUNT` (R3xx p. 33; Linux `r300_reg.h` `R300_RS_CNTL_1`): instruction count, w enable and texture offset. Software expectation: the second word of the same two-word packet at 0x6f9808, stored at 0x6f9834. The value comes from the program record. Established.
- **0x4310** `RS_IP_[0-7]` (R3xx p. 33; Linux `r300_reg.h` `R300_RS_INTERP_0`): one interpolation entry per texture address and colour.
  Software expectation: `__R300LoadCachedPSProgToHwRegs` stores header 0x000710c4 at 0x6f98dc, which is eight words from 0x4310 to 0x432c, filled from program-record words. Established.
- **0x4330** `RS_INST_[0-15]` register (R3xx p. 32; Linux `r300_reg.h` `R300_RS_ROUTE_0`): one routing instruction per row.
  Software expectation: `__R300LoadCachedPSProgToHwRegs` builds the header from the record's instruction count (count minus one in bits 31:16, index 0x10cc) at 0x6f9828, then copies that many words in a loop. The words come from the record. Established.

### Scan converter and clipping (SC)

- **0x43a4** `SC_HYPERZ_EN` register (R3xx p. 41; `r300_reg.h` `R300_SC_HYPERZ`):
  AMD's R3xx 3D register reference (page 41) gives HZ_EN at bit 0, HZ_MAX at bit 1 (minimum or maximum z), HZ_ADJ at bits 4:2, and HZ_Z0MIN and HZ_Z0MAX at bits 5 and 6.
  The Linux header uses the same bits. `__R300LoadContext` writes header 0x10e9 at 0x7876b4 and a run-time value. Inferred.
- **0x43a8** `SC_EDGERULE` (R3xx p. 36; `r300_reg.h` `R300_SC_EDGERULE`): AMD's R3xx 3D register reference (page 36) gives six five-bit edge-rule fields: triangles at bits 4:0, points at 9:5, left-right lines at 14:10, right-left lines at 19:15, upper-bottom lines at 24:20 and bottom-upper lines at 29:25.
  `__R300LoadContext` writes header 0x10ea at 0x787358 and a run-time value. Inferred.
- **0x43b0** `SC_CLIP_0_A` register (R3xx p. 35; Linux `r300_reg.h` `R300_RE_CLIPRECT_TL_0`):
  the top-left corner of OpenGL clip rectangle 0, `XS0` as the left edge in bits 12:0 and `YS0` as the top edge in bits 25:13. Established.
- **0x43b4** `SC_CLIP_0_B` register (R3xx p. 35; Linux `r300_reg.h` `R300_RE_CLIPRECT_BR_0`):
  the bottom-right corner of clip rectangle 0, `XS1` as the right edge in bits 12:0 and `YS1` as the bottom edge in bits 25:13. Established.
- **0x43b8** `SC_CLIP_1_A` register (R3xx p. 35; Linux `r300_reg.h` `R300_RE_CLIPRECT_TL_1`):
  the top-left corner of clip rectangle 1, with the same `XS0` and `YS0` fields as rectangle 0. Established.
- **0x43bc** `SC_CLIP_1_B` register (R3xx p. 35; Linux `r300_reg.h` `R300_RE_CLIPRECT_BR_1`):
  the bottom-right corner of clip rectangle 1, with the same `XS1` and `YS1` fields. Established.
- **0x43c0** `SC_CLIP_2_A` (R3xx p. 35; Linux `r300_reg.h` `R300_RE_CLIPRECT_TL_2`): the top-left corner of clip rectangle 2, with the same two fields. Established.
- **0x43c4** `SC_CLIP_2_B` (R3xx p. 35; Linux `r300_reg.h` `R300_RE_CLIPRECT_BR_2`): the bottom-right corner of clip rectangle 2, with the same two fields. Established.
- **0x43c8** `SC_CLIP_3_A` (R3xx p. 35; Linux `r300_reg.h` `R300_RE_CLIPRECT_TL_3`): the top-left corner of clip rectangle 3, with the same two fields. Established.
- **0x43cc** `SC_CLIP_3_B` (R3xx p. 36; Linux `r300_reg.h` `R300_RE_CLIPRECT_BR_3`): the bottom-right corner of clip rectangle 3, with the same two fields. Established.
- **0x43d0** `SC_CLIP_RULE` register (R3xx p. 36; Mesa `r300_reg.h` `R300_SC_CLIP_RULE`):
  AMD's R3xx 3D register reference (page 36) gives CLIP_RULE at bits 15:0, one bit per combination of the four clip rectangles' inside flags.
  `__R300AccumClear` writes header 0x10f4 at 0x763b18 and then 0xffffffff at 0x763b30, and `__R300FastRPSetOverrideRendering` stores 0xffff in the slot for the same header (0x8269b8, header at 0x8269d8). Both set every combination, so nothing is clipped. The reference does not define bits 31:16, which the first site also sets; the grade covers bits 15:0 only. Established.
- **0x43e0** `SC_SCISSOR0` register (R3xx p. 42; Mesa `r300_reg.h` `R300_SC_SCISSORS_TL`):
  AMD's R3xx 3D register reference (page 42) gives XS0 (left edge) at bits 12:0 and YS0 (top edge) at bits 25:13. The Linux header uses the same fields and says the framebuffer origin for clipping and scissors is at 1440, so this site's zero is an origin the reference does not define.
  `__R300NoGCSetOverrideRendering` writes header 0x10f8 at 0x76d6c8 and the word 0 at 0x76d6cc. The origin of the zero is open, since Linux adds 1440. Established.
- **0x43e4** `SC_SCISSOR1` register (R3xx p. 42; Mesa `r300_reg.h` `R300_SC_SCISSORS_BR`):
  AMD's R3xx 3D register reference (page 42) gives XS1 (right edge) at bits 12:0 and YS1 (bottom edge) at bits 25:13.
  `__R300SetOverrideRendering_Imaging` writes header 0x10f9 at 0x7f145c and 0x03ffffff at 0x7f146c, and `__R300ResolveMultisampledColorBuffer` writes the same value at 0x762078 after header 0x10f9 at 0x762030.
  Both fields are 0x1fff, the largest value, so the scissor covers the full coordinate range. The origin is open as for 0x43e0. Established.
- **0x43e8** `SC_SCREENDOOR` (R3xx p. 42; Mesa `r300_reg.h` `R300_SC_SCREENDOOR`): AMD's R3xx 3D register reference (page 42) gives a screen-door sample mask at bits 23:0, one bit per sample, where 1 means the sample may be covered.
  `__R300ResolveMultisampledColorBuffer` writes header 0x10fa at 0x762018 and 0x00ffffff at 0x76206c, and again header 0x10fa at 0x762124 with 0x00ffffff at 0x762188. Bits 23:0 are all set, so every sample may be covered. Established.

### Texture units (TX)

- **0x4100** `TX_INVALTAGS` (R3xx p. 56; `r300_reg.h` `R300_TX_INVALTAGS`): writing this register invalidates the texture cache tags. Its only field is `RESERVED` in bits 31:0, so the value written does not matter. Established.
- **0x4104** `TX_ENABLE` (R3xx p. 48; `r300_reg.h` `R300_TX_ENABLE`): one enable bit per texture map, bit 0 for map 0 through bit 15 for map 15.
  Software expectation: `__R300DPSetupShaderBasic` stores a type-0 header for index 0x1041 (one word) at 0x821d30 and the literal 1 right after it at 0x821d3c, which enables map 0. Only the window around that store was read, not the whole routine. Inferred.
- **0x4400** `TX_FILTER0_[0-15]` (R3xx p. 50; Linux `r300_reg.h` `R300_TX_FILTER_0`): per-map sampling state.
  Software expectation: `__R300SetupPixelMappingTextures` (read in full) writes units 1 to 4 at headers 0x1101 to 0x1104 (0x4404 to 0x4410), with data words 0x10000a90, 0x20000a90, 0x30000a90 and 0x40000a90.
  The top nibble is the unit number, which matches the logical id field at bits 31:28. The rest decodes to: S wrap (0), T and R clamp to last texel (2), magnify and minify point (1), no mip filter. The guide's field table reads the same way. Established.
- **0x4440** `TX_FILTER1_[0-15]` (R3xx p. 51; `r300_reg.h` `R300_TX_FILTER1_0`): chroma-key mode, the bilinear rounding bit, the signed LOD bias and the MPEG coordinate truncation bit.
  Software expectation: `__R300SetupPixelMappingTextures` writes zero to units 1 to 4 (headers 0x1111 to 0x1114, data at header plus 4). No chroma key, no LOD bias, no truncation. Established.
- **0x4480** `TX_FORMAT0_[0-15]` (R3xx p. 52; Linux `r300_reg.h` `R300_TX_SIZE_0`): the map's size fields.
  Software expectation: `__R300SetupPixelMappingTextures` writes units 1 to 4 (headers 0x1121 to 0x1124). Each data word is the record's first dimension minus one in bits 10:0, with bit 11 set. The result is ANDed with 0x3c3fffff, which clears the depth, projection and pitch bits and leaves the mip count at zero. So the height field is 1 (height 2) and the map has one level. Established.
- **0x44c0** `TX_FORMAT1_[0-15]` register (R3xx p. 52; Linux `r300_reg.h` `R300_TX_FORMAT_0`): texel format and component swizzle.
  Software expectation: `__R300SetupPixelMappingTextures` writes units 1 to 4 (headers 0x1131, 0x1132, 0x1133, 0x1134).
  The literal data words are 0x0012081b, 0x0010481b, 0x0002481b and 0x0012401b.
  Each has texel format 27 in bits 4:0. The guide lists 27 as TX_FMT_32f, and v6.6 Linux names 0x1b R300_TX_FORMAT_FL_I32. The swizzle and sign fields differ between units. Established.
- **0x4500** `TX_FORMAT2_[0-15]` (R3xx p. 56; Linux `r300_reg.h` `R300_TX_PITCH_0`): the pitch in bits 13:0, used in place of the width when the pitch-enable bit is set. Software expectation: none. The mmio inventory lists no packet site at 0x4500 in any routine, so the driver's use of this offset is not seen here. Inferred.
- **0x4540** `TX_OFFSET_[0-15]` (R3xx p. 56; `r300_reg.h` `R300_TX_OFFSET_0`): endian swap, macro and micro tile bits, and the base address of the map.
  Software expectation: `__R300SetupPixelMappingTextures` writes units 1 to 4 (headers 0x1151, 0x1152, 0x1153, 0x1154).
  Each data word is a base address computed from a record field and a size-scaled term. The tile and endian bits in the low five bits were not traced. The role of the register as a map base address agrees. Established.
- **0x4580** `TX_CHROMA_KEY_[0-15]` (R3xx p. 48; `r300_reg.h` `R300_TX_CHROMA_KEY_0`): the colour the chroma key compares against, in the map's own texel format, 32 bits. Established.
- **0x45c0** `TX_BORDER_COLOR_[0-15]` (R3xx p. 48; `r300_reg.h` `R300_TX_BORDER_COLOR_0`): the border colour for clamped samples, 32 bits in the map's texel format. Established.

### Fragment shader (US)

The pixel-copy builders `__R300DPSetupShaderBasic` and `__R300DPSetupShaderMapped1_4` in `fglrx_dri.so` (sha256 f455f9d5)
build one fixed program: five texture loads into stack slots 0 to 4 in the mapped builder, and five ALU instruction
pairs in the basic builder, on the path that its compare chain at 0x821dfc to 0x821ea8 selects. Instruction 0 is a multiply-add
of slot 0 with constants 0 and 1. Instructions 1 to 4 are dot products of slot 0 with constants 2 to 5, written to the
four channels of slot 1, which makes a four-by-four matrix product; the same builder loads constants 2 to 5 from sixteen
floats of a matrix record (headers 0x1308 to 0x1314). The words of this program are literal constants stored at the
addresses the entries below give. The program's purpose as a pixel-transfer matrix is inferred from the opcodes, the write masks and the loads.

- **0x4600** `US_CONFIG` (R3xx p. 66; Linux `r300_reg.h` `R300_PFS_CNTL_0`): valid indirection levels in bits 2:0 and the first-texture flag in bit 3.
  Software expectation: `__R300LoadCachedPSProgToHwRegs` stores a three-word packet with header 0x20001180 at 0x6f94b8, covering 0x4600 to 0x4608. The first data word is the record's value with only its low four bits kept (ANDed with 0xf at 0x6f93a4 before it is stored back). Those four bits are the two fields the guide names. `__R300DPSetupShaderBasic` also writes the literal 8 after header 0x1180 (from the window read), which sets the first-texture flag with zero levels. Established.
- **0x4604** `US_PIXSIZE` (R3xx p. 68; Linux `r300_reg.h` `R300_PFS_CNTL_1`): size of the pixel stack frame. Software expectation: the second word of the packet at 0x6f94b8 (index 0x1181), filled from a record word that is not masked. The bit width was not checked. Established.
- **0x4608** `US_CODE_OFFSET` (R3xx p. 66; Linux `r300_reg.h` `R300_PFS_CNTL_2`): ALU and texture code offsets and sizes. Software expectation: the third word of the same packet, index 0x1182, filled from a record word. The field widths were not checked. Established.
- **0x4610** `US_CODE_ADDR_[0-3]` register (R3xx p. 66; Linux `r300_reg.h` `R300_PFS_NODE_0`): one entry per indirection level.
  Software expectation: `__R300LoadCachedPSProgToHwRegs` stores header 0x30001184 at 0x6f94e4, four words from 0x4610 to 0x461c, filled from record words. Established.
- **0x4620** `US_TEX_INST_[0-31]` register (R3xx p. 68; Linux `r300_reg.h` `R300_PFS_TEXI_0`): one texture instruction per row.
  Software expectation: `__R300DPSetupShaderBasic` stores header 0x1188 at 0x821d48 with the literal 0x00008000 after it, which sets the operation field to 1 and the other fields to zero. Only the window around that store was read. Inferred.
- **0x462c** `US_TEX_INST_[0-31]` entry 3 (R3xx p. 68): the load that fills stack slot 3 from texture unit 3.
  `__R300DPSetupShaderMapped1_4` (`fglrx_dri.so`, sha256 f455f9d5) stores header 0x118b at 0x8214a4
  and the constant 0x98c0 at 0x821428. The fields of 0x4620 give instruction 1 (load), texture id 3, destination slot 3
  and source slot 0. The stores run only when the word at +0x468f0 of the context is zero; a nonzero word sends the
  routine to its other variant at 0x8214f0. Inferred.
- **0x4630** `US_TEX_INST_[0-31]` entry 4 (R3xx p. 68; Linux and Mesa `r300_reg.h` `R500_US_CODE_ADDR`): the last of five texture loads, from unit 4 into slot 4.
  Both headers give this offset only an R500-generation name, for the start and end of the shader code range. On this board's
  chips (the R300 family) AMD's guide makes 0x4630 the fifth of its 32 texture-instruction words, which fits the five texture
  loads the builder writes. The R500 name belongs to a later chip whose block puts a flow-control register at 0x4620 and
  code-range registers at 0x4630 to 0x4638 (Mesa's file), so it is not this register's meaning here.
  In the same builder the header 0x118c goes into the buffer at 0x821410 and the constant 0xa100 at 0x8214b0; the
  `dli` that makes the constant is at 0x8213d4. The word is again a load with source slot 0, so all five loads share
  one source slot and differ only in texture and destination numbers. Inferred.
- **0x46a4** `US_OUT_FMT_[0-3]` (R3xx p. 67; `r300_reg.h` none): output format and component selects for up to four targets. Software expectation: `__R300DPPixelShaderOp` builds a header from 0x11a9 ORed with a register the window does not trace, at 0x822b4c. The data word that follows was not traced.
  No v6.6 Linux name was found at this offset. Inferred.
- **0x46b4** `US_W_FMT` (R3xx p. 69; `r300_reg.h` none): depth output format and source. Software expectation: `__R300LoadCachedPSProgToHwRegs` stores header 0x11ad at 0x6f94d0 with one data word from the record, stored at 0x6f94ec after the header.
  No v6.6 Linux name was found. Established.
- **0x46c0** `US_ALU_RGB_ADDR_[0-63]` (R3xx p. 61; Linux `r300_reg.h` `R300_PFS_INSTR1_0`): colour ALU operand and destination addresses.
  Software expectation: `__R300DPSetupShaderBasic` writes header 0x11b0 into the per-shader state records (around 0x821ed8 and 0x821b9c). The data words were not traced. Inferred.
- **0x46c4** `US_ALU_RGB_ADDR_[0-63]` entry 1 (R3xx p. 61): operand and destination addresses of the first dot product.
  `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5) stores header 0x11b1 at 0x821ecc and the word 0x00861880
  at 0x821f24 on its fixed-program path. The fields are source 0 slot 0, source 1 constant 2, source 2 constant 1,
  destination slot 1 and a colour write mask of 1, so only the first colour channel of slot 1 is written. Inferred.
  The loop path of the same routine stores header 0x11b0 plus the instruction counter, with the counter modulo 4 in
  bits 30:29 (the shift at 0x821c8c), which makes instruction n write render target n mod 4. Established.
- **0x46c8** `US_ALU_RGB_ADDR_[0-63]` entry 2 (R3xx p. 61): addresses for the second dot product.
  The fixed program of `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5) puts header 0x11b2 into the buffer at 0x821fd0 and the word 0x010618c0 at 0x821ffc.
  Source 1 is now constant 3 while source 0 stays slot 0 and source 2 stays constant 1; the destination stays
  slot 1 and the colour write mask becomes 2, which picks the second channel. Inferred.
- **0x46cc** `US_ALU_RGB_ADDR_[0-63]` entry 3 (R3xx p. 61): the third dot product's addresses, third of the colour channels.
  Its header 0x11b3 is stored at 0x822084 and the word 0x02061900 at 0x8220b4, both in `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5).
  Source 1 is constant 4, the destination is slot 1 and the write mask is 4, the third channel. Inferred.
- **0x46d0** `US_ALU_RGB_ADDR_[0-63]` entry 4 (R3xx p. 61): the last instruction's colour-half addresses.
  `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5) stores header 0x11b4 at 0x822140 and the word 0x00061940 at 0x82216c.
  Source 1 is constant 5 and the destination is slot 1, but the colour write mask is 0, so no colour channel is written
  and the instruction's result reaches slot 1 through the alpha half. Inferred.
- **0x47c0** `US_ALU_ALPHA_ADDR_[0-63]` (R3xx p. 58; Linux `r300_reg.h` `R300_PFS_INSTR3_0`): alpha ALU operand and destination addresses.
  Software expectation: `__R300DPSetupShaderBasic` writes header 0x11f0 in the same state records. The data words were not traced. Inferred.
- **0x47c4** `US_ALU_ALPHA_ADDR_[0-63]` entry 1 (R3xx p. 58): the alpha half's addresses for the first dot product.
  In `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5) header 0x11f1 is stored at 0x821ebc
  and the word 0x00061880 at 0x821f0c. The address fields repeat the colour half (slot 0, constants 2 and 1,
  destination slot 1) and the alpha write bit is 0, so this instruction leaves alpha alone. Inferred.
  The loop path stores the counter modulo 4 in bits 26:25 (the shift at 0x821c2c) of the same word. Established.
- **0x47c8** `US_ALU_ALPHA_ADDR_[0-63]` entry 2 (R3xx p. 58): the second alpha-half address word, 0x000618c0.
  The fixed path of `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5) writes its header 0x11f2 at 0x821fbc and the word at 0x821fe8.
  Source 1 is constant 3 and the alpha write bit is still 0. Inferred.
- **0x47cc** `US_ALU_ALPHA_ADDR_[0-63]` entry 3 (R3xx p. 58): the third alpha-half word, 0x00061900, with header 0x11f3.
  The stores are at 0x822074 for the header and 0x8220a0 for the word, in `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5). Source 1 is constant 4.
  Alpha stays unwritten here as well. Inferred.
- **0x47d0** `US_ALU_ALPHA_ADDR_[0-63]` entry 4 (R3xx p. 58): the only alpha-half word that enables the alpha write.
  `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5) stores header 0x11f4 at 0x82212c and the word 0x00861940 at 0x822158.
  Source 1 is constant 5, and bit 23 is set, so the fourth dot product's alpha-half result is stored in slot 1. Inferred.
- **0x48c0** `US_ALU_RGB_INST_[0-63]` register (R3xx p. 62; Linux `r300_reg.h` `R300_PFS_INSTR0_0`): colour ALU operation and operand selects.
  Software expectation: `__R300DPSetupShaderBasic` writes header 0x1230 in the same state records. The data words were not traced. Inferred.
- **0x48c4** `US_ALU_RGB_INST_[0-63]` entry 1 (R3xx p. 62): the colour word of the first dot product.
  The packet for it comes from `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5): header 0x1231 at 0x821ed4,
  data word 0x01020200 at 0x821f30. The word of the setup instruction before it is 0x00020200. Only bit 24 differs, which moves the
  opcode from multiply-add to the four-component dot product. The operand selects are unchanged and
  no modifier, output scale or clamp is set. Inferred.
- **0x48c8** `US_ALU_RGB_INST_[0-63]` entry 2 (R3xx p. 62): the second dot product's colour word.
  The fixed path of `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5) stores header 0x1232 at 0x821fd8 and the word 0x01020200 at 0x82200c.
  It equals the word of entry 1: the operation is the same for every channel and only the address words choose the
  constant row and the destination channel. Inferred.
- **0x48cc** `US_ALU_RGB_INST_[0-63]` entry 3 (R3xx p. 62): the third copy of the dot-product word 0x01020200.
  Header 0x1233 is stored at 0x82208c and the word at 0x8220c4 (in `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5)).
  Four identical operation words with four different address pairs are all a matrix product needs here. Inferred.
- **0x48d0** `US_ALU_RGB_INST_[0-63]` entry 4 (R3xx p. 62): the last copy, header 0x1234 stored at 0x822148 and word 0x01020200 at 0x82217c.
  The colour write mask of the matching address word is 0, so the colour result of this copy is dropped and only
  the alpha half's output survives. Inferred.
- **0x49c0** `US_ALU_ALPHA_INST_[0-63]` (R3xx p. 59; Linux `r300_reg.h` `R300_PFS_INSTR2_0`): the alpha ALU operation, with the same fields as the colour instruction in the same bit positions, except that the no-op bit 31 is not part of the alpha layout. Established.
- **0x49c4** `US_ALU_ALPHA_INST_[0-63]` entry 1 (R3xx p. 59): the alpha word of the first dot product.
  The packet for it comes from `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5): header 0x1271 at 0x821ec4,
  data word 0x0082c509 at 0x821f18. The word before it is 0x0002c509; bit 23 is added, which makes the opcode the dot
  product completed from the colour ALU. The operand selects read the alpha of the three sources. Inferred.
  The loop path stores 0x0002c509 itself (the `ori` at 0x821bc8 and the constant 0x20000 at 0x821ba8). Established.
- **0x49c8** `US_ALU_ALPHA_INST_[0-63]` entry 2 (R3xx p. 59): the second alpha word, again 0x0082c509.
  The header 0x1272 goes to the buffer at 0x821fc4 and the word at 0x821ff4 in `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5).
  Copying the word unchanged keeps the same dot-product opcode while the address words move to the next constant. Inferred.
- **0x49cc** `US_ALU_ALPHA_INST_[0-63]` entry 3 (R3xx p. 59): the third copy of the alpha dot-product word.
  Its header 0x1273 is stored at 0x82207c and the word 0x0082c509 at 0x8220ac, by `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5). Inferred.
- **0x49d0** `US_ALU_ALPHA_INST_[0-63]` entry 4 (R3xx p. 59): the final alpha word 0x0082c509, with header 0x1274.
  Stores at 0x822138 (header) and 0x822164 (word) in `__R300DPSetupShaderBasic` (`fglrx_dri.so`, sha256 f455f9d5). Only this copy
  has a matching address word with the alpha write bit set, so its dot product becomes the alpha channel. Inferred.
- **0x4c00** `US_ALU_CONST_R_[0-31]` register (R3xx p. 70; `r300_reg.h` `R300_PFS_PARAM_0_X`):
  the red component of shader constant 0 in S16E7. Software expectation: `__R300LoadCachedPSProgToHwRegs` (read in full) builds headers 0x1300 plus four times the constant index, then writes four words per constant. The first word of each group, at offset 0, is the red value; this matches the stride of 16 bytes. Established.
- **0x4c04** `US_ALU_CONST_G_[0-31]` (R3xx p. 69; `r300_reg.h` `R300_PFS_PARAM_0_Y`): the green component, the second word of each four-word group in the same routine. Established.
- **0x4c08** `US_ALU_CONST_B_[0-31]` (R3xx p. 69; `r300_reg.h` `R300_PFS_PARAM_0_Z`): the blue component, the third word of each group. Established.
- **0x4c0c** `US_ALU_CONST_A_[0-31]` (R3xx p. 69; `r300_reg.h` `R300_PFS_PARAM_0_W`): the alpha component, the fourth word of each group. Established.

### Setup and polygon offset (SU)

- **0x42a0** `SU_TEX_WRAP` register (R3xx p. 45; Mesa `r300_reg.h` `R300_SU_TEX_WRAP`):
  AMD's R3xx 3D register reference (page 45) gives 32 one-bit cylindrical wrap enables, one per texture and component, from T0C0 at bit 0 to T7C3 at bit 31.
  `__R300LoadContext` writes header 0x10a8 at 0x7871b0 and a run-time value. Inferred.
- **0x42a4** `SU_POLY_OFFSET_FRONT_SCALE` (R3xx p. 44; Linux `r300_reg.h` `R300_RE_ZBIAS_T_FACTOR`): the 32-bit IEEE scale of the polygon offset for front-facing polygons, applied after the Z scale and offset. Established.
- **0x42a8** `SU_POLY_OFFSET_FRONT_OFFSET` (R3xx p. 44; Linux `r300_reg.h` `R300_RE_ZBIAS_T_CONSTANT`): the 32-bit IEEE offset for front-facing polygons, applied after the Z scale and offset. Established.
- **0x42ac** `SU_POLY_OFFSET_BACK_SCALE` (R3xx p. 44; Linux `r300_reg.h` `R300_RE_ZBIAS_W_FACTOR`): the 32-bit IEEE scale of the polygon offset for back-facing polygons. Established.
- **0x42b0** `SU_POLY_OFFSET_BACK_OFFSET` (R3xx p. 43; Linux `r300_reg.h` `R300_RE_ZBIAS_W_CONSTANT`): the 32-bit IEEE offset for back-facing polygons. Established.
- **0x42b4** `SU_POLY_OFFSET_ENABLE` (R3xx p. 44; Mesa `r300_reg.h` `R300_SU_POLY_OFFSET_ENABLE`):
  AMD's R3xx 3D register reference (page 44) gives FRONT_ENABLE at bit 0, BACK_ENABLE at bit 1 and PARA_ENABLE at bit 2, and the Linux header uses the same three bits.
  `__R300LoadContext` writes header 0x10ad at 0x787094 and a run-time value. Inferred.
- **0x42b8** `SU_CULL_MODE` register (R3xx p. 43; Mesa `r300_reg.h` `R300_SU_CULL_MODE`):
  AMD's R3xx 3D register reference (page 43) gives CULL_FRONT at bit 0, CULL_BACK at bit 1 and FACE at bit 2 (the sign convention for front facing). The Linux header names the same bits.
  `__R300SetOverrideRendering_Imaging` writes header 0x10ae at 0x7f1028 and the word 0 at 0x7f1030, so culling is off on that path. Established.
- **0x42c0** `SU_DEPTH_SCALE` (R3xx p. 43; Mesa `r300_reg.h` `R300_SU_DEPTH_SCALE`): AMD's R3xx 3D register reference (page 43) gives a 32-bit SPFP scale for depth before conversion, with default 0x3F800000 (1.0).
  `__R300LoadContext` writes header 0x10b0 at 0x7876d4 and a run-time value. Inferred.
- **0x42c4** `SU_DEPTH_OFFSET` (R3xx p. 43; Mesa `r300_reg.h` `R300_SU_DEPTH_OFFSET`): AMD's R3xx 3D register reference (page 43) gives a 32-bit SPFP offset for depth before conversion.
  `__R300LoadContext` writes header 0x10b1 at 0x7876c4 and a run-time value. Inferred.
- **0x42c8** `SU_REG_DEST` (R3xx p. 45; `r300_reg.h` `R300_SU_REG_DEST`): AMD's R3xx 3D register reference (page 45) gives SELECT at bits 3:0, bit 0 for pipe 0 and bit 3 for pipe 1, with default 0xF.
  `__R300ResolveMultisampledColorBuffer` writes header 0x10b2 at 0x761dc4 and then 0xf at 0x761dcc, selecting every pipe. Established.

### Z buffer (ZB)

- **0x4f00** `ZB_CNTL` register (R3xx p. 93; `r300_reg.h` `R300_ZB_CNTL`):
  `STENCIL_ENABLE` bit 0, `Z_ENABLE` bit 1, `ZWRITEENABLE` bit 2, `ZSIGNED_COMPARE` bit 3 (signed Z compare for W-buffering) and `STENCIL_FRONT_BACK` bit 4.
  Software expectation: `CopyToSystem` in `fglrx_dri.so` at 0x86e43c stores header 0x13c0 and then the constant 0x30000 at 0x86e478, which sets bits 16 and 17. The guide's table and v6.6 define bits 0 to 4 only. Inferred.
- **0x4f04** `ZB_ZSTENCILCNTL` register (R3xx p. 98; `r300_reg.h` `R300_ZB_ZSTENCILCNTL`):
  the Z function in `ZFUNC` bits 2:0 (0 never through 7 always), then for front faces `STENCILFUNC` in bits 5:3, `STENCILFAIL` 8:6, `STENCILZPASS` 11:9 and `STENCILZFAIL` 14:12, and the same four for back faces at 17:15, 20:18, 23:21 and 26:24. v6.6's `R300_ZS_NEVER` (0) and `R300_ZS_ALWAYS` (7) match.
  Software expectation: `BltSrcToIntermediate` in `fglrx_dri.so` at 0x86bb28 stores header 0x13c1 and then 0 or 7 at 0x86bb3c, set on either side of the branch at 0x86bb18: Z function never or always. Established.
- **0x4f08** `ZB_STENCILREFMASK` (R3xx p. 96; `r300_reg.h` `R300_ZB_STENCILREFMASK`):
  `STENCILREF` bits 7:0 is the reference value, `STENCILMASK` bits 15:8 is ANDed with the reference and the stored value before the test, and `STENCILWRITEMASK` bits 23:16 masks stencil writes. v6.6 uses the same three fields.
  Software expectation: `__R300CompleteOverrideRendering` in `fglrx_dri.so` at 0x76fa54 stores header 0x13c2 and then a context word at +291060; no constant is read. Inferred.
- **0x4f10** `ZB_FORMAT` register (R3xx p. 95; `r300_reg.h` `R300_ZB_FORMAT`):
  `DEPTHFORMAT` in bits 3:0 (0 is 16-bit integer Z, 1 is 16-bit 13E3 compressed, 2 is 24-bit integer Z with an 8-bit stencil in the low bits) and `INVERT` bit 4, which picks the leading-zero or leading-one count for 13E3.
  Software expectation: `fglrx_dri.so` builds header 0x13c4 at 0x787674 and reads the format word behind it from the context block at +291064, so the depth format is chosen at run time. Inferred.
- **0x4f14** `ZB_ZTOP` (R3xx p. 99; `r300_reg.h` `R300_ZB_ZTOP`): bit 0 places the Z test either at the bottom of the pipe, after fog (0), or at the top of the pipe, after the scan unit (1). Established.
- **0x4f18** `ZB_ZCACHE_CTLSTAT` register (R3xx p. 97; `r300_reg.h` `R300_ZB_ZCACHE_CTLSTAT`):
  `ZC_FLUSH` bit 0 writes dirty Z cache lines out and `ZC_FREE` bit 1 invalidates the tags; both clear themselves when the operation ends. Bit 31 is the busy status, which the guide marks unused.
  Software expectation: `__R300ColorBltFuncOV` at 0x769664 stores 1; `__R300FlushCaches` at 0x8bd554 stores 1; `__R300FlushZStencilBuffer` at 0x771e74 and `__R300HWBltFunc` at 0x76ca4c store 3; `__R300LoadContext` at 0x786f28 stores 3 (the word at 0x786f1c).
  Value 1 is a flush and 3 is a flush and free, as the two bits describe. v6.6 defines the same two bits. Established.
- **0x4f1c** `ZB_BW_CNTL` register (R3xx p. 92; `r300_reg.h` `R300_ZB_BW_CNTL`):
  `HIZ_ENABLE` bit 0, `HIZ_MIN` bit 1, `FAST_FILL` bit 2, `RD_COMP_ENABLE` bit 3 and `WR_COMP_ENABLE` bit 4 for compressed Z reads and writes, `ZB_CB_CLEAR` bit 5 and `FORCE_COMPRESSED_STENCIL_VALUE` bit 6.
  The guide and v6.6 disagree on `HIZ_MIN`: the guide reads 1 as minimum, and v6.6 reads 0 as minimum.
  Software expectation: `__R300LoadContext` in `fglrx_dri.so` at 0x787694 stores header 0x13c7 and then a context word at +291068; `__R300FastZStencilClear` at 0x771524 stores the same context word. No constant is read. Inferred.
- **0x4f20** `ZB_DEPTHOFFSET` (R3xx p. 94; `r300_reg.h` `R300_ZB_DEPTHOFFSET`): the base address of the Z buffer, bits 31:5, 2 KB aligned for macro tiles. Established.
- **0x4f24** `ZB_DEPTHPITCH` register (R3xx p. 94; `r300_reg.h` `R300_ZB_DEPTHPITCH`):
  `DEPTHPITCH` bits 13:2 in units of four pixels, `DEPTHMACROTILE` bit 16, `DEPTHMICROTILE` bits 18:17 and `DEPTHENDIAN` bits 20:19. v6.6 uses the same pitch field, bits 13:2.
  Software expectation: `__R300HWBlt_SetupPitchAndOffset` in `fglrx_dri.so` at 0x76e490 stores header 0x13c9 and then a word built from the routine's arguments; no constant is read. Inferred.
- **0x4f28** `ZB_DEPTHCLEARVALUE` (R3xx p. 93; `r300_reg.h` `R300_ZB_DEPTHCLEARVALUE`): the 32-bit value cleared into any block whose Z mask is zero. Established.
- **0x4f44** `ZB_HIZ_OFFSET` (R3xx p. 95; `r300_reg.h` `R300_ZB_HIZ_OFFSET`):
  `HIZ_OFFSET` bits 16:2, a DWORD offset into the hierarchical Z RAM, aligned to four 4x4 blocks. Software expectation: `fglrx_dri.so` builds header 0x13d1 at 0x787424 and reads the offset word behind it from the context block at +291548, so the driver picks the offset at run time. Inferred.
- **0x4f48** `ZB_HIZ_WRINDEX` register (R3xx p. 96; `r300_reg.h` `R300_ZB_HIZ_WRINDEX`):
  `HIZ_WRINDEX` bits 16:2, a write index into the hierarchical Z RAM that advances by two DWORDs for each write to `ZB_HIZ_DWORD`, because both pipes receive the data. Linux v6.6 names the register only. No driver site in the inventory. Inferred.
- **0x4f4c** `ZB_HIZ_DWORD` (R3xx p. 95; `r300_reg.h` `R300_ZB_HIZ_DWORD`): one DWORD of hierarchical Z data, an 8-bit value for each of four 4x4 blocks that form a 2x2 tile. Established.
- **0x4f50** `ZB_HIZ_RDINDEX` register (R3xx p. 96; `r300_reg.h` `R300_ZB_HIZ_RDINDEX`):
  `HIZ_RDINDEX` bits 16:2, the read index into the hierarchical Z RAM, which moves by 2 on each read of `ZB_HIZ_DWORD`. Linux v6.6 names the register only. No driver site in the inventory. Inferred.
- **0x4f54** `ZB_HIZ_PITCH` (R3xx p. 96; `r300_reg.h` `R300_ZB_HIZ_PITCH`): the pitch in bits 13:4 used when computing hierarchical Z addresses. Established.
- **0x4f58** `ZB_ZPASS_DATA` (R3xx p. 97; `r300_reg.h` `R300_ZB_ZPASS_DATA`): the count of Z components that passed since the last write to this location, in bits 31:0. Writing the register resets the count. Established.
- **0x4f5c** `ZB_ZPASS_ADDR` register (R3xx p. 97; `r300_reg.h` `R300_ZB_ZPASS_ADDR`):
  `ZPASS_ADDR` bits 31:2 is a DWORD address; a write stores the current `ZB_ZPASS_DATA` count to that address in memory. Linux v6.6 names the register only. No driver site in the inventory. Inferred.
- **0x4f60** `ZB_DEPTHXY_OFFSET` (R3xx p. 94; `r300_reg.h` `R300_ZB_DEPTHXY_OFFSET`):
  `DEPTHX_OFFSET` bits 11:1 and `DEPTHY_OFFSET` bits 27:17, both multiples of 32. v6.6 masks them as bits 10:1 and 26:17. No driver site in the inventory. Inferred.

### Vertex assembly and processing (VAP)

- **0x1d98** `VAP_VPORT_XSCALE` (R3xx p. 82; `r300_reg.h` `R300_SE_VPORT_XSCALE`): the viewport scale for X, a 32-bit IEEE float. Established.
- **0x1d9c** `VAP_VPORT_XOFFSET` (R3xx p. 82; `r300_reg.h` `R300_SE_VPORT_XOFFSET`): the viewport offset for X, a 32-bit IEEE float. Established.
- **0x1da0** `VAP_VPORT_YSCALE` (R3xx p. 82; `r300_reg.h` `R300_SE_VPORT_YSCALE`): the viewport scale for Y, a 32-bit IEEE float. Established.
- **0x1da4** `VAP_VPORT_YOFFSET` (R3xx p. 82; `r300_reg.h` `R300_SE_VPORT_YOFFSET`): the viewport offset for Y, a 32-bit IEEE float. Established.
- **0x1da8** `VAP_VPORT_ZSCALE` (R3xx p. 83; `r300_reg.h` `R300_SE_VPORT_ZSCALE`): the viewport scale for Z, a 32-bit IEEE float. Established.
- **0x1dac** `VAP_VPORT_ZOFFSET` (R3xx p. 83; `r300_reg.h` `R300_SE_VPORT_ZOFFSET`): the viewport offset for Z, a 32-bit IEEE float. Established.
- **0x2000** `VAP_PORT_DATA[0-15]` (R3xx p. 74; `r300_reg.h` none): no public name for this offset in the tables read. AMD's R3xx reference (page 74) lists a write-only setup data port: the first of sixteen consecutive dwords for vertex data, with mirrors. No driver routine stores a packet header for it. Inferred.
- **0x2040** `VAP_PORT_IDX[0-15]` (R3xx p. 75; Mesa `r300_reg.h` `R300_VAP_PORT_IDX0`): AMD's R3xx reference (page 75) lists a write-only index port, the first of sixteen dwords, each holding two 16-bit vertex indices (index 0 in bits 15:0, index 1 in 31:16). No driver routine stores a packet header for it. Inferred.
- **0x2080** `VAP_CNTL` (R3xx p. 71; `r300_reg.h` `R300_VAP_CNTL`): AMD's R3xx reference (page 71) gives the vertex-slot count in bits 3:0, the controller count in 7:4, the FPU count in 11:8, the maximum vertex number in 21:18 (default 9) and the clip-space convention in bit 22.
  `r300_reg.h` gives the same shifts, and its bit 22 values agree (0 for OpenGL clip space, 1 for DirectX).
  Software expectation: a PM4 header is stored in `ColorBlt3DFSAAFunc` and two unnamed routines (8 sites).
  Established. radeon_reg.h gives an R100 name, `RADEON_SE_VTX_FMT`, for the same offset; the R3xx name is used here.
- **0x2084** `VAP_VF_CNTL` (R3xx p. 81; `r300_reg.h` `R300_VAP_VF_CNTL`): AMD's R3xx reference (page 81) gives the primitive type in bits 3:0 (0 none, 1 point list up to 15 polygon, with 7 the triangle type that carries a flags word), the primitive walk in bits 5:4 (0 state-based, 1 indices, 2 vertex list, 3 embedded vertex data), and bit 11 as the index size, 32-bit when set. `r300_reg.h` agrees on the primitive, walk and bit 11 fields.
  The two disagree at bit 10: AMD gives bits 10:6 to a reserved field, and `r300_reg.h` names bit 10 `PROG_STREAM_ENA`.
  Software expectation: a PM4 header is stored by the TCL draw routines (254 sites, for example `__R300TCLDrawArrayInsertGeneralTIMMO` and `__R300TCLDrawArraysV3DN3F`). Established for the register; the bit 10 name is not settled.
- **0x2090** `VAP_OUT_VTX_FMT_0` (R3xx p. 73; `r300_reg.h` `R300_VAP_OUTPUT_VTX_FMT_0`): which vertex attributes the VAP outputs: the position in bit 0, colours 0 to 3 in bits 1 to 4, and the point size in bit 16. Established.
- **0x2094** `VAP_OUT_VTX_FMT_1` (R3xx p. 73; `r300_reg.h` `R300_VAP_OUTPUT_VTX_FMT_1`): AMD's R3xx reference (page 73) gives a 3-bit component count for each of the eight texture coordinate sets, from bits 2:0 for set 0 to 23:21 for set 7, with 0 meaning not present and 1 to 4 the component count.
  `r300_reg.h` gives the same shifts (0, 3 and so on up to 21) and the same values.
  Software expectation: a PM4 header is stored by the override-rendering and LoadContext routines (26 sites, for example `__R300CompleteOverrideRendering` and `__R300LoadContext`).
  Established.
- **0x20b0** `VAP_VTE_CNTL` register (R3xx p. 83; Mesa `r300_reg.h` `R300_VAP_VTE_CNTL`):
  AMD's R3xx reference (page 83) gives the six viewport scale and offset enables at bits 0 to 5 (one per X, Y and Z component), and four format and mode bits: X and Y already divided by W0 (bit 8), Z already divided (bit 9), W0 not the reciprocal (bit 10), and serial viewport processing (bit 11). `r300_reg.h` gives the same bits.
  Software expectation: a PM4 header is stored by the override-rendering routines and `ColorBlt3DFSAAFunc` (32 sites). Established.
- **0x20b4** `VAP_VTX_SIZE` (R3xx p. 85; Mesa `r300_reg.h` `R300_VAP_VTX_SIZE`): AMD's R3xx reference (page 85) gives the dword count per vertex in bits 6:0, used only when the primitive walk is embedded vertex data.
  Software expectation: a PM4 header is stored by the override-rendering and LoadContext routines (18 sites). Established.
- **0x20b8** `VAP_PORT_DATA_IDX_128` (R3xx p. 75; `r300_reg.h` none): no public name in the tables read. AMD's R3xx reference (page 75) lists a write-only 128-bit data port for indexed primitives. No driver routine stores a packet header for it. Inferred.
- **0x20c0** `VAP_VTX_NUM_ARRAYS` (R3xx p. 84; `r300_reg.h` none): no public name in the tables read. AMD's R3xx reference (page 84) gives the number of vertex arrays in bits 4:0, with a force-prefetch bit and a cache-invalidate bit. No driver routine stores a packet header for it. Inferred.
- **0x20c4** `VAP_VTX_AOS_ATTR[01-1415]` (R3xx p. 84; `r300_reg.h` none): no public name in the tables read. AMD's R3xx reference (page 84) gives, for each pair of arrays in one dword, a count (bits 6:0 and 22:16) and a stride (bits 14:8 and 30:24), in dwords. No driver routine stores a packet header for it. Inferred.
- **0x20c8** `VAP_VTX_AOS_ADDR[0-15]` (R3xx p. 83; `r300_reg.h` none): no public name in the tables read. AMD's R3xx reference (page 83) gives the base address of an array of structures in bits 31:2. No driver routine stores a packet header for it. Inferred.
- **0x2134** `VAP_VF_MAX_VTX_INDX` (R3xx p. 82; Mesa `r300_reg.h` `R300_VAP_VF_MAX_VTX_INDX`): AMD's R3xx reference (page 82) gives the clamp value for vertex indices in bits 23:0, default 0xffffff.
  Software expectation: a PM4 header is stored by `__R300LoadContext` (2 sites). Established.
- **0x2138** `VAP_VF_MIN_VTX_INDX` (R3xx p. 82; Mesa `r300_reg.h` `R300_VAP_VF_MIN_VTX_INDX`): AMD's R3xx reference (page 82) gives the lower clamp for vertex indices in bits 23:0, default 0.
  Software expectation: a PM4 header is stored by `__R300LoadContext` (2 sites). Established.
- **0x2140** `VAP_CNTL_STATUS` (R3xx p. 72; `r300_reg.h` `R300_VAP_CNTL_STATUS`):
  `VC_SWAP` bits 1:0 is the endian swap (0 none, 1 16-bit, 2 32-bit, 3 half-dword), `PVS_BYPASS` bit 8 removes the TCL engine from the path, and the read-only busy flags are `PVS_BUSY` 11, `VS_BUSY` 24, `RCP_BUSY` 25, `VTE_BUSY` 26, `MIU_BUSY` 27, `VC_BUSY` 28, `VF_BUSY` 29, `REGPIPE_BUSY` 30 and `VAP_BUSY` 31.
  Established.
- **0x2150** `VAP_PROG_STREAM_CNTL_[0-7]` (R3xx p. 75; Mesa `r300_reg.h` `R300_VAP_PROG_STREAM_CNTL_0`): AMD's R3xx reference (page 75) gives, for each stream element, a 4-bit data type in bits 3:0 (one to four floats, the packed byte and short forms, and the 10-bit and 11-bit vector forms), a skip count in 7:4 and a destination vector location in 12:8. `r300_reg.h` gives the same data-type shift and the first two type values.
  Software expectation: a PM4 header is stored at 0x2150 by the override-rendering and resolve routines (16 sites), and at 0x2154 (entry 1) by `__R300NoGCSetOverrideRendering` in `fglrx_dri64.so` (1 site). Established for entry 0 and the entry 1 seen.
- **0x2180** `VAP_VTX_STATE_CNTL` register (R3xx p. 85; Mesa `r300_reg.h` `R300_VAP_VTX_STATE_CNTL`):
  AMD's R3xx reference (page 85) gives a 2-bit assembly select for each colour, from bits 1:0 for colour 0 upward, with 0 for the vertex colour, 1 for user colour 0 and 2 for user colour 1. `r300_reg.h` gives the colour 0 shift and the same select values.
  Software expectation: a PM4 header is stored by `__R300LoadContext`, `__R300ResolveMultisampledColorBuffer` and `__R300UpdateHWState` (6 sites).
  Established.
- **0x21dc** `VAP_PSC_SGN_NORM_CNTL` (R3xx p. 77; Mesa `r300_reg.h` `R300_VAP_PSC_SGN_NORM_CNTL`): AMD's R3xx reference (page 77) gives a 2-bit normalisation method for each signed stream element, from bits 1:0 for element 0 upward, with 0 for zero-based normalisation, 1 for zero clamped to minus one and 2 for no-zero. AMD lists elements 0 to 15, which fill bits 31:0. `r300_reg.h` has the same three method values and a macro that sets every 2-bit field from bit 0 to bit 30, which is the same sixteen fields.
  Software expectation: a PM4 header is stored by `__R300LoadContext` (2 sites). Established.
- **0x21e0** `VAP_PROG_STREAM_CNTL_EXT_[0-7]` (R3xx p. 76; Mesa `r300_reg.h` `R300_VAP_PROG_STREAM_CNTL_EXT_0`; Linux `R300_VAP_INPUT_ROUTE_1_0`): AMD's R3xx reference (page 76) gives, for each stream element, four 3-bit swizzle selects for x, y, z and w (choose a component, or floating zero or one) and a 4-bit write enable in 15:12, with the same fields for the second element of the pair in 31:16. Mesa's file has the same selects at shifts 0, 3, 6 and 9 and a write enable at shift 12, and the comment that the pattern is set to x, y, z, w in immediate mode. Linux's `r300_reg.h` carries the same comment and layout under the name `R300_VAP_INPUT_ROUTE_1_0` (0x21e4 is `R300_VAP_INPUT_ROUTE_1_1`, on up to 0x21fc).
  Software expectation: a PM4 header is stored at 0x21e0 by the override-rendering routines (16 sites), and at 0x21e4 (entry 1) by `__R300NoGCSetOverrideRendering` in `fglrx_dri64.so` (1 site). Established for entry 0 and the entry 1 seen.
- **0x21e4** `VAP_PROG_STREAM_CNTL_EXT_[0-7]` entry 1 (R3xx p. 76): the swizzle word for the second pair of stream elements.
  `__R300NoGCSetOverrideRendering` (`fglrx_dri64.so`, sha256 f3342b45, at 0x7ba780) stores header 0x879 at 0x7ba93c
  and its data word at 0x7ba954, in the block that the flag bit 18 of the word at +24 of its second argument enables
  (the test at 0x7ba910). The word is the one the routine also stores for entry 0 (header 0x878, store at 0x7ba908): 0xfa88fa88
  when flag bit 26 is set and 0xfb08fa88 when it is clear. The low half is x, y, z, one with all four components enabled;
  the high half is the same in the first case and x, y, zero, one in the second. Established.
  The block's other store, to 0x2154 (header 0x855), carries 0x2702 or 0x2701: type 2 or 1, destination vector 7
  and the last-vector bit, which marks this pair as the end of the vertex stream. Inferred.
- **0x2200** `VAP_PVS_VECTOR_INDX_REG` (R3xx p. 80; Mesa `r300_reg.h` `R300_VAP_PVS_VECTOR_INDX_REG`): AMD's R3xx reference (page 80) gives the octword offset in vector memory where the next write begins, in bits 10:0. `r300_reg.h` puts the shader code start at 0 and the constant start at 512 in the same index space.
  Software expectation: a PM4 header is stored by `__R300ResolveMultisampledColorBuffer` and `__R300TCLFFXProgramNullShader` (4 sites). Established.
- **0x2204** `VAP_PVS_VECTOR_DATA_REG` (R3xx p. 80; `r300_reg.h` none): no public name in the tables read. AMD's R3xx reference (page 80) gives a 32-bit data word for vector memory, used for shader code and constant writes. No driver routine stores a packet header for it. Inferred.
- **0x2208** `VAP_PVS_VECTOR_DATA_REG_128` (R3xx p. 80; `r300_reg.h` `R300_VAP_PVS_UPLOAD_DATA`): a write-only 128-bit datapath to vector memory for the same shader code and constant updates. Established.
- **0x221c** `VAP_CLIP_CNTL` (R3xx p. 71; Mesa `r300_reg.h` `R300_VAP_CLIP_CNTL`): AMD's R3xx reference (page 71) gives six user clip plane enables in bits 5:0, a point-clip mode in 15:14, a clip-disable bit at 16, a cull-only bit at 17 and a boundary-edge highlight bit at 18.
  Software expectation: a PM4 header is stored by the override-rendering routines and `__R300LoadContext` (24 sites).
  Established. radeon_reg.h gives an R100 material register name for the same offset; the R3xx name is used here.
- **0x2220** `VAP_GB_VERT_CLIP_ADJ` (R3xx p. 73; Linux `r300_reg.h` `R300_VAP_CLIP_X_0`, a different name at this offset): the vertical guard-band clip adjust, a 32-bit float that should be 1.0 for no guard band. Established.
- **0x2224** `VAP_GB_VERT_DISC_ADJ` (R3xx p. 73; Linux `r300_reg.h` `R300_VAP_CLIP_X_1`, a different name): the vertical guard-band discard adjust, a 32-bit float that should be 1.0 for no guard band. Established.
- **0x2228** `VAP_GB_HORZ_CLIP_ADJ` (R3xx p. 72; Linux `r300_reg.h` `R300_VAP_CLIP_Y_0`, a different name): the horizontal guard-band clip adjust, a 32-bit float that should be 1.0 for no guard band. Established.
- **0x222c** `VAP_GB_HORZ_DISC_ADJ` (R3xx p. 73; `r300_reg.h` none): the horizontal guard-band discard adjust, a 32-bit float that should be 1.0 for no guard band. Established.
- **0x2230** `VAP_PVS_FLOW_CNTL_ADDRS_[0-15]` (R3xx p. 78; Mesa `r300_reg.h` `R300_VAP_PVS_FLOW_CNTL_ADDRS_0`): AMD's R3xx reference (page 78) gives, for each flow-control entry, an active address in bits 7:0, a loop-count or jump-target field in 15:8 and a last-instruction field in 23:16. Mesa's file gives the same three shifts and a return-instruction field at 24, but defines only entry 0.
  Linux's `r300_reg.h` has no flow-control names: it calls 0x2230 `R300_VAP_CLIP_Y_1` in a block of clip registers that its own comment says was found by experiment alone, and AMD's guide places the guard-band registers at 0x2220 to 0x222c instead. The array bound comes from AMD's guide (page 78), which lists sixteen entries four bytes apart, 0x2230 to 0x226c; neither header gives it.
  Software expectation: a PM4 header is stored at 0x2230 and at 0x2234 (entry 1) by `__R300SetCopyTexturePixelShaderNonIL` in `fglrx_dri64.so` (1 site each).
  Entries 14 and 15 (0x2268 and 0x226c) are stored in `fglrx_dri.so`: 0x2268 by `__deTriangleStrip2SL` and `__deTriangles2SL`, and 0x226c by two unnamed routines (8 sites each for the two offsets).
  Established for the entries seen.
- **0x2268** `VAP_PVS_FLOW_CNTL_ADDRS_[0-15]` entry 14 (R3xx p. 78): a cached one-word state update inside two draw loops.
  `__deTriangles2SL` (`fglrx_dri.so`, sha256 f455f9d5) loads header 0x89a at 0x9d5c08 and 0x9d6788, and
  `__deTriangleStrip2SL` at 0x9d71e4 and 0x9d7cf8, and each stores it with a cached word. Before the store the code tests bit 31 of an array
  descriptor word, compares it with bit 4 of the cached word (kept at -32652 from a context pointer saved on the stack) and, when they differ,
  rewrites bit 4 and emits the pair. The module's symbol table places this code inside `__R200TCLProcessFastMultiDrawElements`. Established.
  The public header for the older chips names this offset `SE_TCL_TEXTURE_PROC_CTL` and bit 4 `TEXMAT_0_ENABLE`
  (xf86-video-ati `radeon_reg.h`, commit 008eb209), which fits a draw loop that switches one transform flag per array;
  the R3xx layout is an address field and does not describe a flag toggle of this kind. Inferred.
- **0x226c** `VAP_PVS_FLOW_CNTL_ADDRS_[0-15]` entry 15 (R3xx p. 78): the same kind of one-bit state update, at a second site.
  In `fglrx_dri.so` (sha256 f455f9d5) the code at 0xa94c28 loads header 0x89b and stores it at 0xa94c50 with a cached word
  kept at +30844 of the context (stored at 0xa94c58), after changing bit 4 of the cached word when bit 31 of an array
  descriptor word differs from a saved value (compare at 0xa94c14 to 0xa94c20). The module's symbol table places this code
  inside `__R100TCLProcessFastMultiDrawElements`. Established. The public header for the older chips
  names the offset `SE_TCL_LIGHT_MODEL_CTL` with bit 4 `RESCALE_NORMALS`, again a mode flag. Inferred.
- **0x2284** `VAP_PVS_STATE_FLUSH_REG` (R3xx p. 80; `r300_reg.h` `R300_VAP_PVS_STATE_FLUSH_REG`): a write-only register whose write forces a flush of the vertex shader's state control for its code and constant memories. Established.
- **0x2288** `VAP_PVS_VTX_TIMEOUT_REG` (R3xx p. 80; Mesa `r300_reg.h` `VAP_PVS_VTX_TIMEOUT_REG`): AMD's R3xx reference (page 80) gives a 32-bit core-clock count, default 0xffffffff, that bounds how long the input controller waits for the next vertex before it submits what it has.
  `r300_reg.h` gives two chip-specific values, 0x00750000 and 0x0000ffff, which AMD does not list.
  Software expectation: a PM4 header is stored by `__R300LoadContext` (2 sites). Established for the register; the value the driver writes is not read.
- **0x2290** `VAP_PVS_FLOW_CNTL_LOOP_INDEX_[0-15]` (R3xx p. 79; Mesa `r300_reg.h` `R300_VAP_PVS_FLOW_CNTL_LOOP_INDEX_0`): AMD's R3xx reference (page 79) gives a loop index init value in bits 7:0 and a signed step in bits 15:8. `r300_reg.h` gives the same two shifts. No driver routine stores a packet header for it. Inferred.
- **0x22d0** `VAP_PVS_CODE_CNTL_0` (R3xx p. 77; Mesa `r300_reg.h` `R300_VAP_PVS_CODE_CNTL_0`): AMD's R3xx reference (page 77) gives the first shader instruction in bits 9:0, the instruction that last writes the clip position in 19:10 and the last instruction in 29:20.
  `r300_reg.h` gives the same three shifts, 0, 10 and 20.
  Software expectation: a PM4 header is stored by `__R300ResolveMultisampledColorBuffer` and `__R300TCLFFXProgramNullShader` (4 sites). Established.
- **0x22d4** `VAP_PVS_CONST_CNTL` (R3xx p. 78; Mesa `r300_reg.h` `R300_VAP_PVS_CONST_CNTL`): AMD's R3xx reference (page 78) gives the constant base offset in bits 7:0 and the maximum constant address in 23:16. `r300_reg.h` gives the same two fields.
  Software expectation: a PM4 header is stored by `__R300ResolveMultisampledColorBuffer` and `__R300TCLFFXProgramNullShader` (4 sites). Established.
- **0x22d8** `VAP_PVS_CODE_CNTL_1` (R3xx p. 78; Mesa `r300_reg.h` `R300_VAP_PVS_CODE_CNTL_1`): AMD's R3xx reference (page 78) gives the last instruction that reads input vertex memory in bits 9:0. `r300_reg.h` gives the same field at shift 0.
  Software expectation: a PM4 header is stored by `__R300ResolveMultisampledColorBuffer` and `__R300TCLFFXProgramNullShader` (4 sites). Established.
- **0x22dc** `VAP_PVS_FLOW_CNTL_OPC` (R3xx p. 79; Mesa `r300_reg.h` `R300_VAP_PVS_FLOW_CNTL_OPC`): AMD's R3xx reference (page 79) gives a 2-bit opcode for each of sixteen flow-control entries (0 none, 1 jump, 2 loop, 3 subroutine call), and `r300_reg.h` gives the same encodings. No driver routine stores a packet header for it. Inferred.
The registers from 0x2300 to 0x24ac are the immediate-vertex ports. AMD's description of vertex state control (R5xx section 7.4.6) says this input path is meant for OpenGL immediate mode and display-list processing. The shipped driver feeds it one vertex at a time: it writes the vertex's attributes to the ports in type-0 packets (the packet framing is in the [3D state page](../../software/model-contract/r300-stream-3d-state.md)), position last, and writes zero to the end-of-packet port after the last vertex. The header values below are the type-0 headers the 6.5.30 `fglrx_dri.so` builds, in the form `(words - 1) << 16 | (offset / 4)`. Rows say Inferred where the part of the vertex a port carries rests on AMD's vertex-parameter table and the GL entry point that builds the header, since neither document names the port by its role.

- **0x2300** `VAP_VTX_ST_POS_0_X_4` register (R3xx p. 88; `r300_reg.h` none):
  X word of the four-word position of vertex stream 0. X, Y, Z and W take 0x2300 to 0x230c in order, and AMD's vertex-parameter table (R5xx section 7.2) calls the first of them X0 of Position0.
  Software expectation: `fglrx_dri.so` builds the four-word header 0x308c0 at 0x797804, ahead of four floats copied from a vertex array, and the one-word header 0x8c0, a write of this word alone, at 0x795e54. Inferred.
- **0x2304** `VAP_VTX_ST_POS_0_Y_4` register (R3xx p. 89; `r300_reg.h` none):
  Y word, the second of the four position floats that follow header 0x308c0. AMD's table names it Y0 of Position0.
  Software expectation: `fglrx_dri.so` builds that header at 0x797804. Inferred.
- **0x2308** `VAP_VTX_ST_POS_0_Z_4` register (R3xx p. 89; `r300_reg.h` none):
  Z word, the third position float behind header 0x308c0; AMD's table names it Z0 of Position0.
  Software expectation: the same four-word header is built at 0x797804 in `fglrx_dri.so`. Inferred.
- **0x230c** `VAP_VTX_ST_POS_0_W_4` register (R3xx p. 88; `r300_reg.h` none):
  W word, the fourth position float behind header 0x308c0. AMD's table describes W0 as either W or the reciprocal of homogeneous W.
  Software expectation: the four-word header is built at 0x797804 in `fglrx_dri.so`. Inferred.
- **0x2310** `VAP_VTX_ST_NORM_0_X` register (R3xx p. 87; `r300_reg.h` none):
  X word of the current vertex normal. The three-word normal write covers 0x2310 to 0x2318, and AMD's table names the parts Nx0, Ny0 and Nz0.
  Software expectation: `fglrx_dri.so` builds the three-word header 0x208c4 at 0x7ba400, at 0x796990 and, in the glNormal3fv handler, at 0x805358. Inferred.
- **0x2314** `VAP_VTX_ST_NORM_0_Y` register (R3xx p. 87; `r300_reg.h` none):
  Y word of the vertex normal, the second float behind header 0x208c4; AMD's table names it Ny0.
  Software expectation: that header is built at 0x7ba400 in `fglrx_dri.so`. Inferred.
- **0x2318** `VAP_VTX_ST_NORM_0_Z` register (R3xx p. 87; `r300_reg.h` none):
  Z word of the vertex normal, the third float behind header 0x208c4; AMD's table names it Nz0.
  Software expectation: that header is built at 0x796990 in `fglrx_dri.so`. Inferred.
- **0x231c** `VAP_VTX_ST_PVMS` register (R3xx p. 89; `r300_reg.h` none):
  Per-vertex matrix select for vertex blending, four 8-bit fixed-point values packed into one word (AMD's table, PVMS, a pre-transform parameter).
  Software expectation: no header-shaped constant in `fglrx_dri.so` covers this offset. Inferred.
- **0x2320** `VAP_VTX_ST_CLR_[0-7]_R` register (R3xx p. 86; `r300_reg.h` none):
  Red word of colour set n, where set 0 is at 0x2320 and the other seven follow at 16-byte steps up to 0x2390. AMD's table lists eight colours per vertex: colour 0 is typically diffuse, colour 1 specular and colours 2 to 7 carry GL material state per vertex.
  Software expectation: `fglrx_dri.so` builds the three-word header 0x208c8 for set 0 at 0x88c858, and the four-word headers 0x308cc to 0x308e4 for sets 1 to 7 at 0x755c2c, 0x755c6c, 0x755c88, 0x755ca4, 0x755cc0, 0x755cdc and 0x755cf8, each beside four floats from the driver's material records. Inferred.
- **0x2324** `VAP_VTX_ST_CLR_[0-7]_G` register (R3xx p. 86; `r300_reg.h` none):
  Green word of colour set n, the second float of a colour write; set 1 is the secondary colour that the glSecondaryColor3f handlers write behind the three-word header 0x208cc.
  Software expectation: `fglrx_dri.so` builds that header at 0x77c458. Inferred.
- **0x2328** `VAP_VTX_ST_CLR_[0-7]_B` register (R3xx p. 86; `r300_reg.h` none):
  Blue word of colour set n, the third float of a colour write that starts at the set's red word.
  Software expectation: `fglrx_dri.so` builds the three-word header 0x208c8 at 0x88c858 and the four-word headers from 0x755c2c. Inferred.
- **0x232c** `VAP_VTX_ST_CLR_[0-7]_A` register (R3xx p. 86; `r300_reg.h` none):
  Alpha word of colour set n, the fourth float, which only the four-word colour headers reach.
  Software expectation: `fglrx_dri.so` builds the four-word header 0x308d0 for set 2 at 0x755c6c, and no header of set 0 reaches this word. Inferred.
- **0x23a0** `VAP_VTX_ST_TEX_[0-7]_S` register (R3xx p. 90; `r300_reg.h` none):
  S word of texture coordinate set n, with set 0 at 0x23a0 and the other seven at 16-byte steps up to 0x2410. Texture coordinates are floats in the order S, T, R, Q (AMD's table, texture sets 0 to 5).
  Software expectation: `fglrx_dri.so` builds the three-word header 0x208e8 at 0x78c79c, the two-word header 0x108e8 at 0x7bc0dc and the glMultiTexCoord2fARB handler's copy at 0x7cb75c. Inferred.
- **0x23a4** `VAP_VTX_ST_TEX_[0-7]_T` register (R3xx p. 90; `r300_reg.h` none):
  T word of texture coordinate set n, the second float of a coordinate write.
  Software expectation: the two-word header 0x108e8 is built at 0x7ca798 in the glTexCoord2f handler of `fglrx_dri.so`. Inferred.
- **0x23a8** `VAP_VTX_ST_TEX_[0-7]_R` register (R3xx p. 90; `r300_reg.h` none):
  R word of texture coordinate set n, the third float; AMD says the third and fourth coordinates have many uses.
  Software expectation: `fglrx_dri.so` builds the three-word header 0x208e8 at 0x7cb99c in the glMultiTexCoord3fARB handler. Inferred.
- **0x23ac** `VAP_VTX_ST_TEX_[0-7]_Q` register (R3xx p. 90; `r300_reg.h` none):
  Q word of texture coordinate set n, the fourth float, written only by four-word coordinate calls.
  Software expectation: `fglrx_dri.so` builds the four-word header 0x308e8 at 0x7cbbdc in the glMultiTexCoord4fARB handler. Inferred.
- **0x2420** `VAP_VTX_ST_PNT_SPRT_SZ` register (R3xx p. 88; `r300_reg.h` none):
  Point size modifier for point sprites, a float that applies after vertex processing (AMD's table: point size modifier, post-transform only).
  Software expectation: `fglrx_dri.so` builds the one-word header 0x908 for it once, at 0x8af638, in a routine that writes blit data. Inferred.
- **0x2424** `VAP_VTX_ST_DISC_FOG` register (R3xx p. 87; `r300_reg.h` none):
  Discrete fog value of the vertex, a float used after vertex processing (AMD's table: fog value, post-transform only).
  Software expectation: `fglrx_dri.so` builds the one-word header 0x909 at 0x79aeb0 in a primitive routine whose vertex format carries a fog term, and in nineteen more. Inferred.
- **0x2428** `VAP_VTX_ST_SHININESS_0` register (R3xx p. 89; `r300_reg.h` none):
  Front-face shininess exponent for per-vertex GL material support, a float (AMD's table lists Shininess0 and Shininess1 for that).
  Software expectation: `fglrx_dri.so` builds the one-word header 0x90a at 0x755d0c beside the word at context offset +3120, which the glMateriali handler fills at 0x88a390 for face 0x404. Inferred.
- **0x242c** `VAP_VTX_ST_SHININESS_1` register (R3xx p. 90; `r300_reg.h` none):
  Back-face shininess exponent, a float, the second of the two shininess words AMD's table lists for per-vertex GL material.
  Software expectation: `fglrx_dri.so` builds the one-word header 0x90b at 0x755d50 beside the word at context offset +3212, which the glMateriali handler fills for face 0x405. Inferred.
- **0x2430** `VAP_VTX_ST_BLND_WT_[0-3]` register (R3xx p. 86; `r300_reg.h` none):
  Vertex blend weight n, a float; the four weights take 0x2430 to 0x243c, and AMD's table lists up to five blend weights per vertex.
  Software expectation: `fglrx_dri.so` builds the one-word header 0x90c at 0x7cfff4 in the glWeightfvARB handler and the headers 0x90d to 0x90f beside it at 0x79aebc, 0x79ae9c and 0x79aea4. Inferred.
- **0x2440** `VAP_VTX_ST_POS_1_X` register (R3xx p. 89; `r300_reg.h` none):
  X word of the second position, which AMD's table says is the vertex position for blending. The write covers X, Y, Z and W at 0x2440 to 0x244c.
  Software expectation: `fglrx_dri.so` builds the four-word header 0x30910 at 0x79aef0 and the two-word and three-word forms in the glVertexStream2dATI and glVertexStream3dATI handlers at 0x81c184 and 0x81cb48. Inferred.
- **0x2444** `VAP_VTX_ST_POS_1_Y` register (R3xx p. 89; `r300_reg.h` none):
  Y word of the second position, the second float behind header 0x30910, 0x20910 or 0x10910.
  Software expectation: `fglrx_dri.so` builds the two-word header 0x10910 at 0x81c184. Inferred.
- **0x2448** `VAP_VTX_ST_POS_1_Z` register (R3xx p. 89; `r300_reg.h` none):
  Z word of the second position, the third float behind header 0x30910 or 0x20910.
  Software expectation: `fglrx_dri.so` builds the three-word header 0x20910 at 0x81cb48. Inferred.
- **0x244c** `VAP_VTX_ST_POS_1_W` register (R3xx p. 89; `r300_reg.h` none):
  W word of the second position, written only by the four-word form.
  Software expectation: `fglrx_dri.so` builds the four-word header 0x30910 at 0x79aef0. Inferred.
- **0x2450** `VAP_VTX_ST_NORM_1_X` register (R3xx p. 87; `r300_reg.h` none):
  X word of the second vertex normal (AMD's Nx1, a pre-transform parameter beside Position1); Y and Z follow at 0x2454 and 0x2458.
  Software expectation: `fglrx_dri.so` builds the three-word header 0x20914 at 0x81dcc0 in the glNormalStream3dATI handler. Inferred.
- **0x2454** `VAP_VTX_ST_NORM_1_Y` register (R3xx p. 87; `r300_reg.h` none):
  Y word of the second vertex normal, the second float behind header 0x20914.
  Software expectation: that header is built at 0x79d3f8 in `fglrx_dri.so`. Inferred.
- **0x2458** `VAP_VTX_ST_NORM_1_Z` register (R3xx p. 88; `r300_reg.h` none):
  Z word of the second vertex normal, the third float behind header 0x20914.
  Software expectation: that header is built at 0x81dcc0 in `fglrx_dri.so`. Inferred.
- **0x245c** `VAP_VTX_ST_EDGE_FLAGS` register (R3xx p. 87; `r300_reg.h` none):
  Edge flag of the vertex: one bit that says whether the edge leaving this vertex is drawn in wireframe fill (AMD's edge-flag description, R5xx section 7.4.3).
  Software expectation: `fglrx_dri.so` builds the one-word header 0x917 for it at 0x7aa47c in the glEdgeFlag handler and at 0x7b4f14 in the wireframe triangle routine. Inferred.
- **0x2460** `VAP_VTX_ST_USR_CLR_R` register (R3xx p. 91; `r300_reg.h` none):
  Red word of the current colour, the primary colour that glColor sets (AMD calls it the user colour). Colour writes cover 0x2460 to 0x246c in the order R, G, B and A.
  Software expectation: `fglrx_dri.so` builds the three-word header 0x20918 at 0x77afd8 in the glColor3f handler and the four-word header 0x30918 at 0x77b098 in the glColor4f handler. Inferred. Linux's `r300_reg.h` (line 367) names 0x2464 `R300_VAP_VTX_COLOR_R`, one word later than the driver's red; AMD's table puts red at 0x2460, so the Linux name is the shifted one.
- **0x2464** `VAP_VTX_ST_USR_CLR_G` register (R3xx p. 90; `r300_reg.h` `R300_VAP_VTX_COLOR_R`):
  Green word of the current colour, the second float of a colour write.
  Software expectation: the three-word header 0x20918 starts at 0x2460, so green is its second word (0x77afd8 in `fglrx_dri.so`). Inferred.
- **0x2468** `VAP_VTX_ST_USR_CLR_B` register (R3xx p. 90; `r300_reg.h` `R300_VAP_VTX_COLOR_G`):
  Blue word of the current colour, the third float of a colour write.
  Software expectation: the three-word header 0x20918 puts blue third (0x77afd8 in `fglrx_dri.so`). Inferred.
- **0x246c** `VAP_VTX_ST_USR_CLR_A` register (R3xx p. 90; `r300_reg.h` `R300_VAP_VTX_COLOR_B`):
  Alpha word of the current colour, written only when the call passes four floats.
  Software expectation: `fglrx_dri.so` builds the four-word header 0x30918 at 0x77b098 in the glColor4f handler. Inferred.
- **0x2470** `VAP_VTX_ST_CLR_[0-7]_PKD` register (R3xx p. 86; `r300_reg.h` none):
  Packed colour word of colour set n, four 8-bit channels in one word (AMD lists the register as write-only, one per colour set at 4-byte steps from 0x2470 to 0x248c).
  Software expectation: no header built in `fglrx_dri.so` reaches set 0's packed word, and the one-word header 0x91d at 0x77c5e0 writes set 1's at 0x2474. Inferred.
- **0x2490** `VAP_VTX_ST_POS_0_X_2` register (R3xx p. 88; `r300_reg.h` `R300_VAP_VTX_POS_0_X_1`):
  X word of the two-component position, a write-only form that carries X and Y at 0x2490 and 0x2494 (Linux says it serves glVertex2).
  Software expectation: `fglrx_dri.so` builds the two-word header 0x10924 at 0x7a8d98 in the glVertex2fv handler. Inferred.
- **0x2494** `VAP_VTX_ST_POS_0_Y_2` register (R3xx p. 88; `r300_reg.h` `R300_VAP_VTX_POS_0_Y_1`):
  Y word of the two-component position, the second float behind header 0x10924.
  Software expectation: that header is built at 0x7a8d98 in `fglrx_dri.so`. Inferred.
- **0x2498** `VAP_VTX_ST_NORM_0_PKD` register (R3xx p. 87; `r300_reg.h` none):
  Packed normal 0 word: the PKD in its name marks the single-word form of normal 0, as 0x249c does for the colour, and AMD lists it as write-only.
  Software expectation: no packet header built in `fglrx_dri.so` reaches this offset. Inferred.
- **0x249c** `VAP_VTX_ST_USR_CLR_PKD` register (R3xx p. 91; `r300_reg.h` `R300_VAP_VTX_COLOR_PKD`):
  Packed current colour, one word of four 8-bit channels written by the glColor ub calls (AMD lists it as write-only).
  Software expectation: `fglrx_dri.so` builds the one-word header 0x927 at 0x77b2cc in the glColor3ub handler and at 0x7b97c4 in a vertex-array element routine. Inferred.
- **0x24a0** `VAP_VTX_ST_POS_0_X_3` register (R3xx p. 88; `r300_reg.h` `R300_VAP_VTX_POS_0_X_2`):
  X word of the three-component position that glVertex3 writes, a write-only form at 0x24a0 to 0x24a8; Linux also ties it to glVertex3.
  Software expectation: `fglrx_dri.so` builds the three-word header 0x20928 at 0x7a8e18 in the glVertex3fv handler and at 0x7b9424 in a vertex-array element routine. Inferred.
- **0x24a4** `VAP_VTX_ST_POS_0_Y_3` register (R3xx p. 88; `r300_reg.h` `R300_VAP_VTX_POS_0_Y_2`):
  Y word of the three-component position, the second float behind header 0x20928.
  Software expectation: that header is built at 0x7a8e18 in `fglrx_dri.so`. Inferred.
- **0x24a8** `VAP_VTX_ST_POS_0_Z_3` register (R3xx p. 89; `r300_reg.h` `R300_VAP_VTX_POS_0_Z_2`):
  Z word of the three-component position, the last float behind header 0x20928; the element routines read at 0x7b9400 and 0x7bc080 store it as the final word of the vertex.
  Software expectation: `fglrx_dri.so` builds that header at 0x7b9424 and stores its third float at 0x7b9450. Inferred.
- **0x24ac** `VAP_VTX_ST_END_OF_PKT` register (R3xx p. 87; `r300_reg.h` `R300_VAP_VTX_END_OF_PKT`):
  End-of-packet port. Writing 0 after the last vertex of a primitive closes the packet; AMD's vertex-flow text says an end-of-packet flag rides with the last vector.
  Software expectation: in `fglrx_dri.so` (sha256 f455f9d53d95b6e421b0c8d6d5305872f423959308f1ca3dc68743c42a020609) one routine builds the one-word header 0x92b at 0x795f6c, stores it at 0x795f70 and stores a zero word after it at 0x795f7c; a draw-arrays routine builds the same header at 0x7c4fc4, stores it at 0x7c5054 and stores the zero word at 0x7c5058 when it finishes. Inferred.

### Elements of the register arrays

The entries above describe each array through its first register. The tables here give the later elements the 6.5.30 `fglrx_dri.so` writes, one row each, with the value or the header the driver builds and the address where it builds it. Every row gives the unit or element number in its own cell, and the Rating column says how far the row is read.

The first table covers the four texture units that the pixel-map setup routine at 0x820c80 programs (488 bytes, read in full). It writes units 1 to 4, one register at a time, as one-register type-0 headers (0x1101 to 0x1104 for the first filter register of each unit, 0x1111 to 0x1114, 0x1121 to 0x1124, 0x1131 to 0x1134 and 0x1151 to 0x1154 for the others) each followed by one data word. The format words select a single 32-bit float component per unit and route it to the red, green, blue and alpha input of the shader in turn, which reads as one channel of a pixel-map lookup per unit, an inference from the single-channel formats. AMD's field tables for the four register kinds are R3xx p. 50 to 57.

| Offset | Element | Unit | Value | Setting | Effect | Header at | Rating |
|---|---|---|---|---|---|---|---|
| 0x4404 | `TX_FILTER0_1` | 1 | `0x10000a90` | S wraps, T and R clamp | point filter, no mip, unit 1 | at 0x820cd8 | Established |
| 0x4408 | `TX_FILTER0_2` | 2 | `0x20000a90` | S wraps, T and R clamp | point filter, no mip, unit 2 | at 0x820d48 | Established |
| 0x440c | `TX_FILTER0_3` | 3 | `0x30000a90` | S wraps, T and R clamp | point filter, no mip, unit 3 | at 0x820dcc | Established |
| 0x4410 | `TX_FILTER0_4` | 4 | `0x40000a90` | S wraps, T and R clamp | point filter, no mip, unit 4 | at 0x820e44 | Established |
| 0x4444 | `TX_FILTER1_1` | 1 | `0x00000000` | no chroma key, unit 1 | no LOD bias, plain rounding | at 0x820ccc | Established |
| 0x4448 | `TX_FILTER1_2` | 2 | `0x00000000` | no chroma key, unit 2 | no LOD bias, plain rounding | at 0x820d1c | Established |
| 0x444c | `TX_FILTER1_3` | 3 | `0x00000000` | no chroma key, unit 3 | no LOD bias, plain rounding | at 0x820da8 | Established |
| 0x4450 | `TX_FILTER1_4` | 4 | `0x00000000` | no chroma key, unit 4 | no LOD bias, plain rounding | at 0x820e2c | Established |
| 0x4484 | `TX_FORMAT0_1` | 1 | computed | width from context +2828 | height field 1, unit 1 | at 0x820cbc | Inferred |
| 0x4488 | `TX_FORMAT0_2` | 2 | computed | width from context +2840 | height field 1, unit 2 | at 0x820d28 | Inferred |
| 0x448c | `TX_FORMAT0_3` | 3 | computed | width from context +2852 | height field 1, unit 3 | at 0x820db0 | Inferred |
| 0x4490 | `TX_FORMAT0_4` | 4 | computed | width from context +2864 | height field 1, unit 4 | at 0x820e24 | Inferred |
| 0x44c4 | `TX_FORMAT1_1` | 1 | `0x0012081b` | 32-bit float texel, red only | other channels read zero | at 0x820ce4 | Established |
| 0x44c8 | `TX_FORMAT1_2` | 2 | `0x0010481b` | 32-bit float texel, green only | other channels read zero | at 0x820d14 | Established |
| 0x44cc | `TX_FORMAT1_3` | 3 | `0x0002481b` | 32-bit float texel, blue only | other channels read zero | at 0x820da0 | Established |
| 0x44d0 | `TX_FORMAT1_4` | 4 | `0x0012401b` | 32-bit float texel, alpha only | other channels read zero | at 0x820e10 | Established |
| 0x4544 | `TX_OFFSET_1` | 1 | computed | base plus 8 times stride | map address of unit 1 | at 0x820ca8 | Inferred |
| 0x4548 | `TX_OFFSET_2` | 2 | computed | base plus 12 times stride | map address of unit 2 | at 0x820d5c | Inferred |
| 0x454c | `TX_OFFSET_3` | 3 | computed | base plus 16 times stride | map address of unit 3 | at 0x820d90 | Inferred |
| 0x4550 | `TX_OFFSET_4` | 4 | computed | base plus 20 times stride | map address of unit 4 | at 0x820dfc | Inferred |

The next table covers the interpolator, code-address, output-format and render-target arrays whose later elements the driver writes inside a longer packet. A row names the packet header and where the driver builds it. Values come from the shader program record and the context, so no literal is given.

| Offset | Element | Index | Words | Setting | Effect | Header at | Rating |
|---|---|---|---|---|---|---|---|
| 0x4314 | `RS_IP_1` | 1 | 8 from 0x4310 | texture pointer, interpolator 1 | colour pointer and swizzle 1 | at 0x6f98dc | Inferred |
| 0x4318 | `RS_IP_2` | 2 | 8 from 0x4310 | texture pointer, interpolator 2 | colour pointer and swizzle 2 | at 0x6f98dc | Inferred |
| 0x431c | `RS_IP_3` | 3 | 8 from 0x4310 | texture pointer, interpolator 3 | colour pointer and swizzle 3 | at 0x6f98dc | Inferred |
| 0x4320 | `RS_IP_4` | 4 | 8 from 0x4310 | texture pointer, interpolator 4 | colour pointer and swizzle 4 | at 0x6f98dc | Inferred |
| 0x4324 | `RS_IP_5` | 5 | 8 from 0x4310 | texture pointer, interpolator 5 | colour pointer and swizzle 5 | at 0x6f98dc | Inferred |
| 0x4328 | `RS_IP_6` | 6 | 8 from 0x4310 | texture pointer, interpolator 6 | colour pointer and swizzle 6 | at 0x6f98dc | Inferred |
| 0x432c | `RS_IP_7` | 7 | 8 from 0x4310 | texture pointer, interpolator 7 | colour pointer and swizzle 7 | at 0x6f98dc | Inferred |
| 0x4614 | `US_CODE_ADDR_1` | 1 | 4 from 0x4610 | ALU segment of level 1 | texture segment of level 1 | at 0x6f94e4 | Inferred |
| 0x4618 | `US_CODE_ADDR_2` | 2 | 4 from 0x4610 | ALU segment of level 2 | texture segment of level 2 | at 0x6f94e4 | Inferred |
| 0x461c | `US_CODE_ADDR_3` | 3 | 4 from 0x4610 | ALU segment of level 3 | texture segment of level 3 | at 0x6f94e4 | Inferred |
| 0x46a8 | `US_OUT_FMT_1` | 1 | 4 from 0x46a4 | output format of target 1 | component select, target 1 | at 0x76df90 | Inferred |
| 0x46ac | `US_OUT_FMT_2` | 2 | 4 from 0x46a4 | output format of target 2 | component select, target 2 | at 0x76df90 | Inferred |
| 0x46b0 | `US_OUT_FMT_3` | 3 | 4 from 0x46a4 | output format of target 3 | component select, target 3 | at 0x76df90 | Inferred |
| 0x4e2c | `RB3D_COLOROFFSET1` | 1 | 1 | base address of target 1 | header 0x138b | at 0x76e3c0 | Inferred |
| 0x4e30 | `RB3D_COLOROFFSET2` | 2 | 1 | base address of target 2 | header 0x138c | at 0x76e3b0 | Inferred |
| 0x4e34 | `RB3D_COLOROFFSET3` | 3 | 1 | base address of target 3 | header 0x138d | at 0x76e3dc | Inferred |
| 0x4e3c | `RB3D_COLORPITCH1` | 1 | 1 | pitch and format of target 1 | header 0x138f | at 0x76e3b8 | Inferred |
| 0x4e40 | `RB3D_COLORPITCH2` | 2 | 1 | pitch and format of target 2 | header 0x1390 | at 0x76e3d0 | Inferred |
| 0x4e44 | `RB3D_COLORPITCH3` | 3 | 1 | pitch and format of target 3 | header 0x1391 | at 0x76e3e8 | Inferred |
| 0x2154 | `VAP_PROG_STREAM_CNTL_1` | 1 | 1 | stream word of element pair 1 | header 0x855 | at 0x76d66c | Inferred |
| 0x2234 | `VAP_PVS_FLOW_CNTL_ADDRS_1` | 1 | 5 from 0x2224 | flow-control address word 1 | header 0x40889 | at 0x76dbc8 | Inferred |

### Display and engine registers written by the X module

These rows cover registers of the 6.5.30 `fglrx_drv.so` (sha256 4f9aef0ff903012100fa6cafbd7a3123e5b987a2984acb1beb8a968dd5903416) that the access tables list as read or written with no role, plus the four ring-buffer registers its helper routines write. The names are Linux's `radeon_reg.h` names for the offset and the bit meanings are that header's, except 0x3c4 and 0x3c8, where Linux has two names and the M56 reference's VGA port names (a later chip) are used. The routines carry the names and structure of the public Radeon X driver, so Linux's bit meanings are used as the working reading. Each row gives the value or mask the code stores, the routine's purpose and the address of one store. The ring-buffer helpers write through their first argument, the register base, and the others through the driver record's aperture pointer. At 0x42bfac the ring-registration helper keeps bits 31:28 of the write-pointer delay register and ORs in a configured word. At 0x42bfe4 it clears the size, block-size and fetch fields of the ring control register (mask 0xfff3c0c0), sets the size field to the result of a helper call minus one (six bits), the block-size field to 0x3f and the fetch field from a configuration word shifted left by 18. The writeback helper at 0x42c1c0 stores the word at +44 of its second argument plus 512 as the read-pointer address (what that word holds is not established) and clears bit 27 of the ring control register, which is the update-disable bit in Linux.

| Offset | Name | Value | Use | Effect | Site | Rating |
|---|---|---|---|---|---|---|
| 0x54 | `CRTC_EXT_CNTL` | `0x400` and `0x8000` ORed | blank path, CRT probe | display off, CRT on | at 0x41104c and 0x4117e4 | Inferred |
| 0xb4 | `PALETTE_DATA` | one word per entry | palette load loop | writes colour table entries | at 0x4196c8 | Inferred |
| 0x1a8 | `MDGPIO_MASK` | saved copy written back | console mode restore | puts the GPIO mask back | at 0x41de60 | Inferred |
| 0x1ac | `MDGPIO_A` | `0x400` ORed | frame lock sync | raises GPIO output bit 10 | at 0x4210b0 | Inferred |
| 0x1b0 | `MDGPIO_EN` | `0x4000` or `0x80000` ORed | multiplexer setup | enables one GPIO output | at 0x411cc4 | Inferred |
| 0x220 | `CRTC_OFFSET_RIGHT` | frame offset | stereo frame adjust | right-eye scan-out start | at 0x4229b8 | Inferred |
| 0x224 | `CRTC_OFFSET` | frame offset | frame adjust | scan-out start address | at 0x42299c | Inferred |
| 0x228 | `CRTC_OFFSET_CNTL` | bits changed in place | stereo enable | offset control bits | at 0x43f468 and 0x422974 | Inferred |
| 0x22c | `CRTC_PITCH` | saved +112 written back | CRTC register restore | scan-out pitch put back | at 0x41bd6c | Inferred |
| 0x280 | `DAC_EXT_CNTL` | saved +640 written back | CRT presence probe | DAC control put back | at 0x4118d4 | Inferred |
| 0x284 | `FP_GEN_CNTL` | `0x5` ORed | panel power-up | flat panel on, TMDS on | at 0x41e148 | Inferred |
| 0x2d0 | `LVDS_GEN_CNTL` | `0x2` ORed | display blank | LVDS display disable | at 0x41103c | Inferred |
| 0x324 | `CRTC2_OFFSET` | frame offset | second head adjust | second scan-out start | at 0x422770 | Inferred |
| 0x328 | `CRTC2_OFFSET_CNTL` | field update in place | second head offset | second offset control | at 0x42277c | Inferred |
| 0x410 | `OV0_REG_LOAD_CNTL` | `0x1` ORed | overlay update lock | locks overlay register load | at 0x43a4d8 | Inferred |
| 0x428 | `OV0_P1_V_ACCUM_INIT` | set per frame | overlay show | vertical accumulator start | at 0x43e298 | Inferred |
| 0x440 | `OV0_VID_BUF0_BASE_ADRS` | buffer address | overlay show or move | overlay buffer 0 base | at 0x43e49c | Inferred |
| 0x494 | `OV0_P1_X_START_END` | plane 1 span | overlay show, plane 1 | first plane x range | at 0x43e460 | Inferred |
| 0x498 | `OV0_P2_X_START_END` | plane 2 span | overlay show, plane 2 | second plane x range | at 0x43e464 | Inferred |
| 0x49c | `OV0_P3_X_START_END` | plane 3 span | overlay show, plane 3 | third plane x range | at 0x43e468 | Inferred |
| 0x4e4 | `OV0_VIDEO_KEY_CLR_LOW` | `0xff004` | source colour key | low end of key colour | at 0x43d814 | Inferred |
| 0x4e8 | `OV0_VIDEO_KEY_CLR_HIGH` | `0x3ffc07` | source colour key | high end of key colour | at 0x43d820 | Inferred |
| 0x4f4 | `OV0_KEY_CNTL` | key mode word | destination key set | key compare control | at 0x43d720 | Inferred |
| 0x800 | `TV_MASTER_CNTL` | saved +2048 written back | CRT presence probe | TV encoder master control | at 0x411b70 | Inferred |
| 0x82c | `TV_FTOTAL` | saved +320 written back | TV register restore | frame total lines | at 0x41c10c | Inferred |
| 0x834 | `TV_FRESTART` | saved +316 written back | TV timing restore | frame restart position | at 0x41c104 | Inferred |
| 0x838 | `TV_HRESTART` | saved +312 written back | TV timing reload | line restart position | at 0x41c0f4 | Inferred |
| 0x83c | `TV_VRESTART` | saved +308 written back | TV restart restore | vertical restart position | at 0x41c0fc | Inferred |
| 0x844 | `TV_HOST_WRITE_DATA` | one word per store | encoder RAM write | data for encoder RAM | at 0x43ffd4 | Inferred |
| 0x848 | `TV_HOST_RD_WT_CNTL` | `0x0` stored to idle | encoder RAM access | starts host read or write | at 0x4400a0 | Inferred |
| 0x85c | `TV_Y_RISE_CNTL` | saved +368 written back | TV luma restore | luma rise control | at 0x41c274 | Inferred |
| 0x888 | `TV_PRE_DAC_MUX_CNTL` | `0x1806667` or `0x1f56667` | TV connect probe | selects DAC inputs | at 0x4119e4 | Inferred |
| 0x88c | `TV_DAC_CNTL` | masked update | blank and probe | TV DAC power control | at 0x41101c | Inferred |
| 0x8ac | `TV_UV_ADR` | `0xc8` | timing code reload | chroma table address | at 0x44021c | Inferred |
| 0xb00 | `SURFACE_CNTL` | `0x100` ORed | cursor image load | surface translation disable | at 0x40dc60 | Inferred |
| 0xd14 | `DISP_HW_DEBUG` | saved +132 written back | CRTC register reload | display debug word | at 0x41bdc8 | Inferred |
| 0xd64 | `DISP_OUTPUT_CNTL` | saved +144 written back | CRTC output reload | display output routing | at 0x41bdac | Inferred |
| 0xd6c | `DISP_TV_OUT_CNTL` | saved +148 written back | TV output reload | TV output routing | at 0x41c0dc | Inferred |
| 0x16c0 | `DP_CNTL` | `0x3` | solid fill setup | left to right, top to bottom | at 0x40acfc | Inferred |
| 0x16e0 | `DEFAULT_OFFSET` | default offset routine result | buffer select | 2D destination base | at 0x40ccf8 | Inferred |
| 0x1704 | `FLUSH_1` | `0x1` | screen copy setup | 2D engine flush | at 0x40b28c | Inferred |
| 0x1c3c | `RB3D_CNTL` | `0x0` | engine start-up | 3D control cleared | at 0x40ab78 | Inferred |
| 0x700 | `CP_RB_BASE` | ring base from the record | ring registration | start of command ring | at 0x42c03c | Inferred |
| 0x704 | `CP_RB_CNTL` | size, block and fetch fields | ring registration | ring size and fetch mode | at 0x42c024; bit 27 cleared at 0x42c1e0 | Inferred |
| 0x70c | `CP_RB_RPTR_ADDR` | word at +44 of the second argument plus 512 | read pointer writeback | where the chip stores its read pointer | at 0x42c1cc | Inferred |
| 0x718 | `CP_RB_WPTR_DELAY` | keeps bits 31:28 | ring registration | write pointer delay | at 0x42bfb0 | Inferred |

### Shader constant registers written by the pixel-shader builder

The pixel-shader builder at 0x821a00 in `fglrx_dri.so` (2908 bytes) writes shader constants 1 to 7 as four-word packets, one packet per constant. The header of constant n is 0x31300 plus 4n, a write of four words starting at 0x4c00 plus 16n, and each data word is a float from the context converted by a helper to AMD's S16E7 fixed-point format (24 bits, R3xx p. 70). The words go red, green, blue and alpha in register order, which is the order of AMD's four register arrays.

| Offset | Element | Constant | Word | Setting | Effect | Header at | Rating |
|---|---|---|---|---|---|---|---|
| 0x4c10 | `US_ALU_CONST_R_1` | 1 | 0 | red of constant 1 | S16E7 shader constant 1 | at 0x821b44 | Inferred |
| 0x4c14 | `US_ALU_CONST_G_1` | 1 | 1 | green of constant 1 | S16E7 shader constant 1 | at 0x821b44 | Inferred |
| 0x4c18 | `US_ALU_CONST_B_1` | 1 | 2 | blue of constant 1 | S16E7 shader constant 1 | at 0x821b44 | Inferred |
| 0x4c1c | `US_ALU_CONST_A_1` | 1 | 3 | alpha of constant 1 | S16E7 shader constant 1 | at 0x821b44 | Inferred |
| 0x4c20 | `US_ALU_CONST_R_2` | 2 | 0 | red of constant 2 | S16E7 shader constant 2 | at 0x821f70 | Inferred |
| 0x4c24 | `US_ALU_CONST_G_2` | 2 | 1 | green of constant 2 | S16E7 shader constant 2 | at 0x821f70 | Inferred |
| 0x4c28 | `US_ALU_CONST_B_2` | 2 | 2 | blue of constant 2 | S16E7 shader constant 2 | at 0x821f70 | Inferred |
| 0x4c2c | `US_ALU_CONST_A_2` | 2 | 3 | alpha of constant 2 | S16E7 shader constant 2 | at 0x821f70 | Inferred |
| 0x4c30 | `US_ALU_CONST_R_3` | 3 | 0 | red of constant 3 | S16E7 shader constant 3 | at 0x822028 | Inferred |
| 0x4c34 | `US_ALU_CONST_G_3` | 3 | 1 | green of constant 3 | S16E7 shader constant 3 | at 0x822028 | Inferred |
| 0x4c38 | `US_ALU_CONST_B_3` | 3 | 2 | blue of constant 3 | S16E7 shader constant 3 | at 0x822028 | Inferred |
| 0x4c3c | `US_ALU_CONST_A_3` | 3 | 3 | alpha of constant 3 | S16E7 shader constant 3 | at 0x822028 | Inferred |
| 0x4c40 | `US_ALU_CONST_R_4` | 4 | 0 | red of constant 4 | S16E7 shader constant 4 | at 0x8220e0 | Inferred |
| 0x4c44 | `US_ALU_CONST_G_4` | 4 | 1 | green of constant 4 | S16E7 shader constant 4 | at 0x8220e0 | Inferred |
| 0x4c48 | `US_ALU_CONST_B_4` | 4 | 2 | blue of constant 4 | S16E7 shader constant 4 | at 0x8220e0 | Inferred |
| 0x4c4c | `US_ALU_CONST_A_4` | 4 | 3 | alpha of constant 4 | S16E7 shader constant 4 | at 0x8220e0 | Inferred |
| 0x4c50 | `US_ALU_CONST_R_5` | 5 | 0 | red of constant 5 | S16E7 shader constant 5 | at 0x822198 | Inferred |
| 0x4c54 | `US_ALU_CONST_G_5` | 5 | 1 | green of constant 5 | S16E7 shader constant 5 | at 0x822198 | Inferred |
| 0x4c58 | `US_ALU_CONST_B_5` | 5 | 2 | blue of constant 5 | S16E7 shader constant 5 | at 0x822198 | Inferred |
| 0x4c5c | `US_ALU_CONST_A_5` | 5 | 3 | alpha of constant 5 | S16E7 shader constant 5 | at 0x822198 | Inferred |
| 0x4c60 | `US_ALU_CONST_R_6` | 6 | 0 | red of constant 6 | S16E7 shader constant 6 | at 0x8221fc | Inferred |
| 0x4c64 | `US_ALU_CONST_G_6` | 6 | 1 | green of constant 6 | S16E7 shader constant 6 | at 0x8221fc | Inferred |
| 0x4c68 | `US_ALU_CONST_B_6` | 6 | 2 | blue of constant 6 | S16E7 shader constant 6 | at 0x8221fc | Inferred |
| 0x4c6c | `US_ALU_CONST_A_6` | 6 | 3 | alpha of constant 6 | S16E7 shader constant 6 | at 0x8221fc | Inferred |
| 0x4c70 | `US_ALU_CONST_R_7` | 7 | 0 | red of constant 7 | S16E7 shader constant 7 | at 0x822260 | Inferred |
| 0x4c74 | `US_ALU_CONST_G_7` | 7 | 1 | green of constant 7 | S16E7 shader constant 7 | at 0x822260 | Inferred |
| 0x4c78 | `US_ALU_CONST_B_7` | 7 | 2 | blue of constant 7 | S16E7 shader constant 7 | at 0x822260 | Inferred |
| 0x4c7c | `US_ALU_CONST_A_7` | 7 | 3 | alpha of constant 7 | S16E7 shader constant 7 | at 0x822260 | Inferred |
