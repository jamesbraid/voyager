# The R420 delta: what Linux radeon and Mesa's r300 driver need from a FireGL X3-256 (1002:4a4d), against the R350

What an engine that already runs the R350 streams of Linux `radeon` and Mesa's `r300` Gallium driver has to add to run the same streams on the R420 of the SGI Prism's FireGL X3-256 (PCI `1002:4a4d`): the minimal register set for a clear and one triangle, what the probe reads differently, the 3D stream changes (vertex program, fragment code banking, limits, depth and colour registers), whether four pipes change any surface address, what a real Prism reports, and a guest acceptance plan. Every table gives register, bit, value, source and rating, so a model can be coded without guessing.

**Grades.** *established*: stated by AMD's published register references, or read in full in the named public file at the revision below. *established*: seen in a capture from real hardware: a public Prism `lspci` and boot log. *established*: what a public driver writes or needs, including a dump of the command buffers Mesa 26.2.4 sent to a software model of the R350 (it shows what Mesa emits), never a statement about silicon. *inferred*: reasoned, reason given. *inferred*: a stand-in value for a model, limit named. *unknown*: no source states it. No R420 was run for this page and no Mesa run on an R420 is held: every "R420 stream" row is derived from Mesa's code and marked so.

**Sources.**

- Linux `drivers/gpu/drm/radeon/` at mainline commit `b3b75d4f18c4` (a shallow checkout; line numbers are from it). The other pages cite `linux-sn2` `eb5ca12536d3`, the kernel of the live Prism image; it was not re-read here, and the functions used (`r420_pipes_init`, `r420_startup`, `r100_cp_init`, `r300_ring_start`, `radeon_agp_init`) have the same names and order in both. Files: `r420.c`, `r420d.h`, `r300.c`, `r100.c`, `radeon_agp.c`, `radeon_asic.c`, `radeon_kms.c`, `radeon_family.h`, `radeon_reg.h`, `r500_reg.h`, `reg_srcs/r300`, `reg_srcs/r420`, `include/drm/drm_pciids.h`, `include/uapi/drm/radeon_drm.h`.
- Mesa tag `mesa-26.2.4` (commit `96cb43121031`), `src/gallium/drivers/r300/` (`r300_chipset.c`, `r300_screen.c`, `r300_fs.c`, `r300_emit.c`, `r300_state.c`, `r300_context.c`, `r300_render.c`, `r300_texture_desc.c`, `compiler/r300_fragprog_emit.c`, `compiler/r3xx_vertprog.c`, `r300_reg.h`) and `include/pci_ids/r300_pci_ids.h`; line numbers from it. Mesa `main` commit `9f7b860dd1fe` (2026-12-11) was diffed for the same files: every R400 and RV350 line used here is identical; what differs is listed in section 3.7.
- AMD *Radeon R3xx 3D Register Reference*, revision 1.0, 25 February 2008 ("R3xx p. N") and *Radeon R5xx Acceleration*, revision 1.5, 8 June 2010 ("R5xx p. N", printed pages). The R5xx guide describes a later generation; where a statement is used for the R420 the row says why it carries over.
- A public Prism listing: `/proc/cpuinfo`, `lspci` and kernel messages of a six-pipe Prism running Linux 2.4 with fglrx 8.12.1, and `glxinfo` from the same system, posted by its owner (see the document index); and two serial-console boot logs of a Prism running a 3.8 kernel (2019 forum thread, see the document index), which print the base-address assignments of one pipe.
- [Probe and mode set](radeon-r350-probe-and-modeset.md), [the 3D stream](r300-3d-stream.md), [tiled surfaces](r300-tiling.md), [points](r300-points.md), [R350 against R420 (display)](../../devices/display/r350-r420-delta.md) and the registers in [display](../../devices/display/registers.md), [pipes](../../devices/pipes/registers.md), [US](../../devices/us/registers.md), [GA](../../devices/ga/registers.md) and [RB3D](../../devices/rb3d/registers.md).

**Two corrections to earlier pages**, found while building the R350 baseline for this one. (1) Mesa pads a vertex program shorter than four instructions with NOPs on every chip that is not R400 or R500, so the R350 stream has `VAP_PVS_CODE_CNTL_0 = 0x00300000` and sixteen uploaded words (established, in all nine dumps); the `0x00100000` and two instructions that [the 3D stream page](r300-3d-stream.md) showed are the R420 shape. (2) The fragment words in that page were hand-assembled; the dumps show `ALU_RGB_INST_0 = 0x02804000` and `ALU_ALPHA_INST_0 = 0x01800489`. Both are fixed there.

## 1. The minimal register set for a clear and one triangle on an R420

The stream is [the R350 stream](r300-3d-stream.md) (section 2.2 of that page: 28 atoms, the clear as one `POINTS` vertex, then one `TRIANGLES` immediate draw, then the end-of-stream writes) with the changes below. Anything not listed is the same on both chips. "Add" means a register the R350 stream does not write; "change" means the same register with another value. Everything under 1.2 is *derived* from Mesa's code by applying the changes to a dump of the R350 stream ([where the numbers come from](#where-the-numbers-come-from)); no R420 stream was captured.

### 1.1 What the kernel writes before the first Mesa command buffer

On an R420 `r420_init` and `r420_startup` run instead of `r300_init` and `r300_startup`. The writes that matter to a model, in order:

| # | Step | Register (offset), value | R350 contrast | Source | Rating |
|---|---|---|---|---|---|
| 1 | `r100_get_accessible_vram`, from `r300_mc_init` | `HOST_PATH_CNTL` (0x130) read-modify-write sets bit 23 (`HDP_APER_CNTL`); visible VRAM is twice `CONFIG_APER_SIZE` (0x108), clamped to BAR 0 | R350 sorts before RV350 in the family enum, so it skips the write and reads PCI header byte 0x0e instead | `r100.c` `r100_get_accessible_vram`; `radeon_family.h` order R300, R350, RV350, RV380, R420 | established (code) |
| 2 | `r100_enable_bm` at init, R420 only | `BUS_CNTL` (0x30) bit 6 (`BUS_MASTER_DIS`) cleared | R350 does it in `r300_startup` | `r420.c` `r420_init`; `r300.c` `r300_startup` | established (code) |
| 3 | `r300_mc_program` (shared) | `MC_FB_LOCATION` 0x148, `MC_AGP_LOCATION` 0x14c, `AGP_BASE` 0x170, `AGP_BASE_2` 0x15c; `GENMO` byte 0x3c2 saved, `VGA_RAM_EN` cleared and restored | same | `r300.c`; `r100.c` `r100_mc_stop`, `r100_mc_resume` | established (code) |
| 4 | `r420_clock_resume` | `SCLK_CNTL` (PLL index 0x0d) \|= `FORCE_CP` bit 16, `FORCE_VIP` bit 23, `FORCE_PX` bit 26, `FORCE_TX` bit 27 (mask `0x0c810000`) | R350: bits 16 and 23 only (`0x00810000`) | `r420.c`; `r420d.h` | established (code) |
| 5 | `r420_pipes_init`: first write | `GA_ENHANCE` (0x4274) = `0xf` (`DEADLOCK_CNTL`, `FASTSYNC_CNTL`, bits 2 and 3) | R350 never writes it here | `r420.c:96-98` | established (code) |
| 6 | read | `GB_PIPE_SELECT` (0x402c): pipes = bits 13:12 + 1; forced to 1 only for device `5e4c` and `5e4f` | R350: fixed, 2 pipes (1 for `4148`) | `r420.c:103-110`; `r300.c` `r300_gpu_init` | established (code) |
| 7 | write | `SU_REG_DEST` (0x42c8) = `(1 << pipes) - 1` = `0xf` | R350: not written | `r420.c:132` | established (code) |
| 8 | write | `GB_TILE_CONFIG` (0x4018) = `ENABLE (1) \| TILE_SIZE_16 (1 << 4) \| pipe field << 1`: one pipe `0x11`, two `0x17`, three `0x1d`, four `0x1f` | R350: `0x17` | `r420.c:112-135`; `r500_reg.h`; AMD R5xx section 10.3.4.1 (values 0, 3, 6, 7) | established |
| 9 | read-modify-write | `DST_PIPE_CONFIG` (0x170c) \|= bit 31 (`PIPE_AUTO_CONFIG`) | same | `r420.c:140-141` | established (code) |
| 10 | read-modify-write | `RB2D_DSTCACHE_MODE` (0x3428) \|= bit 8 (`DC_AUTOFLUSH_ENABLE`) \| bit 17 (`DC_DISABLE_IGNORE_PE`) = `0x00020100` set | R350: plain write of the same two bits | `r420.c:143-146`; `r300.c:401-403` | established (code) |
| 11 | CP start, `r100_cp_init` | microcode `radeon/R420_cp.bin` into `CP_ME_RAM_ADDR` 0x7d4, `CP_ME_RAM_DATAH` 0x7dc, `CP_ME_RAM_DATAL` 0x7e0: 256 pairs; then the ring registers | R350: `R300_cp.bin` | `r100.c:1017-1143` | established (code) |
| 12 | ring start, `r300_ring_start` (shared) | `ISYNC_CNTL`, `GB_TILE_CONFIG` (again, from `num_gb_pipes`: `0x1f`), `WAIT_UNTIL`, `DST_PIPE_CONFIG` = `0x80000000`, `GB_SELECT` 0, `GB_ENABLE` 0, cache flushes, `GB_AA_CONFIG` 0, `GB_MSPOS0/1`, **`GA_ENHANCE` = `0x3`**, `GA_POLY_MODE`, `GA_ROUND_MODE` | R350: same list with `GB_TILE_CONFIG` `0x17` | `r300.c:246-334` | established (code) |
| 13 | `r420_cp_errata_init` | `CP_RESYNC_ADDR` (0x778) = the address of a scratch register Linux allocated (the field keeps bits 2:0), `CP_RESYNC_DATA` (0x77c) = `0xdeadbeef`, as one two-register packet at the head of the ring | R350: none | `r420.c:207-225`; AMD R5xx p. 25 and 154 | established (code) |

The last `GA_ENHANCE` write is the ring start's: bits 2 and 3 are set at step 5 and cleared again at step 12, so after start-up the register reads `0x3`, not `0xf` (established by call order: `r420_startup` calls `r420_pipes_init`, then `r100_cp_init`, which calls `radeon_ring_start`). A model that latches `0xf` and keeps it is wrong for any guest that reads the register back.

### 1.2 What Mesa's stream changes

| Atom or step (R350 page) | Register (offset) | R350 value | R420 value | Source | Rating |
|---|---|---|---|---|---|
| 5 `hyperz_state` (10 dwords, not 8) | add `GB_Z_PEQ_CONFIG` (0x4028) | not written | `0` (also in `hyperz_end` at the end of the stream) | `r300_context.c:186, 376-378`; `r300_emit.c` `r300_emit_hyperz_end` | established (code) |
| 13 `invariant_state` (18 dwords, not 14) | add `RB3D_DISCARD_SRC_PIXEL_LTE_THRESHOLD` (0x4ea0) | not written | `0x01010101` | `r300_context.c:353-356` | established (code) |
| | add `RB3D_DISCARD_SRC_PIXEL_GTE_THRESHOLD` (0x4ea4) | not written | `0xfefefefe` | same | established (code) |
| 18 `vs_state` | change `VAP_CNTL` (0x2080) | `0x0030045a` | `0x0030065a` (`PVS_NUM_FPUS` bits 11:8 = 6; the slot and controller fields are for the two-MOV pass-through program and change with a program's input, output and temporary counts) | `r300_emit.c:1226-1231`; `r300_chipset.c:87` | established (code); R350 value established (dump) |
| | change `VAP_PVS_CODE_CNTL_0` (0x22d0) | `0x00300000` (established from the dumps, padded to four instructions) | `0x00100000` for the two-MOV pass-through; the general rule is LAST_INST (bits 23:20) = instructions - 1 | `r3xx_vertprog.c:373-375` | established (code); derived for R420 |
| | change `VAP_PVS_UPLOAD_DATA` (0x2208) | 16 dwords: 2 MOV + 2 NOP | 8 dwords: the 2 MOV | same | derived |
| 23 `fs` | add `US_CODE_EXT` (0x46bc) | not written | `0` for any program that does not use the R390 mode, before `US_CODE_ADDR_0` | `r300_fs.c:240-247` | established (code) |
| | add `US_CODE_BANK` (0x46b8) | not written | `0`, written once before the instruction registers and once after the last bank | `r300_fs.c:258-261, 297-302` | established (code) |
| 23 `fs` | `US_CODE_ADDR_3`, `ALU_*` words | `0x00400000`; `0x02804000`, `0x1c000000`, `0x01800489`, `0x01000000` | same (the fragment compiler's `is_r400` only widens limits) | dumps; `r300_fs.c:358-370` | established (R350, dump); inferred (R420) |
| 26 `texture_cache_inval`, 27 `textures_state`, `rs_*`, `viewport`, `fb_state` | unchanged | | | | |
| per-vertex-size point draw (not in the minimal scene) | `GA_POINT_MINMAX` (0x4230) maximum | 2560 px: `0x3c00` in bits 31:16 | 4021 px: `0x5e3e` in bits 31:16 (`trunc(4021 * 6)`) | `r300_screen.c:570-575`; `r300_state.c:1462-1479` | established (code) |

**Dword counts.** Mesa's command-buffer atoms are sized in dwords; an engine that checks packet sizes against Mesa's own counts sees the R420 `hyperz_state` at 10 and `invariant_state` at 18, and the fragment shader atom larger by two `PKT0` pairs.

### 1.3 What must read back

| Register | Must return | Why | Rating |
|---|---|---|---|
| `GB_PIPE_SELECT` (0x402c) | bits 13:12 = 3; `0x00003fe4` is a full part (ids 0 to 3, mask `0xf`, max pipe 3, no bad pipes) | `r420_pipes_init` decodes only bits 13:12 and prints "radeon: 4 quad pipes, 1 z pipes initialized." | established (what Linux reads); *inferred* (the other fields) |
| `GB_TILE_CONFIG` (0x4018) | what was written, reduced to the fused pipe count if larger | AMD says hardware reduces the pipe field to `MAX_PIPE` and reads the reduced value back | established (R5xx p. 191) |
| `GA_ENHANCE` (0x4274) | `0x3` after start-up | step 12 above | established (code) |
| `SU_REG_DEST` (0x42c8) | `0xf` after start-up | step 7; reset value `0xf` (R3xx p. 45, R5xx p. 212) | established |
| `RBBM_STATUS` (0xe40) | `GUI_ACTIVE` (bit 31) clear when idle, so `r300_asic_reset` returns at once | shared | established (code) |
| `CONFIG_MEMSIZE` (0xf8) | non-zero (posted test); the board's memory size | step 1; a zero is replaced by 8 MiB and written back | established (code); the value for an X3-256 is *unknown* (a kernel commit message reports `0x10000000`: third-party, inferred) |
| `CP_ME_RAM_RADDR` (0x7d8) | not read by Linux | no `radeon` code before the R600 reads microcode back | established (code) |
| `MC_IND_INDEX` / `MC_IND_DATA` (0x1f8, 0x1fc) | anything: no code on the R420 path calls them | `r420_mc_rreg` and `r420_mc_wreg` are installed for every family from R420, and only the R520, R600, RS and RV515 files call the accessor | established (code; the negative was checked by a search that finds the R520 callers) |
| `AGP_STATUS` mirror (0xf5c) | not read on an R420 | `radeon_agp_init` reads it only for `family <= CHIP_RV350` | established (code) |

## 2. Identity and probe

### 2.1 What identifies the board

| Item | Value | Source | Rating |
|---|---|---|---|
| Function 0 | `1002:4a4d`, revision `0x80`, class `0x030000` (VGA-compatible controller), name `R420 JM [FireGL X3]` in `lspci` | the Prism listing: six pipes, buses 23, 27, 39, 43, 55 and 59 decimal | established |
| Function 1 | `1002:4a6d`, revision `0x80`, class `0x038000` (display controller) | same listing (`lspci -n` prints `Class 0380: 1002:4a6d (rev 80)`) | established |
| Linux match | `4a4d` is `CHIP_R420 \| RADEON_NEW_MEMMAP`; `4a6d` matches nothing, so radeon binds function 0 only | `drm_pciids.h:61`; `RADEON_NEW_MEMMAP` is defined and never tested in any `.c` file read | established (code) |
| Mesa match | `0x4A4D` is `R420_JM`, family `CHIP_R420`; an ID missing from the table aborts the screen, so `4a6d` never reaches Mesa | `r300_pci_ids.h:55`; `r300_chipset.c:31-35` | established (code) |
| Header type | `0x80` on function 0 | the PROM tests bit 7 of function 0 before it probes function 1 (chips repository: `platforms/sn2/prism-pipe-enumeration.md`); the listing shows both functions | established, observed that two exist |
| Subsystem IDs | not printed by any capture; SGI's ROM for the board names `1002:4a4d` | [the video ROM](#96-the-video-rom-and-its-connector-table) | inferred |
| Class of function 0 for Linux | the VGA class is what `vga_client_register` needs and what Linux's own ia64 fix-up uses to point the ROM resource at `0xc0000` ([probe page](radeon-r350-probe-and-modeset.md), 2 and 3) | `radeon_device.c` | established (code) |
| Family in Linux and Mesa | R420 is `ASIC_IS_R300`, not AVIVO (that starts at RS600), so the legacy CRTC and DAC code (`radeon_legacy_crtc.c`) runs unchanged | `radeon.h` | established (code) |

Base-address assignments, observed on one Prism pipe in the 2019 logs (the log does not print which chip it is; the same PROM and driver family, and the X3-256 as the only board photographed in a Prism, make it an R420, *inferred*):

| Function | BAR | Size | Type | Rating |
|---|---|---|---|---|
| 0 | 0 | 128 MiB, `0x08000000` to `0x0fffffff` | prefetchable memory | established |
| 0 | 1 | I/O (the log lists memory only) | I/O | established (Linux takes the first I/O resource); size unknown |
| 0 | 2 | 64 KiB, `0x00100000` to `0x0010ffff` | memory, the register window | established |
| 0 | 6 (expansion ROM) | 128 KiB, `0x00120000` to `0x0013ffff` | ROM | established |
| 1 | 0 | 128 MiB, `0x10000000` to `0x17ffffff` | prefetchable memory | established |
| 1 | 1 | 64 KiB, `0x00110000` to `0x0011ffff` | memory | established |

The board's memory is 256 MB, 128 MB framebuffer and 128 MB retained-object memory: the Prism guide's text, and fglrx's own counts on the six-pipe system (about 106 MiB of local framebuffer free, 128 MiB of "Inv" total, 1065 million bytes of AGP free) fit it. BAR 0 at 128 MiB is therefore half the board (established for the BAR, *unknown* why).

### 2.2 The bus

| Item | R350 | R420 | Source | Rating |
|---|---|---|---|---|
| AGP detection | AGP capability present gives `RADEON_IS_AGP` | same | `radeon_kms.c:114-125` | established (code) |
| AGP status read | `agp_status = (AGP_STATUS (0xf5c) \| 8) & bridge_mode` | `agp_status = bridge_mode`; no read of the chip | `radeon_agp.c:253-260` | established (code) |
| What the status word is for | picks the default rate; `agpmode=8` overrides it | same | `radeon_agp.c:262-310` | established (code) |
| What the PROM tests | `status & 0xa == 0xa` at capability offset +4 (AGP 3.0 mode, bit 3, and 8x, bit 1), image address `0xffb7b366`, before it writes the AGP command `0x7d006322` at +8 | same, on the chip | chips repository, `platforms/sn2/prism-pipe-enumeration.md` section 4 | established (the PROM code); the chip's value is *unknown* |
| What fglrx printed on the observed Prism | `AgpState = 0x7d00023a (hardware caps of chipset)`, then `AgpCommand = 0x7d006302 (selected caps)` | the same bridge word as the one Linux's `sgi-agp` carries, so it is the bridge's, not the chip's | listing | established; the "chip's own" reading is rejected |
| What the 8x enable says about the chip | | the command word has the 8x rate bit (bit 1) and the enable bit (bit 8); an enable at 8x implies the card offered 8x, *inferred* (fglrx's selection rule is closed) | listing | inferred |

So **the R420's STATUS word at capability +4 and at the 0xf5c mirror is unknown**; the model's `0x7d00022b` meets the PROM gate and is *inferred*. The PROM also reads bits 12:10 (calibration cycle) and bit 17 (isochronous) of the word; neither is known for the R420.

### 2.3 Memory and the controller

| Item | Value | Source | Rating |
|---|---|---|---|
| `MEM_CNTL` (0x140) bits 1:0 | channel count: 0 gives 64 bit, 1 gives 128, 2 gives 256, anything else 128 | `r300_mc_init` (shared) | established (code) |
| `CONFIG_APER_SIZE` (0x108), `CONFIG_MEMSIZE` (0xf8) | `real_vram_size = CONFIG_MEMSIZE`; zero is replaced by 8 MiB and written back; `mc_vram_size = max(real, aperture)` | `r100_vram_init_sizes` | established (code) |
| Visible VRAM | `min(2 * CONFIG_APER_SIZE, BAR 0)` on the R420 (the `HDP_APER_CNTL` write, step 1 of 1.1); one `CONFIG_APER_SIZE` for a multifunction R350 | `r100_get_accessible_vram` | established (code) |
| Memory-controller indirect port | `MC_IND_INDEX` (0x1f8): address bits 6:0, write enable bit 8; `MC_IND_DATA` (0x1fc) | `r420d.h`; `r420_mc_rreg`, `r420_mc_wreg` | established (code); the registers behind it are *unknown* |
| Location registers | `MC_FB_LOCATION` bits 15:0 start and 31:16 top in 64 KiB; `MC_AGP_LOCATION` the same; `AGP_BASE` the bus address of the aperture | `r300_mc_program` | established (code). The decode `bus = card - AGP_START + AGP_BASE`, an empty window when start is above top, and the AGP-enable bit are in [inferred rules](r300-inferred-rules.md#9-rule-8-the-gtt-address-decode): established for later parts' references, inferred for these chips; overlap and the enable's effect unknown |

### 2.4 Pipes, tiling registers and the 6 vertex engines

| Register (offset) | Bits | Meaning | Value Linux or Mesa writes | Rating |
|---|---|---|---|---|
| `GB_PIPE_SELECT` (0x402c) | 1:0, 3:2, 5:4, 7:6 | logical id of physical pipe 0 to 3 | never written | established (R5xx p. 190); inferred for the R420 |
| | 11:8 | `PIPE_MASK`, good pipes | | |
| | 13:12 | `MAX_PIPE`, read-only fuse count minus one | read: 3 for four pipes | established (R5xx p. 191); Linux reads it |
| | 17:14 | `BAD_PIPES`, read-only | | the guide's default (`0xf`) and its description ("1: bad" in one table, "1 for each good pipe" in the prose) disagree: *unknown* |
| | 18 | `CONFIG_PIPES`, write 1 for automatic assignment, always reads 0 | | established (R5xx p. 191) |
| `GB_TILE_CONFIG` (0x4018) | 0 | `ENABLE` | 1 | established |
| | 3:1 | `PIPE_COUNT`: 0 one pipe, 3 two, 6 three, 7 four; hardware reduces it to the fused count and reads the reduced value back | 7 on a four-pipe part | established (R5xx section 10.3.4.1; `MAX_PIPE` on p. 191) |
| | 5:4 | `TILE_SIZE`, 1 = 16 by 16 pixels | 1 | established |
| `SU_REG_DEST` (0x42c8) | 3:0 | register write and read destination; bit n is logical pipe n on the R420, bit 0 and bit 3 are the two pipes on the R300 and R350 | `0xf` at start-up and at the end of every Mesa query; Mesa selects one pipe with `1 << n` for a per-pipe `ZB_ZPASS_ADDR` | established (R5xx p. 212, R3xx p. 45; Mesa `r300_emit.c:742-775`) |
| `GA_ENHANCE` (0x4274) | 0, 1 | `DEADLOCK_CNTL`, `FASTSYNC_CNTL` | 1 and 1 | established (R3xx p. 20) |
| | 2 | `REG_READWRITE`: the geometry assembler accepts register reads and writes at the same time | set at step 5 of 1.1 and cleared at step 12 | R5xx p. 133 and 178 call it an R520 field: effect on the R420 *unknown* |
| | 3 | `REG_NOSTALL`: a register read does not stall the pipe | same | same |
| `VAP_CNTL` (0x2080) | 11:8 | `PVS_NUM_FPUS`, the number of vector and math engines used | 6 on the R420, 4 on the R300 and R350 | established (R3xx p. 71; Mesa `r300_chipset.c`) |
| `VAP_PVS_STATE_FLUSH_REG` (0x2284) | 31:0 | write-only; the data is unused; forces the PVS to flush single-buffered state | `0` once per stream, the same as on the R350 | established (R3xx p. 80) |

The six vertex engines change only throughput: `PVS_NUM_FPUS` is a stored field and no register reports it. A model may run the vertex program sequentially and store 6.

### 2.5 The microcode

| Item | R300 and R350 | R420 | Source | Rating |
|---|---|---|---|---|
| File and loader | `radeon/R300_cp.bin`, "Loading R300 Microcode" | `radeon/R420_cp.bin`, "Loading R400 Microcode"; same loader | `r100.c:57-58, 1017-1098` | established (code) |
| Size and hash | 2048 bytes, sha256 `c3e2184fe221a1ee872075fef7e4a1e71860a7f87823801339d5be010d524fe5` | 2048 bytes, sha256 `76ca2621fe624524e4c09f4b1e7f71ae84bce435abcb50cc8e52814f7b54ca14` | the earlier pages; recomputed on a host copy of linux-firmware | established |
| Layout | 256 big-endian pairs of 32-bit words | same | `r100_cp_load_microcode` | established (code) |
| What the pair is | `CP_ME_RAM_ADDR` set to 0, then per pair a write of the high word (only its low 8 bits are kept) to `CP_ME_RAM_DATAH` and the low word to `CP_ME_RAM_DATAL`, which commits one 40-bit entry and increments the address | same | AMD R5xx p. 27 | established |
| Difference between the images | | 155 of 256 pairs differ, in three runs (pairs 2 to 14, 101, 104 to 244); non-zero pairs 250 against 235; both end at entry 251 | a host copy of the linux-firmware files, compared pair by pair | established (file contents; a published firmware file read, rated the weaker kind) |
| What entries 252 to 255 are | the four microcode RAM slots at offsets `0xfc` to `0xff` are semaphore words for `WAIT_SEMAPHORE`; both images carry zero pairs there, so loading 256 pairs clears the semaphores | | AMD R5xx p. 56; images | established (the semaphore slots), established (the zeros) |
| What the microengine does | executes type-0 and type-3 packets: it writes registers, runs the opcodes the checker accepts, and for the draw packets drops the dword that carries the vertex format (R5xx p. 48). The images' differing content is the packet semantics of a different chip generation | | AMD R5xx chapters 5 and 6 | established (the role); the R420 differences are *unknown* |
| What a model must do | accept 256 pairs; no `radeon` code reads them back; a model that decodes PM4 packets natively needs no second image | | | established |

### 2.6 The register set the kernel lets through

`reg_srcs/r420` is `reg_srcs/r300` with 66 more safe registers and none removed (diff checked): `US_CODE_BANK` (0x46b8), `US_CODE_EXT` (0x46bc) and `US_ALU_EXT_ADDR_0` to `_63` (0x4ac0 to 0x4bbc). The table's last offset stays `0x4f60`. Both chips use the same `r300_packet0_check`, so these are the only differences: a stream with `0x46b8`, `0x46bc` or `0x4ac0..0x4bbc` is accepted on an R420 and refused ("Forbidden register", `-EINVAL`) on an R350 (established, code). The kernel-only registers are the same on both chips: `GB_TILE_CONFIG` (0x4018), `GB_PIPE_SELECT` (0x402c), `GA_ENHANCE` (0x4274), `DST_PIPE_CONFIG` (0x170c), `RB2D_DSTCACHE_MODE` (0x3428), `CP_RESYNC_*`, `CP_ME_RAM_*`, `HOST_PATH_CNTL`. A user stream cannot write them, and `GB_Z_PEQ_CONFIG` (0x4028) is accepted from the RV350 on, so on the R420 and not on the R350 (`r300.c` `r300_packet0_check`, `family >= CHIP_RV350`).

### 2.7 Where the init order differs

| Step | R350 (`r300_init`) | R420 (`r420_init`) | Source | Rating |
|---|---|---|---|---|
| VGA render | `r100_vga_render_disable` first: reads `GENMO` (0x3c2) and clears `VGA_RAM_EN`, removing the posted text mode for good | not called; `r100_mc_stop` and `r100_mc_resume` clear and restore the bit around the memory-controller write, so `VGA_RAM_EN` is back as the firmware left it | `r300.c:1508`; `r100.c:3804-3845` | established (code) |
| BIOS kind | an AtomBIOS is refused ("Expecting combios", `-EINVAL`) | AtomBIOS or combios; with no ROM it continues on the combios path with the generic tables | `r300.c:1521-1531`; `r420.c:378-410` | established (code) |
| ASIC power functions | atom or legacy by BIOS | `r420_asic` takes the ATOM clock functions, replaced by the legacy ones when `rdev->bios` is NULL | `radeon_asic.c:2354-2366` | established (code) |
| Bus mastering | in `r300_startup`, R300, R350, RV350 | in `r420_init`, R420 | | established (code) |
| After the CP starts | `r100_cp_init`, then the IB pool | `r100_cp_init`, then `r420_cp_errata_init` (the resync packet), then the IB pool | | established (code) |
| Suspend | | `r420_cp_errata_fini` writes `RB3D_DSTCACHE_CTLSTAT` (0x4e4c) = `0x10` (`RB3D_DC_FINISH`) | `r420.c:227-241` | established (code) |

One visible consequence: a Prism guest that boots Linux on an R420 keeps the firmware's VGA text window (`0xb8000`) enabled after the radeon probe, where on an R350 it is switched off. Hyper-Z is skipped: Mesa leaves it off on every chip that is not R500 unless `RADEON_HYPERZ` is set, and the kernel refuses its control bits unless the client owns it ([the 3D stream](r300-3d-stream.md), 1.2 and 2.1).

## 3. The 3D stream deltas

### 3.1 Vertex program (PVS)

| Item | R350 | R420 | Source | Rating |
|---|---|---|---|---|
| Minimum program length | padded to four instructions with NOPs `00000000 01248000 01248000 01248000`, "can hard-lock r3xx GPUs" | no padding | `r3xx_vertprog.c:330-352, 373-375`; dumps for the R350 words | established (code); established (the words, dump) |
| Engines | 4 | 6 (`VAP_CNTL` bits 11:8) | | established (code) |
| Sine and cosine | NIR lowers them (`lower_sincos`) | native `ME_SIN` (16) and `ME_COS` (17), and a NIR pass (`r300_transform_vs_trig_input`) prepares the argument for R400 and R500 | `r300_screen.c:155-170`; `r300_nir.c:316-321`; `r3xx_vertprog.c:416-417, 476-477` | established (code); the argument range is *unknown* |
| Saturate | refused ("no fsat in pre-r500 VS") | same | `r300_screen.c:165-169` | established (code) |
| Limits | 256 instructions, 256 constants, 32 temporaries | same | `r300_screen.c:407-415` | established (code) |
| Control flow | loops up to `R300_VS_MAX_LOOP_DEPTH`, flow registers at `0x2230` and `0x2290` written (zeros) | same | `r300_emit.c:1233-1244` (the flow-control registers) | established (code) |

### 3.2 Fragment code and the 512-instruction banks

On an R300 and R350 a fragment program is at most 64 ALU instructions, 32 texture instructions, four texture indirections (nodes) and 32 temporaries, held in 64 plus 32 register slots. The R420 reaches 512 ALU, 512 texture instructions and 64 temporaries through a **bank register**: the same 64 ALU and 32 texture register slots address different instructions according to `US_CODE_BANK`.

| Register (offset) | Bit | Value or meaning | Source | Rating |
|---|---|---|---|---|
| `US_CODE_BANK` (0x46b8) | 3:0 | bank number; bank *b* selects ALU instructions `64b` to `64b+63` and texture instructions `32b` to `32b+31` | `r300_fs.c:258-295` | established |
| | 4 | `R390_MODE_ENABLE`: 512 ALU instructions and 64 temporaries. Mesa writes `bank \| 0x10` for a program that needs the mode, `0` otherwise, and ends every program with `0x10` or `0` | `r300_fs.c:258-261, 297-302`; `r300_reg.h:2139-2142` | established |
| `US_CODE_EXT` (0x46bc) | 2:0, 5:3 | ALU offset and ALU size, bits 8:6 (the program's) | `r300_fragprog_emit.c:471-472`; `r300_reg.h:2143-2163` | established |
| | 8:6, 11:9 | ALU start and size, bits 8:6, of the node in the `START0` group | | |
| | 14:12, 17:15 | `START1`, `SIZE1` | | |
| | 20:18, 23:21 | `START2`, `SIZE2` | | |
| | 26:24, 29:27 | `START3`, `SIZE3` | | |
| `US_CODE_ADDR_0..3` (0x4610..0x461c) | 5:0, 11:6 | ALU start and size, bits 5:0 | AMD R3xx p. 66 | established |
| | 16:12, 21:17 | texture start and size, bits 4:0 | | established |
| | 22, 23 | `RGBA_OUT`, `W_OUT` | | established |
| | 27:24, 31:28 | texture start and size, high bits (R420) | `r300_reg.h:1798-1801` | established |
| `US_CODE_OFFSET` (0x4608) | 5:0, 12:6 | ALU offset and end | R3xx p. 66 | established |
| | 17:13, 23:18 | texture offset and end (5 and 6 bits in AMD's table) | | established |
| | 27:24, 31:28 | texture offset and end, high bits (R420) | `r300_reg.h:1770-1773` | established |
| `US_ALU_EXT_ADDR_n` (0x4ac0 + 4n, n 0 to 63) | 0 to 2 | bit 5 of the RGB source 0, 1 and 2 temporary indexes | `r300_fragprog_emit.c:159-166, 228-242`; `r300_reg.h:2133-2137` | established |
| | 3 | bit 5 of the RGB destination temporary | | |
| | 4 to 6, 7 | the same for the alpha sources and destination | | |
| `US_TEX_INST_n` | 19, 20 | bit 5 of the source and the destination temporary | `r300_reg.h:1822-1823` | established |
| `US_PIXSIZE` (0x4604) | 5:0 | highest temporary index used (up to 63 in the R390 mode); AMD's table gives five bits | `r300_fragprog_emit.c` `use_temporary` | established; the sixth bit is *unknown* |

**When the mode is on.** `code->r390_mode` is set when the highest temporary index is 32 or more, or the program has more than 64 ALU or more than 32 texture instructions (`r300_fragprog_emit.c:491-496`). With it off, `US_CODE_EXT` is still written, as 0: Mesa's comment says the register "appears to affect shaders even if r390_mode is disabled" (`r300_fs.c:243-245`), so a model must not treat a zero `US_CODE_EXT` as an absent register.

**How a program is addressed.** A program is up to four nodes (R300: "levels"; `US_CONFIG` bits 2:0 is the last node, bit 3 the first-node-has-texture flag). A node is texture instructions then ALU instructions, held as a start and a size. On the R420 a node's ALU start and size are nine bits: the low six in `US_CODE_ADDR`, the high three in `US_CODE_EXT`. The texture start and size are nine bits: the low five in `US_CODE_ADDR`, the high four in bits 27:24 and 31:28. The instruction words themselves are written bank by bank: for bank *b*, write `US_CODE_BANK`, then `US_ALU_RGB_INST_0..`, `US_ALU_RGB_ADDR_0..`, `US_ALU_ALPHA_INST_0..`, `US_ALU_ALPHA_ADDR_0..` (and in the R390 mode `US_ALU_EXT_ADDR_0..`) with up to 64 entries and `US_TEX_INST_0..` with up to 32. Instruction number *i* of the whole program is bank `i >> 6` slot `i & 63` for ALU and bank `i >> 5` slot `i & 31` for texture. One bank loop covers both kinds: a program with 64 ALU and 512 texture instructions writes 16 banks, ALU only in bank 0 (`r300_fs.c:263-295`).

Worked example: one node, 130 ALU and 40 texture instructions.

| Order | Write | Value |
|---|---|---|
| 1 | `US_CONFIG` | `0x8` (one node, first node has texture) |
| 2 | `US_PIXSIZE` | highest temporary (0 for the example) |
| 3 | `US_CODE_OFFSET` | `0x1c0040`: ALU end 129 gives low bits 1 in bits 12:6, texture end 39 gives 7 in bits 22:18 |
| 4 | `US_CODE_EXT` | `0x10000010` for the example: ALU size 129 has bits 8:6 = 2, so 2 in the `SIZE` field (bits 5:3, value `0x10`) and in `SIZE3` (bits 29:27, value `0x10000000`) |
| 5 | `US_CODE_ADDR_0..3` | `0, 0, 0, 0x104e0040`: slot 3 holds the node (`RGBA_OUT` `0x400000`, texture size low 7 in bits 21:17 `0xe0000`, texture size high 1 in bit 28 `0x10000000`, ALU size low 1 in bits 11:6 `0x40`) |
| 6 | bank 0: `US_CODE_BANK = 0x10`; 64 ALU words in four register runs and `US_ALU_EXT_ADDR_0..63`; 32 texture words | |
| 7 | bank 1: `US_CODE_BANK = 0x11`; ALU 64 to 127; texture 32 to 39 | |
| 8 | bank 2: `US_CODE_BANK = 0x12`; ALU 128 and 129 | |
| 9 | `US_CODE_BANK = 0x10` | |

Vectors for one node, computed by the arithmetic above (instruction counts; `US_CONFIG` is 8 when there is texture, else 0):

| ALU, texture | `US_CODE_OFFSET` | `US_CODE_EXT` | `US_CODE_ADDR_3` | `US_CODE_BANK` writes |
|---|---|---|---|---|
| 1, 0 | `0x00000000` | `0` | `0x00400000` | `0`, `0` |
| 64, 32 | `0x007c0fc0` | `0` | `0x007e0fc0` | `0`, `0` |
| 65, 0 | `0x00000000` | `0x08000008` | `0x00400000` | `0x10`, `0x11`, `0x10` |
| 80, 0 | `0x000003c0` | `0x08000008` | `0x004003c0` | `0x10`, `0x11`, `0x10` |
| 130, 40 | `0x001c0040` | `0x10000010` | `0x104e0040` | `0x10`, `0x11`, `0x12`, `0x10` |
| 512, 0 | `0x00000fc0` | `0x38000038` | `0x00400fc0` | `0x10` to `0x17`, `0x10` |
| 64, 512 | `0x507c0fc0` | `0` | `0x507e0fc0` | `0x10` to `0x1f`, `0x10` |

The slot-3 placement is Mesa's: nodes are stored backwards, so a program with fewer than four nodes sits in the highest `US_CODE_ADDR` slots. The `US_CODE_EXT` group a node uses is `START(3-n)` and `SIZE(3-n)` for node *n* (Mesa writes and its own dump reads it so, `r300_fragprog_emit.c:332-352`, `r300_fragprog.c:56-59`). For a program with two or three nodes these groups do not line up with the `US_CODE_ADDR` slots the node moved to, and which one the hardware pairs is **unknown**; one node is unambiguous. [Section 9.1](#91-us_code_ext-for-two-and-three-nodes) has vectors for two to four nodes, the two readings and a test.

**A Mesa quirk to carry exactly.** The high texture bits are masked with `0x15`, not `0xf` (`get_msbs_tex`, `r300_fragprog_emit.c:52-57`): `(tex >> 5) & 0x15` keeps bits 0, 2 and 4 and drops bits 1 and 3. A texture start or end of 64 to 95 therefore loses its bit, and an end of 511 encodes `(511 >> 5) & 0x15 = 5` where `15` would be the plain value. The `US_CODE_OFFSET` end uses `(tex_end >> 6)` for the same field. Whether this is a Mesa bug or the hardware's layout is **unknown**, though the field is four bits wide and `0xf` is the likelier intent ([section 9.2](#92-mesas-0x15-texture-mask-which-bits-survive) has the surviving bits); a model that stores the register words as Mesa writes them is unaffected.

### 3.3 Limits

| Item | R300, R350 | R420 | Source | Rating |
|---|---|---|---|---|
| Fragment ALU, texture, temporaries | 64, 32, 32 | 512, 512, 64 | `r300_screen.c:448-464`; `r300_fs.c:358-370` | established |
| Texture indirections | 4 | 4 (`max_tex_indirections` is 511 only on R500) | `r300_screen.c:451` | established (code) |
| Fragment constants | 32 | 32 (`R500` has 256) | `r300_screen.c:455` | established (code) |
| Largest render target, and largest point and line width | 2560 | **4021** (4096 on R500) | `r300_state.c:1111-1118`; `r300_screen.c:570-575` | established (code) |
| Largest 2D texture | 2048 | 2048 (4096 on R500) | `r300_screen.c:537-539` | established (code) |
| Texture units | 16 | 16 | `r300_chipset.c:124` | established (code) |
| Render targets | 4 | 4 | `r300_screen.c:542` | established (code) |
| Z compression mode (hyper-Z only) | 4x4 | 8x8: `is_rv350` is true from the RV350, which includes the R420 | `r300_chipset.c:127-128` | established (code) |

**The 4021 limit** is Mesa's: `r300_set_framebuffer_state` refuses a bind wider or taller than it ("Render targets are too big", nothing is drawn), and it is also the per-vertex point and line size clamp that goes into `GA_POINT_MINMAX`. The code comment says the colour-buffer size is the practical rendering limit. Why 4021 and not 4096 (the doc strings say "sub-pixel 1/12 so we can have 4K rendering") is **unknown**. For the R420 an engine does not enforce 4021; it takes `GA_POINT_MINMAX` as written, and a 1024 by 768 scan-out needs nothing special.

### 3.4 Depth and colour registers

| Item | R350 | R420 | Source | Rating |
|---|---|---|---|---|
| `GB_Z_PEQ_CONFIG` (0x4028) | not present in Mesa's R350 stream; the Linux checker refuses it | written 0 | section 1.2 | established (code) |
| `RB3D_DISCARD_SRC_PIXEL_LTE_THRESHOLD` / `_GTE_` (0x4ea0, 0x4ea4) | none | `0x01010101` / `0xfefefefe`; each channel byte 7:0 blue, 15:8 green, 23:16 red, 31:24 alpha, defaults 0 and `0xff` in the guide | `r300_context.c:353-356`; AMD R5xx p. 163 and 164 | established (the registers in the R5xx guide), established (that the R420 has them) |
| `RB3D_BLENDCNTL` (0x4e04; Mesa and Linux name it `CBLEND`) bits 5:3 `DISCARD_SRC_PIXELS` | modes 1 to 3 discard when the source alpha, colour or both equal 0; modes 4 to 6 when they equal 1 (R3xx p. 9) | the R5xx guide words the same modes as comparisons: 1 to 3 discard when the source is at or below the LTE threshold, 4 to 6 at or above the GTE threshold; the defaults 0 and `0xff` restate "equal 0" and "equal 1". With Mesa's `0x01010101` and `0xfefefefe` a channel of 0 or 1 (LTE) or of 254 or 255 (GTE) discards. Whether the R420 follows the R5xx wording is *inferred* from Mesa writing the registers on it | AMD R3xx p. 9, R5xx p. 163 to 164 | established (the R3xx modes); inferred (the R420 comparison) |
| Blend for a masked write | identity blend with read enable on microtiled colour buffers (main only, section 3.7) | same | `r300_emit.c` on main | established |
| `ZB_*`, `RB3D_COLOR*`, formats | the same registers | the same; ATI2N (`R400_TX_FORMAT_ATI2N`, format 0x1f) is a texture format on the R420 | `r300_texture.c:313` | established (code) |
| Z cache, depth clear | `ZB_ZCACHE_CTLSTAT` 3, `ZB_ZTOP` 1 | same | | |
| Occlusion query | `ZB_ZPASS_ADDR` once per pipe, `SU_REG_DEST` bit 0 then 3 for the two pipes | four times: `1<<3`, `1<<2`, `1<<1`, `1<<0` (Mesa's `high_second_pipe` is false), then `0xf`; the engine counts per pipe | `r300_emit.c:742-780`; `r300_chipset.c:48` | established (code) |

### 3.5 Texture sampling

| Item | R420 | Source | Rating |
|---|---|---|---|
| DXTC channel swizzle | `TX_FILTER1` bit 21 (`R400_DXTC_SWIZZLE_ENABLE`) set for a compressed format | `r300_state_derived.c:888-892` | established |
| ATI2N / RGTC2 | format value `0x1f` with the sign bits | `r300_texture.c:306-314` | established |
| Macro-tile switch rule | `family >= CHIP_R350` ("rv350 mode") on both | `r300_texture_desc.c:225, 479` | established (code) |
| Anisotropy, LOD bias | 16 for both | `r300_screen.c:576-577` | established (code) |

### 3.6 Points, lines and the rest of setup

The point and line registers are the R350's: `GA_POINT_SIZE` (half size, 1/12 pixel, `trunc(size * 6)`), `GA_POINT_MINMAX`, `GA_LINE_CNTL`, the stuffing registers and `SC_EDGERULE` (`0x2da49525`) are written with the same values ([points](r300-points.md)); the only R420 differences are the 4021 clamp in `GA_POINT_MINMAX` (section 1.2) and the vertex-discard distance for a per-vertex size: `VAP_GB_*_DISC_ADJ` is `1 + distance / (2 * scale)` with `distance = 4021` on an R420 and 2560 on an R350, limited by the guard band (`r300_state.c:59-134`, `r300_set_clip_discard_distance`). A clear point and a plain triangle have `distance` 1 and 0 and so the same values on both chips.

### 3.7 What Mesa `main` changes since the 26.2.4 tag

For the files used here, the R400 and RV350 lines are identical. Three changes could move a stream that this page derives: a pre-R5xx identity blend for a partial colour mask on a microtiled colour buffer (`r300_emit.c`: `cb_clamp_masked_write`, 8 dwords: `RB3D_ROPCNTL` 0, `RB3D_CBLEND` with read enabled, `RB3D_ABLEND` 0, `RB3D_COLOR_CHANNEL_MASK`, `RB3D_DITHER_CTL`); `max_varyings` 8 instead of 10 on every chip before R500; and `npot_textures` false. None changes the minimal scene.

## 4. Tiling with four pipes

| Question | Answer | Source | Rating |
|---|---|---|---|
| Does the pipe count enter a **colour** buffer address? | No. The layout depends on the format, pitch, the tile bits of `RB3D_COLORPITCH`, and the 2 KiB macro tile; Mesa's pitch and size functions take no pipe argument | `r300_texture_desc.c` (`r300_setup_tiling`, `r300_get_pixel_alignment`, `r300_setup_miptree`); round 6 for the R350 | established; inferred for silicon |
| A **depth** buffer address? | No, the same functions and `ZB_DEPTHPITCH` | same | same |
| A **texture** address? | No | same | same |
| What the pipe count does change | the Hi-Z RAM, Z-mask and CMASK sizes and alignments, indexed `[pipes - 1]`: Z-mask blocks per dword x 8, y 8 with four pipes (4x4 mode 32 by 32 pixels per dword, 8x8 mode 64 by 64); Hi-Z alignment 32 by 32 pixels, `hiz_numdw = stride * height / (64 * pipes)`; CMASK alignment 32 by 32 pixels, `4096 * pipes` dwords of limit | `r300_texture_desc.c:326-470` | established (code); hyper-Z is off, so not reached |
| What the pipe count changes in rendering | the distribution of 16 by 16 raster tiles between pipes (`GB_TILE_CONFIG` bit 0 "otherwise all tiles receive all polygons"), invisible in the pixels; per-pipe counters (`ZB_ZPASS_DATA`), four per query | AMD R3xx p. 30 and R5xx p. 191; section 3.4 | established |
| An R420-only layout | **4x antialiased colour buffers.** "R420 introduced a new tiling mode for 4x AA buffers": each 4x4 block takes eight 32-byte cache lines; decompressed, the 16 samples of one index sit together; on the R300 the order is sample 0s, 1s, 2s, 3s; on the R420 the top and bottom halves of each group of eight lines are swapped when the block address is odd in x, so block (1,0) has samples 2 and 3 before 0 and 1. The guide adds "this new tiling mode only applies when memory mapping is disabled" | AMD R5xx p. 141 (section 10.4.8) | established (the statement); the exact byte order and what "memory mapping" means are *unknown* ([section 9.5](#95-the-4x-multisample-colour-order)) |

So the round-6 conclusion carries to the R420 for single-sample colour, depth and texture surfaces: **no test vectors are needed**, the address function of [tiled surfaces](r300-tiling.md) is the same. Test vectors are needed only for 4x multisample buffers (the R5xx statement above) and for the hyper-Z RAMs, neither of which the minimal scene or Mesa's defaults without `RADEON_HYPERZ` touch (a 4x sample count was seen in fglrx's visual list, so a guest that asks for it will hit it).

## 5. The Prism side

### 5.1 Which pipe a real Prism carries

| Claim | Evidence | Rating |
|---|---|---|
| A Prism XG2N pipe carries a FireGL X3-256, an R420 | six pipes of one Prism list `ATI R420 JM [FireGL X3] (rev 80)` at `1002:4a4d`, fglrx's `glxinfo` renderer reads `FireGL X3-256 (FireGL) (GNU_ICD)`, the board photograph in the same place is labelled "ATI FireGL X3 AGP 256MB (SGI 030-2071-002 Rev A)"; the Power and Team guide's figure captions name both variants | established |
| A Prism also ships with an X2PRO-256, an R350 | the guide's captions name FireGL X2PRO-256; no capture shows its PCI ID | established as a caption; the chip `4e4b` is *inferred* |
| The deskside Prism's board | the deskside guide gives AGP slots and no chip | unknown |

The R350 pipe the model fits today is therefore the second variant. An R420 pipe is the one for which a real capture exists.

### 5.2 The AGP STATUS word against the PROM's check

The PROM's gate needs bits 3 and 1 of the status dword at the capability's offset +4, and nothing else is tested. What the R420 reports there is *inferred* to be `0xff00021b` from a public R420 capture ([section 9.3](#93-the-r420s-agp-status-word)); no Prism print of it is held. Section 2.2 gives the reasoning behind setting both bits (an observed 8x enable on the same boards, *inferred*). The `0xf5c` register-window mirror of the word is read by Linux only for chips up to the RV350, so an R420 guest never reads it (established, code). The risk for a model is the reverse of the R350's: no guest read to satisfy, only the PROM's gate, which a configuration-space capability meets.

### 5.3 The VBIOS and the option ROM

| Fact | Detail | Rating |
|---|---|---|
| The pipe has an expansion ROM | the PROM sized the ROM BAR of function 0 at 128 KiB and placed it at `0x00120000` in the 2019 log | established |
| The PROM runs it | SAL_B's x86 emulator executes the ROM of a class `0x030000` function unless the variable `NoBiosEmu` is set (chips repository, `prism-pipe-enumeration.md`) | established (the PROM code); that it ran on this ROM is observed: the banner above (section 9.4) |
| Its format | an AtomBIOS: a rack Prism's video prints the banner `RADEON X800 ATOMBIOS A301` when the PROM runs the ROM ([section 9.4](#94-does-the-prisms-board-have-an-option-rom-and-does-the-prom-copy-it)); Linux's `radeon_atombios.c` (it patches the R420 GPIO masks) is the path that handles it | established (banner) |
| What Linux needs | R420 without a ROM still probes: `radeon_get_bios` fails, `is_atom_bios` stays false, `radeon_combios_init` only sets scratch registers and returns 0, the posted test passes on a non-zero `CONFIG_MEMSIZE`, the clocks and the connector table are the generic ones, and the power functions are the legacy ones. With a posted card this is the R350's path; an AtomBIOS ROM would change the connector table and the clock values and is accepted on an R420 only | established (code) |

A model that leaves the ROM BAR at 0 (as the R350 model does) is consistent with Linux but not with the observed 128 KiB; a 128 KiB ROM image that the guest never executes would make the PROM size and place it exactly as the log shows. SGI's image ([section 9.6](#96-the-video-rom-and-its-connector-table)) is not ours to ship, and the PROM's emulator would run whatever is there: **do not fit one unless it posts the card**.

### 5.4 Is a catalogue product "x3" justified?

Yes, for the Prism pipe slot, with the facts below; not for the Onyx4's slots (the IRIX driver and the Onyx4 documents name the FireGL X1 and X2 only, so an R420 there has no software and no evidence).

| Fact for `x3` | Value | Rating |
|---|---|---|
| Name | FireGL X3-256 | established (renderer string), established (the guide's caption) |
| Function 0 | `1002:4a4d`, rev `0x80`, class `0x030000`, header `0x80` | established (IDs, class, revision); established (header) |
| Function 1 | `1002:4a6d`, rev `0x80`, class `0x038000`, no AGP capability needed | established (IDs, class); the capability is *unknown* |
| Function 0 BAR 0, 2, 6 | 128 MiB prefetchable, 64 KiB, 128 KiB ROM | established |
| Function 1 BAR 0, 1 | 128 MiB prefetchable, 64 KiB | established |
| BAR 1 of function 0 | I/O, size | unknown |
| Video memory | 256 MB (128 + 128) | established as text |
| `CONFIG_MEMSIZE` | `0x10000000` | inferred (a third party's commit message) |
| AGP | capability present, STATUS gate bits 3 and 1 | established (an 8x enable occurred), inferred (the bits) |
| Pipes | four quad pipes, one Z pipe, six vertex engines | established (Mesa), inferred (the X3 part is fully enabled) |
| Microcode | `R420_cp.bin` | established |
| Subsystem IDs, ROM contents | `1002:4a4d`, a 56832-byte AtomBIOS ([section 9.6](#96-the-video-rom-and-its-connector-table)) | inferred |

The model's `x2` secondary ID `4e6b` is still *inferred*; `4a6d` is the only secondary ID this repository can give as observed. 

## 6. A guest acceptance plan

### 6.1 The raw program

`r300-tri.c` (the draft raw-DRM program for the R350: a clear as one point, a flat and a Gouraud triangle on a 64 by 64 buffer, 15 pixel checks) changes in five places for an R420:

| Change | R420 | Why |
|---|---|---|
| Pipe count | do **not** write `GB_PIPE_SELECT`, `GB_TILE_CONFIG`, `SU_REG_DEST` or `GA_ENHANCE`: the checker refuses them. Read the count with `DRM_RADEON_INFO` request `RADEON_INFO_NUM_GB_PIPES` (0x01) and `RADEON_INFO_NUM_Z_PIPES` (0x02) and expect 4 and 1; print them and fail otherwise | Mesa takes the counts from the same request (`radeon_drm_winsys.c:440-445`); `radeon_kms.c:249-254` |
| `VAP_CNTL` | `0x0030065a` instead of `0x0030045a` | 6 engines (3.1) |
| Vertex program | keep the two-instruction program and `VAP_PVS_CODE_CNTL_0 = 0x00100000`; on an R350 board add the two NOPs and use `0x00300000` | the draft's values are the R420 shape (3.1) |
| Fragment unit | before `US_CODE_ADDR_0` add `US_CODE_EXT` (0x46bc) = 0; before the first instruction register and again after the last add `US_CODE_BANK` (0x46b8) = 0; keep both out on an R350 kernel (they are refused there). Use Mesa's own words: `ALU_RGB_INST_0` `0x02804000`, `ALU_ALPHA_INST_0` `0x01800489` | 3.2; the draft's `0x02850000` and `0x01840489` are hand-assembled |
| Optional | add `GB_Z_PEQ_CONFIG` (0x4028) = 0 in the hyper-Z group and the two discard thresholds in the invariant group, as Mesa does | 1.2 |

Pass criteria beyond the 15 pixels: `dmesg` shows `Loading R400 Microcode` and `radeon: 4 quad pipes, 1 z pipes initialized.` (the R350 prints `2 quad pipes, 1 Z pipes`, capital Z), the ring test and indirect-buffer test succeed, no "Forbidden register" line, and the VGA text window (`0xb8000`) is still enabled after the probe (2.7).

### 6.2 What to expect from Mesa (es2, eglkms)

| Expectation | Detail | Rating |
|---|---|---|
| Identification | the screen name is `ATI R420`; the EGL renderer reads it through GBM on `renderD128` as on the R350 | established |
| The existing gaps still stop the stream first | the nine gaps of the R350 guest run (tiled colour buffer and tiled readback, vertex-program selects 6 and 7, tiled depth, alpha operands, discard, indexed draws, large clears) are chip-independent; fix them in the order the engine plan gives before judging an R420-only effect | inferred (from the R350 model run) |
| New on the R420 | an unpadded vertex program; `VAP_CNTL` with 6; `US_CODE_EXT` and `US_CODE_BANK` on every fragment shader, so a model that rejects an unknown register stops at the first draw; the two threshold registers and `GB_Z_PEQ_CONFIG` | derived |
| A shader that needs the banks | a fragment shader over 64 ALU instructions or 32 texture instructions is accepted: an R350 refuses it ("Too many ALU instructions"), so a GLSL ES test of about 80 dependent multiply-adds shows the bank path. the vector table in 3.2 gives the writes (for 80 ALU instructions `US_CODE_OFFSET` `0x3c0`, `US_CODE_EXT` `0x08000008`, banks `0x10`, `0x11`, then `0x10`); the pixel value is checkable on the host | derived |
| Point and framebuffer limits | 1024 by 768 scan-out and a 64 by 64 FBO are under 4021; an `eglkms` clear of the whole buffer is the same one-point clear as on the R350 | established |
| `eglkms` | the same triangle on the scan-out once the tiling gaps are closed; with the R420's VGA text window still enabled the console behind it may differ | derived |
| Not expected | Hyper-Z, CMASK fast clears, MSAA, `RADEON_HYPERZ`: off by default | established |

Why these and scan-out from system memory are out of scope, and what would turn each on: [out of scope](r300-out-of-scope.md).

## 7. Engine work packages

Each package names the behaviour, the registers and the test.

1. **Identity.** Offer function 0 `1002:4a4d` rev `0x80` class `0x030000` header `0x80` and function 1 `1002:4a6d` rev `0x80` class `0x038000`; BARs as 2.1 (BAR 0 128 MiB, I/O BAR 1, BAR 2 64 KiB, ROM BAR 128 KiB or absent by option). Test: a configuration-space read of both functions returns the table.
2. **Pipe registers.** `GB_PIPE_SELECT` returns `0x00003fe4`; `GB_TILE_CONFIG` stores the written value with the pipe field limited to `MAX_PIPE` (read back the reduced value) and accepts 0, 3, 6 and 7; `SU_REG_DEST` is four bits, reset `0xf`; `GA_ENHANCE` four bits; `DST_PIPE_CONFIG`, `RB2D_DSTCACHE_MODE` and `HOST_PATH_CNTL` store; `GB_Z_PEQ_CONFIG` stores bit 0. Test: the start-up sequence of 1.1 leaves `0x1f`, `0xf`, `0x3`.
3. **Per-pipe state.** Four sets of the per-pipe counters (`ZB_ZPASS_DATA`) selected by `SU_REG_DEST` bit n; Mesa's query writes `ZB_ZPASS_ADDR` once per pipe with the selection `1 << n`. Test: a draw that covers four 16 by 16 tiles gives four counts.
4. **Memory-controller indirect port.** `MC_IND_INDEX` (address 6:0, write enable 8) and `MC_IND_DATA` over a 128-entry store, reads of the store without the write bit. Nothing on the R420 path calls it.
5. **CP.** Two microcode slots are not needed; accept 256 pairs through `CP_ME_RAM_ADDR`, `_DATAH`, `_DATAL` with the 8-bit high part, auto-increment, entries `0xfc` to `0xff` as the semaphore words (zero after the image); store `CP_RESYNC_ADDR` (bits 2:0) and `CP_RESYNC_DATA`. A faithful model writes `CP_RESYNC_DATA` to scratch register `CP_RESYNC_ADDR` when the colour back ends complete a pulse pair; ignoring it is safe for Linux (nothing reads it).
6. **Vertex.** Accept a vertex program of any length from one instruction, `VAP_CNTL` field 11:8 of 6.
7. **Fragment banks.** `US_CODE_BANK` (bank 3:0, mode 4), `US_CODE_EXT`, `US_ALU_EXT_ADDR_0..63`, the extended `US_CODE_ADDR`, `US_CODE_OFFSET` and `US_TEX_INST` bits: store 512 ALU and 512 texture words, decode a node's start and size as nine bits and a temporary index as six, `US_PIXSIZE` up to 63. Test vectors: the table in 3.2.
8. **Discard thresholds.** `RB3D_DISCARD_SRC_PIXEL_LTE/GTE_THRESHOLD` per channel compare for `DISCARD_SRC_PIXELS` modes 1 to 6.
9. **Limits.** None enforced for the R420 beyond what the registers hold: no 2560 constant.
10. **Replay.** Replay the nine R350 dumps with the deltas of 1.2 applied and expect the same pixels.

## 8. Unknown, and the route

| Unknown | Route |
|---|---|
| The FireGL X3's own AGP STATUS word and calibration bits (public R420 value: `0xff00021b`, capability at `0x58`, section 9.3) | a Prism `lspci -vv` or the PROM's "Found AGP capability" line; the PROM prints the word (the SAL 5.02 serial capture held prints no such line) |
| `CONFIG_MEMSIZE` and `CONFIG_APER_SIZE` of an X3-256 | the kernel's start-up lines or a register read on a Prism; none held |
| The ROM image's length and contents (format: AtomBIOS, section 9.4) | a dump from a board; none held |
| What `GA_ENHANCE` bits 2 and 3 do on an R420, and what is behind `MC_IND_*` | AMD's R4xx programming guide, not held |
| The R420 microcode's differences from the R300 image | none public |
| The sixth `US_PIXSIZE` bit; which `US_CODE_EXT` group the hardware pairs with a `US_CODE_ADDR` slot for two or three nodes (section 9.1); whether the `0x15` texture mask is the hardware's layout (section 9.2, likely a typo) | AMD's R4xx documents; or Mesa's own test results on an R420 |
| The 4x AA tiling order on an R420, the order of pixels inside a sample chunk and the meaning of "memory mapping" (the order is invisible to Mesa and Linux, section 9.5) | AMD's R4xx documents |
| Whether the R420 shows `4a4d` and `4a6d` with the same subsystem IDs on every board | a second capture |

## 9. The five rows that section 8 left open

Public sources close five rows here: how a node's code-extension bits pair with its `US_CODE_ADDR` slot, what Mesa's texture mask does to addresses, the R420's AGP STATUS word, whether the Prism's board has an option ROM, and the 4x colour order. The first two come from a model of Mesa's emitter run on node lists (the vectors below are its output); the rest from public captures. Every row below gives its rating; none was run on an R420. [Fragment arithmetic](r300-fp24.md) has the number-format half of this round.

### 9.1 `US_CODE_EXT` for two and three nodes

`US_CODE_EXT` holds, for each of four groups, the three high bits of an ALU start and of an ALU size (bit positions in 3.2). Mesa stores node *n* of a program that has `last + 1` nodes in `US_CODE_ADDR` slot `3 - last + n` (nodes are stored right-aligned, `r300_fragprog_emit.c:483-490`) but in extension group `3 - n` (`:331-351`). For one node both are 3. The vectors, computed by that rule (texture and ALU counts per node; `US_CONFIG` low bits are the last node, bit 3 first-node-has-texture; `RGBA_OUT` is set on the last node only):

| Program (texture, ALU per node) | `US_CONFIG` | `US_CODE_OFFSET` | `US_CODE_EXT` | `US_CODE_ADDR_0..3` | `US_CODE_BANK` writes |
|---|---|---|---|---|---|
| 2 nodes (2,10) (3,20) | `0x9` | `0x00100740` | `0` | `0, 0, 0x00020240, 0x004424ca` | `0`, `0` |
| 2 nodes (2,70) (3,10) | `0x9` | `0x001003c0` | `0x08040008` | `0, 0, 0x00020140, 0x00442246` | `0x10`, `0x11`, `0x10` |
| 2 nodes (0,1) (1,70) | `0x1` | `0x00000180` | `0x00200008` | `0, 0, 0, 0x00400141` | `0x10`, `0x11`, `0x10` |
| 2 nodes (4,40) (4,90) | `0x9` | `0x001c0040` | `0x00200010` | `0, 0, 0x000609c0, 0x00464668` | `0x10`, `0x11`, `0x12`, `0x10` |
| 2 nodes (4,70) (4,70) | `0x9` | `0x001c02c0` | `0x08240010` | `0, 0, 0x00060140, 0x00464146` | `0x10`, `0x11`, `0x12`, `0x10` |
| 3 nodes (2,10) (3,20) (1,5) | `0xa` | `0x00140880` | `0` | `0, 0x00020240, 0x000424ca, 0x0040511e` | `0`, `0` |
| 3 nodes (0,1) (1,70) (1,3) | `0x2` | `0x00040240` | `0x00201008` | `0, 0, 0x00000141, 0x00401087` | `0x10`, `0x11`, `0x10` |
| 3 nodes (2,30) (2,40) (2,70) | `0xa` | `0x001402c0` | `0x00009010` | `0, 0x00020740, 0x000229de, 0x00424146` | `0x10`, `0x11`, `0x12`, `0x10` |
| 4 nodes (0,20) (1,20) (1,30) (1,40) | `0x3` | `0x00080b40` | `0x00000048` | `0x000004c0, 0x000004d4, 0x00001768, 0x004029c6` | `0x10`, `0x11`, `0x10` |

(A program of at most 64 ALU and 32 texture instructions writes `US_CODE_EXT` as 0 and `US_CODE_BANK` as 0 before and after its code: the first and sixth rows. Slots below the first node are zero. Node 0 of the third and seventh rows is one ALU instruction at 0, so its slot is zero too.)

**The two readings.** Reading A (Mesa's): the group that belongs to a node is `3 - n` by execution order, whatever slot the node sits in. Reading B: group *g* pairs with slot *g*. They agree for one node and for any program whose nodes all have starts and sizes below 64 (every group is zero). They disagree as soon as a node's start or size reaches 64:

| Program | Slot 2 and 3 as reading A decodes them (ALU start, count) | As reading B decodes them |
|---|---|---|
| 2 nodes (0,1) (1,70), the test program | (0, 1), (1, 70) | (0, **65**), (1, **6**) |
| 2 nodes (2,70) (3,10) | (0, 70), (70, 10) | (**64**, **6**), (**6**, **74**) |
| 3 nodes (2,30) (2,40) (2,70) | slots 1 to 3: (0, 30), (30, 40), (70, 70) | (**64**, **94**), (30, 40), (**6**, **6**) |

**Evidence.** No AMD document carries any `US_CODE_EXT` text: the R3xx and R5xx guides and the M56 guide were searched for the register, its bank and mode names and the field names, and none has them. Mesa's own register dump (`r300_fragprog.c:54-59`) reads the ALU fields back with reading A (and reads only the low 5 bits of the texture start and size, so nothing in Mesa ever read the texture extension back), and it was added in the same commit as the emitter (c40ec20c, 13 December 2010, "r300g: Increase fragment shader limits for r400 cards"), so it is not an independent check. A third reading, group *g* with slot `3 - g`, would break every single-node program over 64 ALU instructions, which that commit exists to run; it is disfavoured but not excluded.

**Answer.** For a program of two or three nodes the pairs are as the table above gives them: each node's start and size go in the `US_CODE_ADDR` slot it sits in (right-aligned), and the high bits of ALU start and size go in the `US_CODE_EXT` group `3 - n` for node *n* in execution order (reading A). Unknown: whether the hardware pairs groups with nodes this way (A) or with slots (B). It would be settled by an AMD register text for `US_CODE_EXT`, which none of the guides read has, or by running the third row on a real R420 and seeing which node runs how many instructions. A program with every node start and size below 64 writes `US_CODE_EXT` as 0, where the two readings agree.

**Grade.** The vectors: *established* (Mesa's output, arithmetic reproduced). Which reading the hardware implements: *unknown*. A model that has to run Mesa's programs as Mesa meant them should decode with reading A (it is what Mesa's authors saw working for the programs they tried), keep the raw words, and make the pairing a single constant so reading B costs one line.

**Cheapest test.** Run the third row: one texture instruction and 70 ALU instructions in the second node, the first node a single ALU instruction. Under A the first node runs 1 instruction and the second 70; under B the first runs 65 and the second 6. Give every instruction a distinct constant output and read which sequence the pixel sees; a model's unit test only needs the per-slot decode above.

### 9.2 Mesa's `0x15` texture mask: which bits survive

A texture start or size is 9 bits on the R420: the low 5 in `US_CODE_ADDR` (start 16:12, size 21:17) and a 4-bit extension in bits 27:24 (start) and 31:28 (size). That is *inferred* from the register macros (`r300_reg.h:1798-1801` field widths of `0xf`) and from the 512-instruction limit, which needs 9 bits; no AMD text defines the extension. Mesa builds the extension as `(x >> 5) & 0x15`. `0x15` is binary 10101, so of the four bits of `x >> 5`, bits 0 and 2 survive (bits 5 and 7 of `x`) and bits 1 and 3 do not (bits 6 and 8 of `x`); bit 4 of the mask is outside a 4-bit field. The same expression with a shift of 6 builds the extension of the `US_CODE_OFFSET` end.

| Field | Bits of the 9-bit value that survive | Bits lost | Values written correctly | Source |
|---|---|---|---|---|
| `US_CODE_ADDR` texture start, `TEX_START` 16:12 and 27:24 | 4:0, 5, 7 | 6, 8 | 0 to 63 and 128 to 191 | `r300_fragprog_emit.c:327`; model |
| `US_CODE_ADDR` texture size (count - 1), 21:17 and 31:28 | 4:0, 5, 7 | 6, 8 | 0 to 63 and 128 to 191 | `:328`; model |
| `US_CODE_OFFSET` texture end, 22:18 (5-bit mask `31 << 18`, though AMD's field is 6 bits, 23:18) and 31:28 | 4:0, 6, 8 | 5, 7 | 0 to 31, 64 to 95, 256 to 287, 320 to 351 | `:481`, `r300_reg.h:1769`; R3xx p. 66; model |
| `US_CODE_OFFSET` texture offset | always 0 | | | `:480` |

What is written for texture counts around the limits (one node, one ALU instruction; the model's output):

| Texture instructions | `US_CODE_ADDR_3` as Mesa writes it | with a plain 4-bit extension | What the decoded size field gives |
|---|---|---|---|
| 33 | `0x10400000` | `0x10400000` | correct (end 32: bit 5 survives) |
| 65 | `0x00400000` | `0x20400000` | **1**, not 65 (bit 6 lost); `US_CODE_OFFSET` end also loses bit 5 |
| 70 | `0x004a0000` | `0x204a0000` | **6**, not 70 |
| 129 | `0x40400000` | `0x40400000` | correct (bit 7 survives) |

**Are programs over 64 texture instructions addressable?** By the register layout yes (9 bits reach 511; banks 0 to 15 hold 32 instructions each), *inferred*. Through Mesa's encoding only some are: a node whose texture start or size is in 64 to 127 or in 192 to 511 is mis-encoded, so a single-node program of 65 to 128 or of 193 to 512 texture instructions is read back with a size that is wrong by the lost bits, and 129 to 192 comes out right. The likeliest cause is decimal 15 typed in hex: the extension field is four bits wide, `0xf` would pass every bit, the commit adds a helper `R400_EXT_GET_MSBS(x, lsbs, mask)` that is never called, and the mask has been unchanged since (it is the same in the 26.2.4 tag and in `main` at `9f7b860dd1fe`). *Inferred*; no hardware run is cited anywhere. What the silicon does with the words as written is whatever its 9-bit decode gives.

**For a model.** Decode both fields as 9 bits (low 5 plus the 4-bit extension), store the raw words, and do not apply Mesa's mask on the receiving side: a guest that writes `0x004a0000` gets 6 texture instructions in that node. The `US_CODE_OFFSET` end is not known to be consumed by anything, so a model may store it without acting on it (*unknown*).

**Cheapest test.** Mesa's unit vector above (70 texture instructions, one ALU): send `US_CODE_ADDR_3 = 0x004a0000` and then `0x204a0000`; the first runs 6 texture instructions, the second 70. Only a card can say which one the hardware agrees with for the first word; the model must decode both as stated.

### 9.3 The R420's AGP STATUS word

| Item | Value | Source | Rating |
|---|---|---|---|
| Where the word sits | AGP capability at configuration offset `0x58`; STATUS is the dword at `0x5c`; Linux's register-window mirror `RADEON_AGP_STATUS` is `0x0f5c`, which is `0xf00 + 0x5c`, the same dword | `radeon_reg.h:114` ("/* PCI */"); an R420 `lspci -vv` below | established (the offset, on an R420 JN), inferred for the FireGL X3 |
| What a public R420 reports | `Capabilities: [58] AGP version 3.0`, `Status: RQ=256 Iso- ArqSz=0 Cal=0 SBA+ ITACoh- GART64- HTrans- 64bit- FW+ AGP3+ Rate=x4,x8` (a Mobility Radeon 9800, R420 JN, in a Dell laptop; posted 23 March 2015 at debianforum.de, thread 154554); the `Command` line of the same capture is `RQ=32 ArqSz=2 Cal=0 SBA+ AGP+ ... Rate=x4` | the post | established from a public post (the capture is not held here; verify before relying on it) |
| The dword that decodes to | `0xff00021b`: request queue field `0xff` (bits 31:24), SBA (bit 9), FW (bit 4), AGP 3.0 mode (bit 3), 8x (bit 1), 4x (bit 0); calibration (12:10), `ARQSZ` (15:13), isochronous (17) and 64-bit (5) are zero | the flags decoded with the bit meanings of `PCI_AGP_STATUS_*` (`pci_regs.h:279-286`) and `RADEON_AGPv3_MODE` 0x08; the AGP 3.0 rate bits (bit 0 4x, bit 1 8x) are from the AGP 3.0 specification, not held here | inferred (decoding of printed flags) |
| For the FireGL X3 (`4a4d`) and the R350 | two further captures of an AGP R3xx/R4xx card print the same line (a Radeon 9500 Pro, an R350 Radeon 9800 Pro, a Radeon X1650) in a search result that could not be opened; none is a FireGL, none is a Prism | search snippets only | unknown (the same word is *inferred* for the FireGL X3 and the FireGL X2, because the capability is part of the chip's own configuration block) |
| The PROM's gate | `status & 0xa == 0xa`: bits 3 and 1. `0xff00021b & 0xa = 0xa`, so the PROM enables AGP 3.0 8x | chips repository, `prism-pipe-enumeration.md` section 4 | established (code), inferred (word) |
| Calibration written by the PROM | status bits 12:10 = 0, so the calibration field of the bridge control word is 0 | same | inferred |
| Not the card's word | fglrx's printed `AgpState = 0x7d00023a ("hardware caps of chipset")` has the request queue 125 (`0x7d`), bit 5 (64-bit) set and the 4x bit clear: it is the bridge's mode word, which the card word above cannot produce | public Prism listing in the document index | established (the printed word), inferred (which side it is) |
| A read of this word by Linux | none on an R420: `radeon_agp_init` uses the bridge word alone for families after the RV350 | `radeon_agp.c:253-260` | established (code) |
| A Prism's own value | not printed in any capture held: the rack Prism's serial console at power-up (SAL 5.02, a 2020 video) prints only the discovery summary lines, no per-device PROM lines, before the video console takes over; the listing in the document index prints the bridge word only | frames read from the video | unknown for the Prism board |

**For a model.** Offer capability id 2 at `0x58` with revision `0x30` (AGP 3.0) and STATUS `0xff00021b`; the PROM's gate passes and Linux never reads the word. If a guest does read it through `0x0f5c`, return the same dword. **Cheapest test.** Read configuration `0x5c`: it must have bits 3 and 1 set, and `0xf00 + 0x5c` in the register window must return the same value.

### 9.4 Does the Prism's board have an option ROM, and does the PROM copy it

| Fact | Detail | Source | Rating |
|---|---|---|---|
| The board has a video ROM | on a rack Prism's console video the card prints its own banner before the EFI starts: **`RADEON X800 ATOMBIOS A301`** on an otherwise blank screen, 204 s into a 343 s power-up capture (SAL 5.02, EFI 1.10 [14.62]; the next screens are the EFI banner with "Default Kernel VGA console device selected: [0017:00:00.00]" and then the boot manager) | the rack-Prism boot video (SGUG forum thread 404, 31 December 2020), frames 204, 210, 216 and 222 | established |
| It is an AtomBIOS, not a legacy BIOS | the banner names "ATOMBIOS"; Linux's own R420 path (`radeon_atombios.c`) is the one that handles it | same | established (banner), inferred (consequence) |
| The ROM ran | the banner appears before any EFI text (the frame 6 s earlier is the serial console's last discovery lines); the EFI itself never runs the ROM and never programs a mode (chips repository, `efi-vga.md` section 5), so the PROM's emulator executed it | frames above; the chips page | established (banner text); inferred (that the PROM's emulator ran it) |
| The PROM maps and shadows it | `pciio_exec_rom` maps, shadows and runs it unless `NoBiosEmu` is set; the PROM placed the ROM BAR at `0x00120000`, 128 KiB, in the 2019 serial log | chips repository `prism-pipe-enumeration.md` section 6; IRIXnet thread 849, page 2 | established (code), established (BAR) |
| The EFI copies it | `AltixPciDeviceInit` copies the image into pool memory and publishes it as the device's `RomImage` | chips repository `efi-vga.md` section 5 | established (code) |
| A retail FireGL X3 carries one | a public video BIOS database lists a dump for the card with device id `1002:4a4d` (AGP, 256 MB) | a search result; the page itself could not be retrieved (HTTP 403) | established (listing), not verified |
| Chip behind the banner | "X800" is the retail name of the R420 board family; no FireGL name is printed | the banner | inferred that it is an R420 board (the video does not say which Prism board it is) |
| ROM size and contents | 128 KiB window; SGI's image for the board is 56832 bytes ([section 9.6](#96-the-video-rom-and-its-connector-table)) | SGI's flash tool package | established |

**Conclusion.** The ROM exists (established) and the PROM runs it (inferred); the earlier "do not fit one unless it posts the card" advice stands, and the banner says what a guest-visible stand-in has to be: an image the PROM's x86 interpreter can run that identifies itself as an AtomBIOS and leaves the card in 80 by 25 colour text. A model that leaves the ROM BAR at 0 loses the banner and the PROM's call; the EFI text console then depends on the model's own VGA core coming up in text mode (section 5.3). **Cheapest test.** With the ROM BAR sized at 128 KiB and holding a ROM whose first bytes are the signature `55 aa`, the PROM executes the image and the text console shows its banner; with no image the BAR must read 0 on the sizing write.

### 9.5 The 4x multisample colour order

The statement (R5xx p. 141, section 10.4.8) is quoted in section 4. What follows from it:

| Item | Detail | Source | Rating |
|---|---|---|---|
| Block geometry | a 4 by 4 pixel block of a 4x buffer in a 32-bit format is 16 pixels x 4 samples x 4 bytes = 256 bytes = 8 cache lines of 32 bytes; "all 16 sample 0s are in one chunk" of 64 bytes (two lines), then the sample 1s, and so on | R5xx p. 141 | established (the sentence) |
| R300 order | sample 0 in lines 0 and 1, sample 1 in lines 2 and 3, sample 2 in lines 4 and 5, sample 3 in lines 6 and 7 | same | established |
| R420 order, block with an even x index | as the R300 | same | established |
| R420 order, block with an odd x index | "the top and bottom halves interchanged": lines 4 to 7 first, then 0 to 3, so sample 2 in lines 0 and 1, sample 3 in lines 2 and 3, sample 0 in lines 4 and 5, sample 1 in lines 6 and 7 | same: "block (1,0) would have samples 2 and 3 before samples 0 and 1" | established (the sentence); the line map is a reading |
| Order of the 16 pixels inside a sample's chunk | not stated | | unknown |
| The condition "only applies when memory mapping is disabled" | the guide never defines the term. Linux's family flag `RADEON_NEW_MEMMAP` is carried by every R420 device id including `4a4d` (`drm_pciids.h:61`) and is read by no kernel mode-setting code (searched `radeon_device.c`, `r300.c`, `radeon.h`), so it does not settle it | R5xx p. 141 and p. 8 | unknown |
| Is the layout visible to software | **no for Mesa and Linux.** The guide: the subsample buffer's "storage format ... is optimized for and proprietary to the CB", the colour tiling bits "have no effect on the tiling of the subsample buffer", and the buffer "can neither be displayed nor used as a texture"; only a resolve pass reads it (R5xx p. 143). Mesa always macrotiles a multisample buffer (`r300_texture_desc.c:81-83`), never reads it with the CPU or as a texture ("Can't read MSAA textures", `r300_blit.c:595-598`, `:860-862`) and resolves with the colour block's resolve mode (`r300_blit.c:746-784`, `r300_emit.c:394-411`) | R5xx p. 143; Mesa | established (the sentences), established (Mesa) |

So a model has no use for the byte order of the 4x buffer as long as its resolve gives the same pixels: the sum of the four samples divided by four per colour channel, alpha from sample 0 unless `AARESOLVE_ALPHA` asks for an average (R5xx p. 144). The exact order matters only to a guest that reads the subsample buffer as raw memory, and no public software does. **Cheapest test.** A resolve of the same 4x scene positioned at an even x block and at an odd x block must give identical pixels; any model that keeps its own sample layout passes it.

### 9.6 The video ROM and its connector table

SGI ships the board's video ROM in its flash tool package, `sg2flash-0.1.0-sgi306rp2.0.1.0.ia64.rpm` (SGI ProPack 3 SP6 proprietary software CD), as `usr/share/gfx/sg4.bin`: 56832 bytes, sha256 `e6e740a024ebde3998fc2d05af7468fe8dad4a846505e64c47b9557910be8f12`. Its PCI data structure names `1002:4a4d`, its ATOM header subsystem `1002:4a4d`, its banner is `RADEON X800 ATOMBIOS A301`, the one the rack Prism prints, and its checksum is good. That it is the image a shipped X3-256 carries is **inferred** from those matches.

The connectors come from the ATOM `SupportedDevicesInfo` table (ROM offset 0xb504, format 1.1) and `GPIO_I2C_Info` (0xb51c), read as Linux's `radeon_get_atom_connector_info_from_supported_devices_table` reads them. The table version has no object table and no interrupt-source map.

| Connector (Linux name) | Devices | DAC | TMDS | DDC | Hot-plug |
|---|---|---|---|---|---|
| DVI-I-1 | CRT1, DFP1 | primary (DAC 1) | internal | line ID 0x91: `GPIO_DVI_DDC` (0x64) | `HPD1` |
| DVI-I-2 | CRT2, DFP2 | TV DAC (DAC 2) | external, on the DVO port | line ID 0x92: `GPIO_MONID` (0x68) | `HPD2` |
| S-video | TV1 | TV DAC (DAC 2) | none | none | none |

| Fact | Rating |
|---|---|
| Devices, DACs and DDC line IDs | established (the ROM's tables) |
| DDC pins, as clock and data bit numbers: drive 1 and 0, read 9 and 8, enable 17 and 16 | established (the ROM's GPIO table) |
| Internal and external TMDS, and `HPD1` and `HPD2`: Linux assigns them by device number (DFP1, DFP2); the ROM states neither | inferred |
| The bracket carries two DVI-I connectors with a round StereoSync connector between them, and no S-video jack: the ROM declares a TV output that the board does not bring out | established (SGI 007-4701-004, Figure 1-3), inferred (no other S-video path) |
| The console monitor goes on the left connector of pipe 0; `MonitorLayout` channel 1 is the left connector and channel 2 the right (007-4701-004, "Connecting a Monitor" and "Configuring Monitor Types") | established (the guide) |
| The left connector is DVI-I-1, the primary DAC, internal TMDS one: channel 1 is taken to be the primary output. No source read ties a bracket position to a DDC line; a card photograph with traces, or the driver's channel setup, would | inferred |

**For a model.** Hang the console monitor on DVI-I-1: analogue on the primary DAC, EDID on `GPIO_DVI_DDC`. Linux only finds these connectors when it finds an AtomBIOS; with no ROM it uses its generic table, whose VGA-1 the board does not have.

## Where the numbers come from

The register tables are read from the files named. The R350 baseline values are from the nine dumps of Mesa 26.2.4 command buffers that a Linux guest sent to a software model of the R350 (a clear, a flat and a Gouraud triangle, textures, blending, scissor, lines and a one-point readback). The R420 stream is derived: section 1.2 applies its changes to one draw of a dump (the two vertex-program registers, and the registers added), and the vectors in 3.2 are the arithmetic of Mesa's field macros for one node, checked by a small model with 23 assertions that also covers the pipe arithmetic and the point clamps. No derived row was run against an R420 or a model of one.
