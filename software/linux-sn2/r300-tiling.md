# R300 and R350 tiled surfaces: colour, depth and texture layouts, scan-out, and what is hardware against what is declared

What the three 3D units (colour buffer, Z buffer, texture sampler) and the display controller do with the tile bits that Linux `radeon` and Mesa's `r300` driver declare, with one address formula for every layout combination a Mesa draw uses. It is written so a model can implement tiled colour, depth and texture without guessing, and it says where the answer is a software expectation or still unknown.

Section 10 also answers three shader and vertex-stream questions: the vertex program (PVS) swizzle selects 6 and 7, the fragment ALU (US) alpha operand selects 0 to 8, and how `VAP_PROG_STREAM_CNTL` (PSC) `LAST_VEC` relates to the `3D_LOAD_VBPNTR` array count.

**Grades.** *established*: stated by AMD's published register references or read in full in the named public file at the revision below. *software expectation*: what a public driver writes or relies on, never a statement about silicon. *inferred*: reasoned, reason given. *unknown*: no public source states it. Mesa and Linux describe what the chips accept. A driver author's remark about hardware behaviour in a commit message or comment is cited as a software expectation, not as a measurement. Nothing on this page is a capture of silicon or of the closed fglrx driver, and no IRIX file was read for it: the one fact that rests on a shipped IRIX binary (the block order inside a macro tile) is carried over from [tiled-scanout.md](../../devices/display/tiled-scanout.md) and graded there.

**Sources.**

- AMD *Radeon R3xx 3D Register Reference*, revision 1.0, 25 February 2008 (cited "R3xx p. N"; `RB3D_COLORPITCH` p. 13, `GB_TILE_CONFIG` p. 30, `TX_FILTER1` p. 51, `TX_FORMAT2` and `TX_OFFSET` p. 56 to 57, `US_TEX_INST` p. 68 to 69, `ZB_BW_CNTL` p. 92, `ZB_FORMAT` and `ZB_DEPTHPITCH` p. 94 to 95).
- AMD *Radeon R5xx Acceleration*, revision 1.5, 8 June 2010 (cited "R5xx p. N", printed page numbers; chapter 2 tiling p. 9 to 10, chapter 4 texture memory layout p. 13 to 16, notes on the colour buffer p. 143 to 145). It documents the R5xx generation. Statements below that rest on it say whether they carry over to R300 and R350.
- Mesa tag `mesa-26.2.4` (commit `96cb43121031`), `src/gallium/drivers/r300/` (`r300_texture_desc.c`, `r300_texture.c`, `r300_emit.c`, `r300_blit.c`, `r300_reg.h`, `compiler/`) and `src/gallium/winsys/radeon/drm/` (`radeon_drm_bo.c`, `radeon_drm_cs.c`). Mesa 7.11.2 `src/mesa/drivers/dri/radeon/radeon_tile.c` (the old software micro tiler). https://gitlab.freedesktop.org/mesa/mesa
- Linux `linux-sn2` commit `eb5ca12536d3551d919e5cb07a8b8eb0c2eafe03`, `drivers/gpu/drm/radeon/` (`r300.c`, `r100.c`, `r300_reg.h`, `radeon_reg.h`, `radeon_object.c`, `radeon_legacy_crtc.c`, `radeon_fbdev.c`, `radeon_gem.c`). Line numbers refer to it.
- libdrm tag `libdrm-2.4.134` (commit `e984d448b8b1`): `include/drm/radeon_drm.h` has the `RADEON_TILING_*` flag values; `radeon/radeon_surface.c` handles R600 and later only and says nothing about R300.
- xf86-video-ati, head commit `f317c8908e87`: `src/radeon_bo_helper.c` (`RADEONMacroSwitch`, `MicroBlockTable`, the tiling choice) and `src/drmmode_display.c` (alignment functions). The user-mode-setting code with `radeon_tile.c`-style surface set-up is gone from it; its facts are in [tiled-scanout.md](../../devices/display/tiled-scanout.md) at release 6.14.6.

Register values below that Mesa writes were also read from a dump of the command buffers Mesa 26.2.4 sent, with default settings, to a software model of the R350. The dump shows what Mesa emits, not what the chip does. Every value is also derived by hand from the Mesa code, and the two agree.

## 1. Summary

- The chip does the address swizzle. `RB3D_COLORPITCH` (0x4e38 to 0x4e44) tile bits steer the colour buffer, `ZB_DEPTHPITCH` (0x4f24) the Z buffer, `TX_OFFSET` (0x4540 to 0x457c) bits 4:2 the sampler, `CRTC_OFFSET_CNTL` (0x228) the display. The colour buffer, Z buffer and sampler read and write one layout for a given pixel size (section 4); that the display reads the same order is inferred. Software only declares the bits and allocates the memory.
- A 32-byte **micro block** is the unit. A **macro tile** is 2048 bytes: 8 by 8 micro blocks, re-ordered inside the tile by a bank swizzle that also depends on the parity of the tile's own column and row.
- Mesa's default for a render target is macro and micro tiled (`RB3D_COLORPITCH0 = 0x00c30040`, a 64 by 64 ARGB8888 buffer); for 16-bit pixels the micro block is the 4 by 4 square. Mesa's Z buffer is **always** micro tiled, even with `R300_DEBUG=notiling` (`ZB_DEPTHPITCH = 0x00040040`: 16-bit, micro square, no macro). A model that supports only linear Z cannot run Mesa at all once a draw enables depth.
- Mesa's default colour clear on a 16- or 32-bit macro-tiled buffer splits the work: the colour buffer clears the first half and the Z buffer clears the second through `ZB_BW_CNTL.ZB_CB_CLEAR`. The Z unit then writes the colour buffer's layout, which is why colour and Z share one layout (section 5.3).
- Hyper-Z (hierarchical Z, compressed Z, fast fill) is not needed by the depth path. Linux refuses the control bits unless the client owns Hyper-Z and Mesa never asks on an R350 (section 5.2).
- The exact order of the 64 micro blocks inside a macro tile is stated by one source only (section 4.4). It is carried here as a **software expectation**, with what would settle it in section 9.

## 2. Hardware against declared

| Piece | Who | Detail | Rating |
|---|---|---|---|
| Swizzle of colour-buffer reads and writes | chip (colour buffer) | `RB3D_COLORPITCH` bits 16 (macro), 18:17 (micro), 20:19 (endian swap) | established (R3xx p. 13) |
| Swizzle of Z reads and writes | chip (Z buffer) | `ZB_DEPTHPITCH` bits 16, 18:17, 20:19 | established (R3xx p. 94) |
| Swizzle of texel fetch | chip (sampler) | `TX_OFFSET` bit 2 (macro), 4:3 (micro), 1:0 (endian) of the base-map register | established (R3xx p. 56 to 57) |
| Switch back to macro-linear for a small image or mip level | chip (sampler) | automatic, no register bit in the R3xx reference; R5xx adds `TX_FILTER1.MACRO_SWITCH` for the other threshold (section 6.2) | established for the existence (R5xx p. 15); threshold per section 6.2 |
| Scan-out swizzle | chip (display) | `CRTC_OFFSET_CNTL` bits 15 (macro), 13 (micro), 9 (X/Y start mode); `CRTC_TILE_X0_Y0` (0x350) | software expectation ([tiled-scanout.md](../../devices/display/tiled-scanout.md)) |
| Buffer size, pitch padding, mip level offsets, where the macro switch happens | software | Mesa's `r300_texture_desc.c`; the kernel only checks `pitch * bytes * height` against the buffer | established (code) |
| Tile bits in the stream | software | Mesa writes them itself. Linux rewrites bits 18:16 of `COLORPITCH` and `DEPTHPITCH` and ORs bits 4:2 into `TX_OFFSET` from the buffer's `RADEON_TILING_*` flags **only** when the client does not pass `RADEON_CS_KEEP_TILING_FLAGS`; Mesa passes it on the GFX and compute rings, the only ones this chip has (`radeon_drm_cs.c:688-690`) | established (`r300.c:723-735, 787-806, 872-891`; Mesa `radeon_drm_cs.c:690`) |
| Kernel tile flags per buffer | software | `RADEON_TILING_MACRO` 0x1, `MICRO` 0x2, `SWAP_16BIT` 0x4, `SWAP_32BIT` 0x8, `SURFACE` 0x10, `MICRO_SQUARE` 0x20. For an R300-class buffer Mesa's `radeon_bo_set_metadata` sets only the tile bits MACRO, MICRO and MICRO_SQUARE, never SURFACE. The same function also ORs the Evergreen bank width, bank height, tile split and macro-tile aspect fields from the buffer metadata (zero for R300) and sets `R600_NO_SCANOUT` only on SI and later (`radeon_drm_bo.c:907-960`) | established |
| CPU view of a tiled buffer | software | The CPU sees raw memory order unless the kernel programs a surface register. It does that only for a buffer with `RADEON_TILING_SURFACE` (`radeon_bo_check_tiling`), which Mesa never sets, so a CPU map of a Mesa tiled buffer shows the physical order. Mesa reads tiled buffers back with a textured draw into a linear staging buffer instead (`r300_transfer.c`) | established |
| Surface registers (CPU aperture) | chip, programmed by the kernel | `SURFACEn_INFO` (0x0b0c + 16n): on R300 bit 16 macro, bit 17 micro, pitch in 8-byte units in the low bits, plus the lower and upper bound registers. They make the aperture present a tiled buffer as linear; no source read for this page states the order they use | established for the bits (`r100.c:3117-3162`, `r300_reg.h:30-32`); order unknown |

## 3. Register decode

### 3.1 `RB3D_COLORPITCH0` = 0x00c30040

Fields from R3xx p. 13 (the R5xx reference, p. 166, has the same layout plus extra formats). Each of 0x4e38, 0x4e3c, 0x4e40 and 0x4e44 has the same fields.

| Bits | Field | Value in 0x00c30040 | Meaning | Rating |
|---|---|---|---|---|
| 13:1 | `COLORPITCH` | 0x20 | pitch in units of 2 pixels, so the register value with other fields clear is the pitch in pixels (bit 0 must be 0): 64 pixels = 256 bytes. Maximum 0x3ffe (16382 pixels); Linux masks with 0x3ffe | established |
| 16 | `COLORTILE` | 1 | macro tiled (2048-byte macro tiles) | established |
| 18:17 | `COLORMICROTILE` | 1 | 0 linear, 1 tiled (32-byte block; 4 by 2 pixels at 32 bits), 2 square tiled (4 by 4, 16-bit pixels only), 3 reserved | established |
| 20:19 | `COLORENDIAN` | 0 | 0 no swap, 1 word swap (2 bytes in 16-bit), 2 dword swap (4 bytes in 32-bit), 3 half-dword swap (two 16-bit in 32-bit). Mesa writes 0 on a little-endian host (`r300_texture.c:56-62`) | established |
| 24:21 | `COLORFORMAT` | 6 | ARGB8888. R3xx values: 3 ARGB1555, 4 RGB565, 6 ARGB8888, 7 ARGB32323232, 9 I8, 10 ARGB16161616, 11 and 12 YUV422 packed, 13 UV88, 15 ARGB4444. R5xx adds 0, 1, 2, 5 and 14. Linux gives 2 bytes per pixel to 3, 4, 13, 15; 4 to 6; 8 to 10; 16 to 7; 1 to 9, 11, 12 (`r300.c:808-840`) | established |
| 31:25 | | 0 | reserved | |

So 0x00c30040 is a 64-pixel-pitch, macro and micro tiled ARGB8888 buffer with no byte swap. With tiling disabled Mesa writes 0x00c00040. The value is `stride | (6 << 21) | (1 << 16) | (1 << 17)` in `r300_texture.c:1066-1071`.

Hardware granularity of the width and height of the buffer (R5xx p. 145, a table the R3xx guide lacks; the micro-tile rows agree with Mesa's table and the R3xx tile definitions, so it is taken to apply to R300 and R350, **inferred**):

| Pixel size | Macro | Micro | Width multiple (pixels) | Height multiple (rows) | Base alignment (bytes) |
|---|---|---|---|---|---|
| 8 bits | | | 32 | 2 | 32 |
| 8 bits | | tiled 8x4 | 8 | 4 | 32 |
| 8 bits | tiled | | 256 | 8 | 2048 |
| 8 bits | tiled | tiled | 64 | 32 | 2048 |
| 16 bits | | | 16 | 2 | 32 |
| 16 bits | | tiled 8x2 | 8 | 2 | 32 |
| 16 bits | | square 4x4 | 4 | 4 | 32 |
| 16 bits | tiled | | 128 | 8 | 2048 |
| 16 bits | tiled | tiled 8x2 | 64 | 16 | 2048 |
| 16 bits | tiled | square 4x4 | 32 | 32 | 2048 |
| 32 bits | | | 8 | 2 | 32 |
| 32 bits | | tiled 4x2 | 4 | 4 | 32 |
| 32 bits | tiled | | 64 | 8 | 2048 |
| 32 bits | tiled | tiled 4x2 | 32 | 16 | 2048 |
| 64 bits | | | 4 | 2 | 32 |
| 64 bits | | tiled 2x2 | 2 | 2 | 32 |
| 64 bits | tiled | | 32 | 8 | 2048 |
| 64 bits | tiled | tiled 2x2 | 16 | 16 | 2048 |
| 128 bits | | | 2 | 1 | 32 |
| 128 bits | tiled | | 16 | 8 | 2048 |

The "width multiple" of a macro-tiled row is the macro tile width, so the pitch of a macro-tiled buffer is a multiple of it. `COLOROFFSET` (0x4e28) bits 31:5 give 32-byte granularity; a macro-tiled buffer needs 2048. Linux checks neither and only tests `pitch * bytes * height <= buffer size` (`r100.c:2289`).

### 3.2 `ZB_DEPTHPITCH` = 0x00040040 and the other values Mesa writes

Fields from R3xx p. 94 (R5xx p. 282).

| Bits | Field | Meaning | Rating |
|---|---|---|---|
| 13:2 | `DEPTHPITCH` | pitch in units of 4 pixels, so the register value with other fields clear is the pitch in pixels (bits 1:0 clear). Linux masks 0x3ffc | established |
| 16 | `DEPTHMACROTILE` | 1 macro tiled (2 KiB aligned) | established |
| 18:17 | `DEPTHMICROTILE` | 0 linear, 1 tiled, 2 square tiled (16-bit pixels only), 3 reserved | established |
| 20:19 | `DEPTHENDIAN` | same encoding as the colour endian field | established |

| Value | Where | Decode |
|---|---|---|
| 0x00040040 | Mesa with tiling disabled, 64 by 64, 16-bit depth, `ZB_FORMAT` 0 | pitch 64; macro 0; micro 2 (square 4x4); no swap. Mesa's depth buffer is micro tiled even with `R300_DEBUG=notiling` (`r300_texture_desc.c:503-506`: `is_zb` skips the "no microtiling when disabled" early return; `r300_texture.c:1231-1242` forces it for imported buffers) |
| 0x00030040 | Mesa with default tiling, the Z side of the split colour clear for a 32-bit target, `ZB_FORMAT` 2 | pitch 64; macro 1; micro 1 (4x2); this is `COLORPITCH & 0x1ffffc`, i.e. the colour buffer's tile bits (`r300_texture.c:1304`) |
| 0x00040400 | the same driver for a 1024 by 768 16-bit depth buffer, no macro | pitch 1024; micro 2 |

`ZB_FORMAT` (0x4f10) bits 3:0: 0 16-bit integer Z, 1 16-bit compressed 13E3, 2 24-bit integer Z with 8-bit stencil in the least significant byte (so depth in bits 31:8, stencil in 7:0); 3 to 15 reserved (R3xx p. 95). Linux gives 2 bytes to formats 0 and 1 and 4 bytes to format 2 (`r300.c:853-865`).

### 3.3 `TX_OFFSET_n` and the other texture state

`TX_OFFSET_0` is at 0x4540, `TX_OFFSET_15` at 0x457c (R3xx p. 56 to 57; R5xx p. 228).

| Bits | Field | Meaning | Rating |
|---|---|---|---|
| 1:0 | `ENDIAN_SWAP` | 0 none, 1 16-bit swap, 2 32-bit swap, 3 half-dword swap | established |
| 2 | `MACRO_TILE` | 0 the 2 KiB page is linear, 1 tiled | established |
| 4:3 | `MICRO_TILE` | 0 the 32-byte cache line is linear, 1 tiled, 2 tiled square (16-bit texels only), 3 reserved | established |
| 31:5 | `TXOFFSET` | 32-byte aligned pointer to the base map; 2 KiB aligned when macro tiled (R5xx p. 13 to 14) | established |

`TX_OFFSET = 0x0000000c` (macro and micro tiled, offset 0, no swap) is what Mesa writes for the textured readback blit of a tiled render target. Linux ORs the kernel flags into bits 4:2 only without `KEEP_TILING_FLAGS`, and adds the buffer's GPU address to the whole word, so the low five bits survive when Mesa sets them (`r300.c:723-735`).

`TX_FORMAT0` (0x4480): width minus 1 in bits 10:0, height minus 1 in 21:11, depth log2 in 25:22, number of levels beyond the base in 29:26, projected 30, **`TXPITCH_EN` bit 31**. `TX_FORMAT2` (0x4500) bits 13:0 `TXPITCH`: the pitch **minus one**, in texels, used instead of the width for addressing when `TXPITCH_EN` is set; maximum 16K texels (R3xx p. 56). Mesa sets both bits for any texture whose width is not a power of two or whose stride differs from the width, and writes `(pitch - 1) & 0x1fff` (`r300_texture.c:995-1001`); Linux decodes 14 bits (`r300.c:1036-1038`). R5xx adds `TXWIDTH_11`, `TXHEIGHT_11` in `TX_FORMAT2` bits 15 and 16 for 4096-texel images and `TX_FILTER1.MACRO_SWITCH` (bit 22).

## 4. Layout

### 4.1 Micro blocks and macro tiles

A micro block is 32 consecutive bytes. The pixels it holds (R5xx p. 9; Mesa `r300_get_pixel_alignment`, `r300_texture_desc.c:22-42`; the two list the same sizes entry for entry):

| Pixel size | Micro linear (w x h) | Micro tiled (1) | Square (2) | Macro tile, micro linear | Macro tile, micro tiled | Macro tile, square |
|---|---|---|---|---|---|---|
| 8 bits | 32 x 1 | 8 x 4 | none | 256 x 8 | 64 x 32 | |
| 16 bits | 16 x 1 | 8 x 2 | 4 x 4 | 128 x 8 | 64 x 16 | 32 x 32 |
| 32 bits | 8 x 1 | 4 x 2 | none | 64 x 8 | 32 x 16 | |
| 64 bits | 4 x 1 | 2 x 2 | none | 32 x 8 | 16 x 16 | |
| 128 bits | 2 x 1 | none | none | 16 x 8 | | |

Which units accept which micro block (R5xx p. 9): 8-bit 8x4: texture, colour buffer, host path; 16-bit 4x4: texture, colour buffer, **Z buffer**, host path; 16-bit 8x2: texture, colour buffer, host path, **display**; 32-bit 4x2: texture, colour buffer, **Z buffer**, host path, **display**; 64-bit 2x2: texture and host path only. So the Z buffer has only the 4x4 square at 16 bits and the 4x2 at 32 bits, and the display has only 8x2 (16-bit) and 4x2 (32-bit) micro tiling. Mesa nevertheless sets micro tiling on 64-bit colour targets; the R5xx table is **inconsistent** with that, and no public source settles it (unknown; a model can accept it).

Macro tile size is 8 by 8 micro blocks times the micro block size, so always 2048 bytes (R5xx p. 9, established). Mesa picks the micro form per format: 1, 4 and 8 bytes per pixel take 1 (tiled), 2 bytes take 2 (square), others stay linear, and a scan-out buffer is always micro linear (`r300_texture_desc.c:511-521`). The old software tiler in Mesa 7.11.2 (`radeon_tile.c`) writes micro blocks the same way: pixels row by row inside a block (x fastest), 4 by 4 for 16-bit depth, 8 by 2 for other 16-bit, 4 by 2 for 32-bit, 8 by 4 for 8-bit, 2 by 2 for 64-bit; blocks in raster order, each row of blocks `pitch / block_width * 32` bytes long (software expectation: the classic driver used it for texture uploads).

### 4.2 The four combinations

`bpp` is bytes per pixel, `pitch_px` the pitch in pixels, `(mw, mh)` the micro block from the table, `base` the surface base.

```
# micro block geometry
(mw, mh) = micro_linear ? (32 / bpp, 1) : table[bpp][micro]   # micro: 0 linear, 1 tiled, 2 square

mbx = x / mw ; mby = y / mh                                    # micro block coordinates
in  = micro_linear ? (x % mw) * bpp
                   : ((y % mh) * mw + (x % mw)) * bpp          # row-major inside the block

if not macro:                                                  # macro-linear
    addr = base + (mby * (pitch_px / mw) + mbx) * 32 + in      # rows of blocks, 32-byte aligned
else:                                                          # macro-tiled, pitch_px a multiple of 8 * mw
    tile = (mby >> 3) * (pitch_px / (8 * mw)) + (mbx >> 3)     # macro tiles in raster order
    blk  =   bit(mbx, 0)                  << 0                 # 6-bit index of the block in the tile
           | bit(mby, 0)                  << 1
           | (bit(mbx, 1) ^ bit(mby, 2))  << 2
           | (bit(mbx, 2) ^ bit(mby, 1))  << 3
           | (bit(mbx, 2) ^ bit(mby, 3))  << 4
           | (bit(mbx, 3) ^ bit(mby, 2))  << 5
    addr = base + tile * 2048 + blk * 32 + in
```

The macro-linear cases and the micro block geometry are **established** (R5xx p. 9 to 14: rows of micro tiles in row-column order, each row 32-byte aligned; the in-block pixel order is the software expectation above). The macro-tiled cases follow the formula in [tiled-scanout.md](../../devices/display/tiled-scanout.md), where `blk` is a **software expectation** (single source, section 4.4). The formula reproduces every worked example of that page, and for each combination, with an even and an odd number of macro tiles per row, it maps a surface onto distinct, dense addresses.

Offset bits inside a 2048-byte macro tile (`a10..a0`), derived from the formula by flipping single coordinate bits; `x6`, `y3` and the like are bits that lie **outside** the tile and carry the parity of the tile's column and row:

| Case | a0 | a1 | a2 | a3 | a4 | a5 | a6 | a7 | a8 | a9 | a10 | Tile |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 32 bit, micro linear (64x8) | 0 | 0 | x0 | x1 | x2 | x3 | y0 | x4^y2 | x5^y1 | x5^y3 | x6^y2 | `(y>>3)*(pitch_px/64) + (x>>6)` |
| 32 bit, micro tiled 4x2 (32x16) | 0 | 0 | x0 | x1 | y0 | x2 | y1 | x3^y3 | x4^y2 | x4^y4 | x5^y3 | `(y>>4)*(pitch_px/32) + (x>>5)` |
| 16 bit, micro linear (128x8) | 0 | x0 | x1 | x2 | x3 | x4 | y0 | x5^y2 | x6^y1 | x6^y3 | x7^y2 | `(y>>3)*(pitch_px/128) + (x>>7)` |
| 16 bit, micro tiled 8x2 (64x16) | 0 | x0 | x1 | x2 | y0 | x3 | y1 | x4^y3 | x5^y2 | x5^y4 | x6^y3 | `(y>>4)*(pitch_px/64) + (x>>6)` |
| 16 bit, square 4x4 (32x32) | 0 | x0 | x1 | y0 | y1 | x2 | y2 | x3^y4 | x4^y3 | x4^y5 | x5^y4 | `(y>>5)*(pitch_px/32) + (x>>5)` |
| 8 bit, micro linear (256x8) | x0 | x1 | x2 | x3 | x4 | x5 | y0 | x6^y2 | x7^y1 | x7^y3 | x8^y2 | `(y>>3)*(pitch_px/256) + (x>>8)` |
| 8 bit, micro tiled 8x4 (64x32) | x0 | x1 | x2 | y0 | y1 | x3 | y2 | x4^y4 | x5^y3 | x5^y5 | x6^y4 | `(y>>5)*(pitch_px/64) + (x>>6)` |

### 4.3 ARGB8888, XRGB8888 and RGB565 spelled out

`W` is the width in pixels, `align(W, n)` rounds up to a multiple of `n`, `bit(v, i)` is bit `i` of `v`. `pitch_px` is the pitch in pixels the register is given. The first column of each address is the byte offset from the surface base. XRGB8888 is the same layout as ARGB8888 (the format field is 6 for both; the X channel is just not meaningful). RGB565 uses format 4. Mesa's default for 16-bit pixels is the 4 by 4 square micro block; the 8 by 2 block is the one the display accepts.

ARGB8888 and XRGB8888 (4 bytes per pixel):

| Layout | `pitch_px` for width `W` | Byte offset of pixel (x, y) |
|---|---|---|
| linear | `align(W, 8)` | `(y * pitch_px + x) * 4` |
| micro only, 4x2 | `align(W, 4)` | `((y>>1) * (pitch_px/4) + (x>>2)) * 32 + ((y&1)*4 + (x&3)) * 4` |
| macro only, 64x8 | `align(W, 64)` | `((y>>3) * (pitch_px/64) + (x>>6)) * 2048 + off` with `off = ((x&7)<<2) \| bit(x,3)<<5 \| bit(y,0)<<6 \| (bit(x,4)^bit(y,2))<<7 \| (bit(x,5)^bit(y,1))<<8 \| (bit(x,5)^bit(y,3))<<9 \| (bit(x,6)^bit(y,2))<<10` |
| macro and micro, 32x16 | `align(W, 32)` | `((y>>4) * (pitch_px/32) + (x>>5)) * 2048 + off` with `off = ((x&3)<<2) \| bit(y,0)<<4 \| bit(x,2)<<5 \| bit(y,1)<<6 \| (bit(x,3)^bit(y,3))<<7 \| (bit(x,4)^bit(y,2))<<8 \| (bit(x,4)^bit(y,4))<<9 \| (bit(x,5)^bit(y,3))<<10` |

RGB565 (2 bytes per pixel):

| Layout | `pitch_px` for width `W` | Byte offset of pixel (x, y) |
|---|---|---|
| linear | `align(W, 16)` | `(y * pitch_px + x) * 2` |
| micro only, 8x2 | `align(W, 8)` | `((y>>1) * (pitch_px/8) + (x>>3)) * 32 + ((y&1)*8 + (x&7)) * 2` |
| micro only, square 4x4 | `align(W, 4)` | `((y>>2) * (pitch_px/4) + (x>>2)) * 32 + ((y&3)*4 + (x&3)) * 2` |
| macro only, 128x8 | `align(W, 128)` | `((y>>3) * (pitch_px/128) + (x>>7)) * 2048 + off` with `off = ((x&31)<<1) \| bit(y,0)<<6 \| (bit(x,5)^bit(y,2))<<7 \| (bit(x,6)^bit(y,1))<<8 \| (bit(x,6)^bit(y,3))<<9 \| (bit(x,7)^bit(y,2))<<10` |
| macro and micro 8x2, 64x16 | `align(W, 64)` | `((y>>4) * (pitch_px/64) + (x>>6)) * 2048 + off` with `off = ((x&7)<<1) \| bit(y,0)<<4 \| bit(x,3)<<5 \| bit(y,1)<<6 \| (bit(x,4)^bit(y,3))<<7 \| (bit(x,5)^bit(y,2))<<8 \| (bit(x,5)^bit(y,4))<<9 \| (bit(x,6)^bit(y,3))<<10` |
| macro and square 4x4, 32x32 | `align(W, 32)` | `((y>>5) * (pitch_px/32) + (x>>5)) * 2048 + off` with `off = ((x&3)<<1) \| bit(y,0)<<3 \| bit(y,1)<<4 \| bit(x,2)<<5 \| bit(y,2)<<6 \| (bit(x,3)^bit(y,4))<<7 \| (bit(x,4)^bit(y,3))<<8 \| (bit(x,4)^bit(y,5))<<9 \| (bit(x,5)^bit(y,4))<<10` |

The width multiples come from the hardware granularity table in section 3.1, and the height is rounded up to that table's height multiple for the layout. The closed forms were checked against the generic function of section 4.2 on 40000 random pixels, with even and odd numbers of tiles per row; the macro cases inherit the grade of the block order (section 4.4).

### 4.4 Where the block order comes from

AMD's text says only that "micro-tiles are re-ordered within a macro-tile to improve dram locality" (R5xx p. 13 to 14). Linux, Mesa, libdrm and xf86-video-ati never compute a CPU-side address for a macro-tiled R300 surface (checked: `radeon_surface.c` in libdrm 2.4.134 starts at R600; Mesa 7.11.2's classic driver only has the micro tiler; the kernel and the 2D driver let the surface registers or a blit do the work). The one published statement of the order is the shipped GL driver's software addressing routine (`__R300ComputeTiledAddr` at 0x7da320 of `fglrx_dri64.so`, sha256 `f3342b45...ef2e`) read for [tiled-scanout.md](../../devices/display/tiled-scanout.md), run on thousands of inputs and fitted by the formula above; it was not checked against silicon. Three public facts are consistent with it and do not prove it:

- Macro tiles are in raster order and a row of macro tiles is a contiguous run of 2048-byte tiles. Mesa's colour/depth split clear relies on exactly that: the Z side starts at `ZB_DEPTHOFFSET = base + stride * cbzb_height` rounded down to 2 KiB, where `cbzb_height` is a whole number of macro tile rows, "an even number of macrotiles" for 3 or more rows (`r300_texture_desc.c:181-213`, `r300_texture.c:1296-1304`; software expectation). The formula puts rows `[0, k * tile_h)` below rows `[k * tile_h, ...)`, as that clear needs.
- The swizzle uses bits beyond the tile (`x6`, `y3` in the 32-bit micro-linear row of the table above). Mesa's 2026-02-13 commit `0763fb947a3` pads macro-tiled, stride-addressed 2D textures to an even number of macro tiles in X because odd counts "trigger flaky rendering/readback" (the commit removes the flake and failure entries of the RV410, RV530 and RS740 boards in Mesa's test farm), and its author wrote that nothing in the documentation says why. That is what a bank-style swizzle that mixes in column parity would make fragile, but it does not say which bit. It also shows that **some unit's addressing depends on the number of macro tiles in a row**, which the coordinate-only formula above does not predict (section 9). The commit pads to the next even count (a multiple of two macro-tile widths), only for macro-tiled, stride-addressed (decided per resource from the base width), non-3D resources, with no bind-flag check, so render targets of such a width are padded too. It also deletes the expected-failure lists of three R4xx and R5xx test boards, so the odd count was a hard failure there, not only a flake, in a unit the commit does not name. The X driver's 256-byte pitch alignment for tiled pre-R600 surfaces gives an even count for macro and micro tiling and any count for macro-only. Whether the block order, or only a stride-addressed path, depends on the count is still unknown; the alternatives and the read-back test that tells them apart are in the [inferred rules](r300-inferred-rules.md#2-rule-1-odd-numbers-of-macro-tiles-per-row).
- The AA sub-sample buffer, which "is exactly the same as the one used by the ZB down to a 4x4 pixel granularity", is addressed with an XOR inside the cache line (`cache_word_offset ^ cat(x[2], 2'b00)` for 4 samples, R5xx p. 144), so XOR bank swizzles are real in the Z unit; the formula given there is for the sub-sample format and not for tiled Z.

## 5. Depth

### 5.1 Z16 and Z24S8, tiled and untiled

Z uses the same tile geometry as colour for the same bytes per pixel (section 4.1), with two limits: the only micro forms the Z buffer supports are the 4 by 4 square at 16 bits and the 4 by 2 tile at 32 bits (R5xx p. 9). The micro field 1 at 16 bits (8 by 2) is not a supported Z layout; what hardware does with it is unknown.

| Format | `ZB_FORMAT` | Bytes | Untiled | Micro | Macro (with micro) |
|---|---|---|---|---|---|
| Z16 | 0 | 2 | raster order, 16 pixels per 32-byte line | `DEPTHMICROTILE` = 2, 4x4 block | 32 x 32 pixels |
| Z24S8 | 2 | 4 | raster order, 8 pixels per line | `DEPTHMICROTILE` = 1, 4x2 block | 32 x 16 pixels |

Word format for Z24S8: depth in bits 31:8, stencil in bits 7:0 (R3xx p. 95). Z16: the 16-bit integer depth. The address formula is the colour one with `bpp` = 2 and micro 2, or `bpp` = 4 and micro 1. Same bank swizzle (software expectation: nothing public says it differs, and the split clear writes colour memory through the Z unit with these bits equal).

### 5.2 Hyper-Z

The depth path needs no ZMASK or HiZ memory on an R350.

- `ZB_BW_CNTL` (0x4f1c) bits 0 `HIZ_ENABLE`, 2 `FAST_FILL`, 3 `RD_COMP_ENABLE` and 4 `WR_COMP_ENABLE` make the Z unit use ZMASK and HiZ RAM (R3xx p. 92). Linux refuses a stream that sets any of them unless the process owns Hyper-Z (`r300.c:1111-1123`), and `SC_HYPERZ` bit 0 is silently cleared for a non-owner (`r300.c:1102-1110`). Ownership comes from an ioctl the client must ask for (established).
- Mesa asks only when the chip is an R500-class part or `RADEON_HYPERZ` is set in the environment; both conditions are false for an R350 by default (`r300_blit.c:295-300`, established). The streams Mesa builds on an R350 write `ZB_BW_CNTL` as 0 or 0x20, `SC_HYPERZ` 0x1c, `ZB_ZTOP` 1.
- Bit 5, `ZB_CB_CLEAR`, is **not** refused (the checker only uses it to size the check, `r300.c:1113`), and it is used (section 5.3). Bit 6, `FORCE_COMPRESSED_STENCIL_VALUE`, is a compression feature and unused.
- Compression needs a micro-tiled Z buffer and writes whole micro tiles ("otherwise it locks up", a driver author's note in `r300_blit.c`, software expectation); each ZMASK dword covers sixteen 4x4 tiles. None of this is reached without ownership.

### 5.3 The split colour clear

`ZB_BW_CNTL.ZB_CB_CLEAR` (bit 5, R3xx p. 92; R5xx p. 279): "Part of the region is cleared by the color buffer and part will be cleared by the Z buffer. Since the Z buffer does not have any write masks in the cache, full micro-tiles need to be written. If a partial micro-tile is touched, then the un-touched part will be unknowns. The cache will operate in write-allocate mode ... The color value is supplied through the `ZB_DEPTHCLEARVALUE` register." The Z unit's cache then does line-granular writes of 32 bytes and no read-modify-write. Mesa's use (`r300_blit.c:368-379`, `r300_emit.c:472-486`, `r300_texture.c:1280-1311`; software expectation):

- Allowed for one colour buffer, colour-only clear, 16 or 32 bits per pixel, macro tiled (`r300_texture_desc.c:296-317`: the midpoint must be 2 KiB aligned).
- `ZB_FORMAT` = 2 (Z24S8) for a 32-bit buffer, 0 (Z16) for a 16-bit one; `ZB_DEPTHPITCH = COLORPITCH & 0x1ffffc` (tile and endian bits copied, pitch bit 1 dropped); `ZB_DEPTHOFFSET = (COLOROFFSET + stride * cbzb_height) & ~2047` with `cbzb_height = align((height + 1) / 2, tile_height)`; `ZB_DEPTHCLEARVALUE` the packed colour (32-bit: the little-endian dword; 16-bit: the word in both halves).
- The clear draw covers the rectangle `width = align(width, 64)` by `cbzb_height`. The colour buffer writes it at `COLOROFFSET`, the Z unit writes the same rectangle at `ZB_DEPTHOFFSET`, so the pair covers the first `2 * cbzb_height` rows.
- A partly covered micro block: AMD's text above says the untouched part "will be unknowns", so what a Z-unit clear leaves in the rest of a touched micro block is **undefined** (established). Writing exactly the rectangle and writing whole blocks are both allowed outcomes, and Mesa never clears a partial block. Unknown: whether the hardware fills the rest of each touched block with the clear value or leaves it unchanged; a corner-clear read-back on a real card, or an AMD text on the Z-cache write path, would settle it. See [inferred rules](r300-inferred-rules.md#4-rule-3-whole-micro-blocks-or-exact-rectangle-in-the-z-unit-clear).

## 6. Textures

### 6.1 Does the sampler use the colour layout?

Yes for the same tile bits and pixel size: Mesa renders into a texture and samples it again with the same `macrotile` and `microtile` values for `COLORPITCH` and `TX_OFFSET` (`r300_texture.c:1040-1043, 1066-1071`), and the readback blit of a tiled render target uses `TX_OFFSET` = 0x0c with the same buffer. Software expectation. The sampler's tile fields and the colour buffer's are the same widths (macro 1 bit, micro 2 bits, 0 to 2) and the texture reference describes the same 32-byte and 2 KiB blocks (R5xx p. 13 to 15).

### 6.2 Macro switch and mip levels

R5xx p. 15: "If macro-tiled, once image size drops below size of macro-tile, the hardware switches to macro-linear to minimize memory use", for mip pyramids, cube maps (p. 15 to 16) and 3D textures (p. 16). The threshold differs between chips:

| Chip | Rule (the image is macro tiled when) | Source | Rating |
|---|---|---|---|
| R300 | width and height each **greater than** the macro tile size | Mesa `r300_texture_macro_switch` (`>`); the same rule is what R5xx p. 222 gives for `MACRO_SWITCH` = 1 ("switch from macro-tiled to macro-linear when width <= 8 micro-tiles"), which agrees but does not show that an R300 behaves that way | software expectation |
| R350 and later | each **at least** the macro tile size (width of 8 micro blocks or more) | Mesa `rv350_mode = family >= CHIP_R350` (`r300_texture_desc.c:96-101, 225, 479`); Mesa commit `311ab3d468e`, 2010-09-25: "MACRO_SWITCH on R350 appears to use the RV350 mode by default"; R5xx p. 222: `MACRO_SWITCH` = 0 is "RV350 mode ... switch to macro-linear when image width is < 8 micro-tiles" | software expectation |
| R350 in xf86-video-ati | strictly **greater** (`rv350_mode` only from `CHIP_FAMILY_RV350`, `radeon_bo_helper.c:73-94`) | `RADEONMacroSwitch` | conflicts with the Mesa row; the 2D driver errs on the side of linear, and Mesa's 2010 note is specific to the R350. Use `>=` for R350. Unknown: whether the R350 uses `>` or `>=` on height; the cheapest test in the inferred rules settles it on a real card |

The AMD text states the switch in terms of **width** only; Mesa and the 2D driver test width and height. A level that is wide enough and too short stays macro tiled by the AMD wording and goes macro linear by Mesa's and the X driver's (both test the height; the first public use of the height test fixed a failure on real parts, and the X driver's copy is probably derived from Mesa's, [inferred rules](r300-inferred-rules.md#3-rule-2-the-samplers-macro-switch)). Mesa always sets `TX_OFFSET.MACRO_TILE` from the base level, so for the base level the two agree (a short base level is not macro tiled at all); for a level below the base the difference shows only for non-square mip chains where the width is still at least a macro tile and the height is below one (for example a 128 by 32 ARGB8888 texture: level 2 is 32 by 8). Software expectation: test both (both public drivers); AMD's wording differs, and no silicon check exists.

### 6.3 Placement of mip levels (the rule Mesa builds)

The sampler computes level addresses itself from `TX_OFFSET`, the base size and `TX_FORMAT0`, so an implementation must build the same offsets. Mesa's code (`r300_setup_miptree`, `r300_texture_get_stride`, `r300_texture_get_nblocksy`; software expectation) is:

```
offset = 0
for level in 0 .. last_level:
    w = max(1, W >> level) ; h = max(1, H >> level)
    macro_l = macro_base and macro_switch(w, h)           # section 6.2, with the micro form
    (tw, th) = tile size in pixels for (bpp, micro, macro_l) # the table in 3.1: micro block size, or macro tile size
    stride_px = align(w, tw)
    if pitch_addressed and macro_l and target is 2D:       # TXPITCH_EN, NPOT
        stride_px = align(w, 2 * tw)                       # even number of macro tiles in X
    rows = (mipmapped or target is 3D/cube) ? next_pow2(h) : h
    rows = align(rows, th)
    layers = 6 if cube else max(1, D >> level) if 3D else 1
    level_offset[level] = offset
    offset += stride_px * bpp * rows * layers                # the next level follows directly, largest first
```

Cube faces of one level follow each other; levels follow from largest to smallest (R5xx p. 15 to 16). `align(rows, th)` for the base level of a macro-tiled 2D texture of three or more macro tile rows is rounded to an even number of tile rows so that the split clear works (`r300_texture_desc.c:181-213`); that only adds padding rows at the end. When `macro_l` is false the level uses the micro block size as `(tw, th)` and the macro-linear address of section 4.2.

## 7. Scan-out

| Item | What the chip needs | Source | Rating |
|---|---|---|---|
| `CRTC_OFFSET` (0x224) | surface base, relative to `DISPLAY_BASE_ADDR`; for macro tiling the low 11 bits are cleared, and always the low 3 | `radeon_legacy_crtc.c:490-492, 521` (`base &= ~0x7ff` when macro tiled, `base &= ~7` always; the buffer is pinned below 128 MiB, `1 << 27`) | software expectation |
| `CRTC_PITCH` (0x22c) | pitch in units of 8 pixels in both halves (`crtc_pitch \| crtc_pitch << 16`) | `radeon_legacy_crtc.c:468-470` | software expectation |
| `CRTC_OFFSET_CNTL` (0x228) | untiled: bit 28 (`GUI_TRIG_OFFSET_LEFT_EN`) only. Macro tiled on R300: `X_Y_MODE_EN` (bit 9) + `MICRO_TILE_BUFFER_DIS` (bits 11:10 = 3) + `MACRO_TILE_EN` (bit 15) = 0x8e00, plus bit 28 | `radeon_legacy_crtc.c:473-487` | software expectation |
| `CRTC_TILE_X0_Y0` (0x350) | `x \| y << 16`, the origin of the shown window in the surface | `radeon_legacy_crtc.c:490-491` | software expectation |
| Micro tiling | refused by Linux: "trying to scanout microtiled buffer" is logged and the bit is never set (`MICRO_TILE_EN` stays 0) | `radeon_legacy_crtc.c:456-457` | established |
| Address of a tiled pixel | the formula of section 4.2 with micro linear, `bpp` = 4, `pitch_px = CRTC_PITCH * 8` | [tiled-scanout.md](../../devices/display/tiled-scanout.md) | software expectation; whether the display reads the same order as the 3D pipe is inferred there |

**What Linux at `eb5ca12536d3` sets for the fbdev buffer: untiled.** `radeon_fbdev_create_pinned_object` has `bool fb_tiled = false; /* useful for testing */` (`radeon_fbdev.c:63`), so no tiling flags are set, the buffer is a plain raster with `pitch = align(width, 16 pixels at 32 bits) * 4` (`radeon_align_pitch`, `radeon_gem.c:811-835`: pre-AVIVO, untiled: pitch mask 127, 31, 15 pixels for 1, 2, 3 or 4 bytes per pixel, so 16 pixels at 32 bits and 32 at 16 bits), pinned in VRAM, and `CRTC_OFFSET_CNTL` is written with bit 28 only. Mesa's GBM scan-out buffer, in contrast, is allocated micro-linear and macro-tiled when it is large enough (`r300_texture_desc.c:520-522` with `PIPE_BIND_SCANOUT`; alignment `max(table, 256 / bytes per pixel)`), and Linux would then program the 0x8e00 case on the CRTC (inferred from reading both; no run of that path is on record). A model that reads the CRTC must therefore handle plain raster (fbdev, dumb buffers) and macro-tiled micro-linear (Mesa scan-out); micro tiling never reaches it from Linux.

## 8. Pipes and banks

- **Pipe count does not enter any address.** `GB_TILE_CONFIG` (0x4018) `PIPE_COUNT` (bits 3:1: 0 for one pipe, 3 for two, 6 for three, 7 for four, R3xx p. 30 and R5xx p. 136), `TILE_SIZE` (bits 5:4, 1 = 16 by 16 pixels, "not supported by zb/cb" for 8 and 32 on R3xx) and `ENABLE` (bit 0, "otherwise all tiles receive all polygons") distribute screen **raster tiles** between the quad pipes. Linux writes `ENABLE | TILE_SIZE_16 | (3 << 1)` for an R350; the same function names the constants for three pipes (6) and four (7), which the R420 code uses (`r300.c:376-392`). The memory layout of colour, Z and texture takes no pipe-count input in Mesa (`r300_get_pixel_alignment` has no pipe argument), in Linux, or in the 2D driver; buffers are shared between a one-pipe RV350, a two-pipe R350 and a four-pipe R420 with the same sizes. Software expectation, inferred for silicon.
- **On an R420 the same holds for single-sample surfaces; 4x multisample colour buffers have their own order.** The AMD R5xx guide (section 10.4.8) says the R420 introduced a new 4x antialiasing layout; [the R420 delta](r420-delta.md), section 4, has the statement and the Mesa tables that do depend on four pipes.
- **Pipe count does change the Hyper-Z RAM layouts** (ZMASK, HiZ, CMASK, the AA sub-sample buffer: `r300_texture_desc.c:326-470`), not reached by the depth path of section 5.
- **Bank interleave** is the block-order swizzle of section 4.4: one fixed function of the surface coordinates, 2 KiB macro tiles, no per-chip variant in any public source. R350 and R420 use the same formula (**inferred**: one routine serves all, no source distinguishes them). Super tiling (`SUPER_SIZE`, `SUPER_X`, `SUPER_Y`) is a multi-chip option and does not enter addresses.

## 9. Unknowns, and the readback check that settles them

| Unknown | Why it matters | Routes tried |
|---|---|---|
| The block order inside a macro tile (`blk` in section 4.2), for any pixel size | every tiled macro address | AMD R3xx, R5xx and M56 references (state no formula); libdrm 2.4.134, Mesa 26.2.4 and 7.11.2, xf86-video-ati, Linux `eb5ca12536d3` (none computes it); the formula of section 4.2 stands on one source |
| Whether the block order depends on the column and row **coordinates** (as the formula) or on the **tile count** per row (an odd count is the only case where the two differ) | Mesa's even-tile rule suggests a dependence | Mesa commit message states no cause |
| Macro switch of a level that is wide enough and too short | non-square mip chains | AMD text (width only) against Mesa and the X driver (both); test in [inferred rules](r300-inferred-rules.md) |
| 8x2 micro at 16-bit Z; micro tiling at 64 bits on a colour target | corner cases | R5xx p. 9 against Mesa |
| What a 3-bit swizzle select 6 or 7 reads (vertex program) and others in section 10 | stream rules | section 10 |

A model can check itself against the formula with a known-pattern test that needs no knowledge of the swizzle: fill a buffer from the CPU with each dword equal to its own index; bind it as a 32-bit texture with `TX_OFFSET` tile bits set (for each of macro, micro and both) and draw it 1:1 with nearest filtering into a linear colour buffer; the colour at `(x, y)` is the dword index of the texel's address, so reading the colour buffer back as a table of addresses gives `addr(x, y)` directly, for a 4-, 5- (odd) and 8-macro-tile-wide texture and both a square and a tall one. The same pattern drawn from a linear texture into a tiled colour buffer, then read raw by the CPU (no surface register), checks the write side; a 16-bit depth gradient (depth step 15 least significant bits per pixel) read raw checks Z. Both sides agreeing on the order shows the units share a layout; whether that order is the one in section 4.2 on real silicon is the point no public source settles. A model's run of the check is model behaviour, not hardware evidence.

## 10. Stream rules the first Mesa draws depend on

These are the items, apart from tiling, that stopped the first Mesa draws when a software model of the R350 was driven with Mesa. They are checked here against Mesa and the AMD references, and they sit on this page because the same runs found them.

| Item | What the references and Mesa say | Rating |
|---|---|---|
| Vertex program source swizzle selects 6 and 7 | AMD defines selects 0 to 5 only: X, Y, Z, W, 0.0, 1.0 (R5xx p. 97). Mesa's compiler uses 6 (half) and 7 (unused) in its own encoding and writes them into the hardware field unchanged (`r3xx_vertprog.c:102-106`: "a NOP as the Mesa RC_SWIZZLE_* are all identical to VSF_IN_COMPONENT_*"); its dump prints both as `U` (`r3xx_vertprog_dump.c`). It sets 7 for a source lane the instruction does not use (`radeon_dataflow_deadcode.c:319`, `radeon_dataflow_swizzles.c:68`), which are exactly the lanes the destination write mask drops in the words Mesa emits for a 2-component varying and for `gl_PointSize` (source swizzle `X Y 7 7` with mask `xy`; `X 7 7 7` with mask `x`). A unit must accept 6 and 7 without fault for such lanes; what a lane that is read yields is unknown (a model can read 0.0) | software expectation for accepting; unknown for the value |
| Fragment ALU alpha operand selects 0 to 8 | The alpha half's `SEL_A`, `SEL_B` and `SEL_C` 0 to 8 name `src0.r`, `src0.g`, `src0.b`, `src1.r` ... `src2.b`, and 9 to 11 `srcN.a`, 12 to 15 `srcp` (R3xx p. 59 to 60). "If the alpha unit swizzles in an RGB component, it will always come from rgb_addr*" (R5xx p. 107, the same operand scheme): those selects read the registers addressed by `US_ALU_RGB_ADDR`, not `US_ALU_ALPHA_ADDR`. Alpha selects 9 to 11 read the alpha addresses | established (R3xx field table; R5xx text for the source of the components) |
| `TEXKILL` | "Kill pixel if any component is < 0" (R3xx p. 68 to 69; R5xx p. 252). The kill tests the sign: a comment in Mesa's compiler says the kill triggers on `-0` (`radeon_dataflow_swizzles.c:51-58`), which is why it builds the source with an `ADD` of 0 instead of a `MOV`. How many components are tested (three or four) is not stated; the tests Mesa builds replicate one component across all four. The alpha component of a `discard` source comes from the alpha half of an ALU instruction, so the alpha-select rule above feeds it | established for "any component < 0"; unknown for the lane count |
| `LAST_VEC` against `3D_LOAD_VBPNTR` array count | Mesa emits **one array per vertex element** (`r300_emit_vertex_arrays`: `vertex_array_count` = elements, array *i* has the size of element *i*) and sets `LAST_VEC` **once**, on the final element (`r300_state.c:2139`, `r300_state_derived.c:172`; `R300_LAST_VEC` is bit 13 or 29 of `VAP_PROG_STREAM_CNTL_n`). So an element count that equals the array count and a single end-of-vertex mark is the stream Mesa relies on for every buffer-object draw. AMD calls it "the last vector of the current vertex stream" and describes a stream as possibly holding several elements (R5xx p. 67, 260). Linux checks array sizes only, never `LAST_VEC` (`r100.c:1335-1397`). Whether hardware advances arrays by `VTX_AOS` size or by elements is not stated | software expectation (Mesa) for the rule; unknown for interleaved arrays |
| A 1024 by 768 point clear leaving four rows | `GA_POINT_SIZE` 0x18001200 is a half width of 0x1800 and a half height of 0x1200 sub-pixel units (1/12), i.e. 512 and 384 pixels, so a point at (512, 384) covers rows 0 to 767 (R5xx p. 183, units from `GB_TILE_CONFIG.SUBPIXEL`). The rows left unwritten are four rows of 1024 pixels = 4096 pixels = exactly one 64 by 64 buffer at pitch 64. In that stream the clear is drawn with `ZB_CNTL` = 6 (depth test and write on) into a micro-tiled depth buffer (`ZB_DEPTHPITCH = 0x00040400`), the one combination a unit that cannot yet read micro-tiled depth would refuse, and the next draw has `ZB_CNTL` = 0. Inferred: the clear never ran and the four rows are older contents of the same memory | inferred; settled by running the stream again after depth tiling. The point rules (size units, coverage, the readback blit) are in [points](r300-points.md) |

## 11. What a model needs from this page

1. One address function `tiled_addr(x, y, bpp, pitch_px, macro, micro)` (section 4.2), used by the colour buffer, the Z buffer, the sampler and the display, with the unit-specific limits of section 4.1.
2. Colour: bits 16, 18:17, 20:19 of `RB3D_COLORPITCH`; Z: the same in `ZB_DEPTHPITCH`; texture: `TX_OFFSET` bits 4:2 with the per-level macro switch of section 6.2 and the level placement of section 6.3.
3. Z micro tiling is mandatory in practice (Mesa never sends linear depth); do it before anything else.
4. `ZB_BW_CNTL.ZB_CB_CLEAR`, because Mesa's default colour clear on a macro-tiled buffer uses it. Its writes cover whole micro blocks in the cache; what a partly covered block keeps is undefined, so an exact-rectangle write is allowed.
5. Leave Hyper-Z unimplemented; keep the control bits 0 to 4 of `ZB_BW_CNTL` explicit as unsupported.
