<!-- generated from devices/rb3d/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 b5cdba773054e9362c60e9b0141eb7ba26e2f0e5129d22c4892fd4b020bd8590 -->

# colour buffer registers of the R300 and R350 3D engine

Layout of the block from AMD's public register reference; the chip is documented as the R3xx family, which includes the R300 and R350. Registers already defined in the display or pipes unit are not repeated.

Unit `rb3d`, macro prefix `R300_RB3D`.
Default source: AMD Radeon R3xx 3D Register Reference, revision 1.0.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `cctl` | 0x4e00 | rw | 32 |  |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 12 |
| `blendcntl` | 0x4e04 | rw | 32 |  |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, pp. 8 to 11 |
| `ablendcntl` | 0x4e08 | rw | 32 |  |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 5 |
| `color_channel_mask` | 0x4e0c | rw | 32 |  |  | 0xf (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 14 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 14 |
| `constant_color` | 0x4e10 | rw | 32 |  |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 |
| `color_clear_value` | 0x4e14 | rw | 32 |  |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 |
| `ropcntl` | 0x4e18 | rw | 32 |  |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 16 |
| `clrcmp_flipe` | 0x4e1c | rw | 32 |  |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 13 |
| `clrcmp_clr` | 0x4e20 | rw | 32 |  |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 12 |
| `clrcmp_msk` | 0x4e24 | rw | 32 |  |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 13 |
| `coloroffset` | 0x4e28 | rw | 32 | 4 |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 13 |
| `colorpitch` | 0x4e38 | rw | 32 | 4 |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, pp. 13 to 14 |
| `dstcache_ctlstat` | 0x4e4c | rw | 32 |  |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 |
| `dither_ctl` | 0x4e50 | rw | 32 |  |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 |
| `cmask_offset` | 0x4e54 | rw | 32 | 4 |  | unknown | inferred | Mesa 20.3.5 r300 driver, r300_reg.h, R300_RB3D_CMASK_OFFSET0 to 3 |
| `cmask_pitch` | 0x4e64 | rw | 32 | 4 |  | unknown | inferred | Mesa 20.3.5 r300 driver, r300_reg.h, R300_RB3D_CMASK_PITCH0 to 3 |
| `cmask_wrindex` | 0x4e74 | rw | 32 |  |  | unknown | inferred | Mesa 20.3.5 r300 driver, r300_reg.h, R300_RB3D_CMASK_WRINDEX |
| `cmask_dword` | 0x4e78 | rw | 32 |  |  | unknown | inferred | Mesa 20.3.5 r300 driver, r300_reg.h, R300_RB3D_CMASK_DWORD |
| `cmask_rdindex` | 0x4e7c | rw | 32 |  |  | unknown | inferred | Mesa 20.3.5 r300 driver, r300_reg.h, R300_RB3D_CMASK_RDINDEX |
| `aaresolve_offset` | 0x4e80 | rw | 32 |  |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 5 |
| `aaresolve_pitch` | 0x4e84 | rw | 32 |  |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 5 |
| `aaresolve_ctl` | 0x4e88 | rw | 32 |  |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 5 |
| `discard_src_pixel_lte_threshold` | 0x4ea0 | rw | 32 |  |  | unknown | inferred | AMD Radeon R5xx Acceleration, revision 1.5, p. 164; Mesa 26.2.4 r300 driver, r300_context_init |
| `discard_src_pixel_gte_threshold` | 0x4ea4 | rw | 32 |  |  | unknown | inferred | AMD Radeon R5xx Acceleration, revision 1.5, p. 163; Mesa 26.2.4 r300 driver, r300_context_init |

### Register `cctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `reserved` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 12 |  |
| 9 | `aa_compression_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 12 |  |
| 7 | `clrcmp_flipe_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 12 |  |
| 6:5 | `num_multiwrites` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 12 |  |

### Register `blendcntl`

AMD gives defaults per field: read_enable 1, alpha_blend_enable, separate_alpha_enable and discard_src_pixels 0, and none for comb_fcn, srcblend and destblend. With three fields undefined there is no whole-register reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:24 | `destblend` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, pp. 8 to 11 |  |
| 21:16 | `srcblend` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, pp. 8 to 11 |  |
| 14:12 | `comb_fcn` | established | add_clamp=0, add=1, sub_dst_from_src_clamp=2, sub_dst_from_src=3, min=4, max=5, sub_src_from_dst_clamp=6, sub_src_from_dst=7 | AMD Radeon R3xx 3D Register Reference, revision 1.0, pp. 8 to 11 | Min and max force both blend factors to one (R3xx, RB3D_BLENDCNTL description). |
| 5:3 | `discard_src_pixels` | established | off=0, alpha_zero=1, color_zero=2, alpha_color_zero=3, alpha_one=4, color_one=5, alpha_color_one=6, reserved=7 | AMD Radeon R3xx 3D Register Reference, revision 1.0, pp. 8 to 11 | The tests are equalities with 0 and with 1 (full scale) on the source value (R3xx p. 9). Value 7 is reserved; what the chip does with it is unknown. |
| 2 | `read_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, pp. 8 to 11 |  |
| 1 | `separate_alpha_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, pp. 8 to 11 |  |
| 0 | `alpha_blend_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, pp. 8 to 11 |  |

### Register `ablendcntl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:24 | `destblend` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 5 |  |
| 21:16 | `srcblend` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 5 |  |
| 14:12 | `comb_fcn` | established | add_clamp=0, add=1, sub_dst_from_src_clamp=2, sub_dst_from_src=3, min=4, max=5, sub_src_from_dst_clamp=6, sub_src_from_dst=7 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 5 | Min and max force both blend factors to one (R3xx, RB3D_BLENDCNTL description). |

### Register `color_channel_mask`

The guide names the bits blue, green, red and alpha. Mesa's own comment says the swizzle of the mask was found by trial and error: for a stored lane order of C0 to C3 the bit follows the lane, so bit k gates the lane that US_OUT_FMT C(k)_SEL feeds (inferred; software/linux-sn2/r300-formats.md section 4).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `alpha_mask` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 14 |  |
| 2 | `red_mask` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 14 |  |
| 1 | `green_mask` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 14 |  |
| 0 | `blue_mask` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 14 |  |

### Register `constant_color`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `alpha` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 |  |
| 23:16 | `red` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 |  |
| 15:8 | `green` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 |  |
| 7:0 | `blue` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 |  |

### Register `color_clear_value`

### Register `ropcntl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:8 | `rop` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 16 |  |
| 2 | `rop_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 16 |  |

### Register `clrcmp_flipe`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `clrcmp_flipe` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 13 |  |

### Register `clrcmp_clr`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `clrcmp_clr` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 12 |  |

### Register `clrcmp_msk`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `clrcmp_msk` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 13 |  |

### Register `coloroffset`

Array of 4 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:5 | `coloroffset` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 13 |  |

### Register `colorpitch`

AMD defaults: colorformat 6, and none for colorpitch, colortile, colormicrotile and colorendian, so there is no whole-register reset value. The pitch field counts 2-pixel units, so the register value with the other fields clear is the pitch in pixels (bit 0 clear). The tile and endian fields apply to every pixel of the buffer; see software/linux-sn2/r300-tiling.md for the layouts. The format values 0, 1, 2, 5, 8 and 14 are reserved in the R3xx guide (p. 14); the R5xx guide defines 0, 1, 2, 5 and 14 (pp. 166 to 167) and leaves 8 reserved. Linux refuses 5 below the RV515 and Mesa renders 2101010 only on R5xx, so the R300, R350 and R420 define none of them, and those five entries are graded inferred. software/linux-sn2/r300-formats.md has the stored lane order of every format.

Array of 4 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24:21 | `colorformat` | established | argb10101010=0, uv1010=1, ci8=2, argb1555=3, rgb565=4, argb2101010=5, argb8888=6, argb32323232=7, i8=9, argb16161616=10, yuv422_vyuy=11, yuv422_yvyu=12, uv88=13, i10=14, argb4444=15 | AMD Radeon R3xx 3D Register Reference, revision 1.0, pp. 13 to 14 | Values 0, 1, 2, 5 and 14 are named by the R5xx guide only (pp. 166 to 167: ARGB10101010, UV1010, CI8 for 2D only, ARGB2101010, I10) and are reserved in the R3xx guide (p. 14), so they do not apply to the R300 and R350. Value 8 is reserved in both. What the chip does with a reserved value is unknown. |
| 20:19 | `colorendian` | established | no_swap=0, word_swap=1, dword_swap=2, half_dword_swap=3 | AMD Radeon R3xx 3D Register Reference, revision 1.0, pp. 13 to 14 |  |
| 18:17 | `colormicrotile` | established | linear=0, tiled=1, tiled_square=2, reserved=3 | AMD Radeon R3xx 3D Register Reference, revision 1.0, pp. 13 to 14 | Value 2 (square micro tiling) is available only with 16-bit pixels (R3xx p. 13; R5xx p. 166). Value 3 is reserved; what the chip does with it is unknown. |
| 16 | `colortile` | established | linear=0, macrotiled=1 | AMD Radeon R3xx 3D Register Reference, revision 1.0, pp. 13 to 14 |  |
| 13:1 | `colorpitch` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, pp. 13 to 14 |  |

### Register `dstcache_ctlstat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `dc_finish` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 |  |
| 3:2 | `dc_free` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 |  |
| 1:0 | `dc_flush` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 |  |

### Register `dither_ctl`

The guide names the three modes and gives no arithmetic or table. Mesa writes 0 (truncate) on every draw. FG_ALPHA_FUNC bit 20 is a second, separate dither enable.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:2 | `alpha_dither_mode` | established | truncate=0, round=1, lut=2 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 |  |
| 1:0 | `dither_mode` | established | truncate=0, round=1, lut=2 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 15 |  |

### Register `cmask_offset`

Array of 4 registers, stride 4.

### Register `cmask_pitch`

Array of 4 registers, stride 4.

### Register `cmask_wrindex`

### Register `cmask_dword`

### Register `cmask_rdindex`

### Register `aaresolve_offset`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:5 | `aaresolve_offset` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 5 |  |

### Register `aaresolve_pitch`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:1 | `aaresolve_pitch` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 5 |  |

### Register `aaresolve_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `aaresolve_gamma` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 5 |  |
| 0 | `aaresolve_mode` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 5 |  |

### Register `discard_src_pixel_lte_threshold`

Threshold for the source-pixel discard of RB3D_CBLEND bits 5:3 when the mode is 'less than or equal' (values 1 to 3). Mesa writes 0x01010101 on every RV350-or-later chip, which includes the R420; the R300 and R350 have no such register in any source read, so no reset is recorded (the R5xx guide's default is 0 in every byte, for the R5xx only).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `alpha` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 164; Mesa 26.2.4 r300 driver, r300_context_init |  |
| 23:16 | `red` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 164; Mesa 26.2.4 r300 driver, r300_context_init |  |
| 15:8 | `green` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 164; Mesa 26.2.4 r300 driver, r300_context_init |  |
| 7:0 | `blue` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 164; Mesa 26.2.4 r300 driver, r300_context_init |  |

### Register `discard_src_pixel_gte_threshold`

Threshold for the source-pixel discard when the mode is 'greater than or equal' (values 4 to 6). Mesa writes 0xfefefefe on every RV350-or-later chip. No reset is recorded: the R300 and R350 have no such register in any source read (the R5xx guide's default is 0xff in every byte, for the R5xx only).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `alpha` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 163; Mesa 26.2.4 r300 driver, r300_context_init |  |
| 23:16 | `red` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 163; Mesa 26.2.4 r300 driver, r300_context_init |  |
| 15:8 | `green` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 163; Mesa 26.2.4 r300 driver, r300_context_init |  |
| 7:0 | `blue` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 163; Mesa 26.2.4 r300 driver, r300_context_init |  |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `colorpitch` | 0xc00040 | vector | colorpitch=32, colortile=0, colormicrotile=0, colorendian=0, colorformat=6 |
| `colorpitch` | 0xc30040 | vector | colorpitch=32, colortile=1, colormicrotile=1, colorendian=0, colorformat=6 |
