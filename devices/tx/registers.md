<!-- generated from devices/tx/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 d97ee7197234a59095e5c2d30aa8a79535ae7bea6ded9669c05560cdb99bceba -->

# texture unit registers of the R300 and R350 3D engine

Layout of the block from AMD's public register reference; the chip is documented as the R3xx family, which includes the R300 and R350. Registers already defined in the display or pipes unit are not repeated.

Unit `tx`, macro prefix `R300_TX`.
Default source: AMD Radeon R3xx 3D Register Reference, revision 1.0.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `invaltags` | 0x4100 | rw | 32 |  |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 56 |
| `enable` | 0x4104 | rw | 32 |  |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |
| `tx_perf` | 0x4108 | rw | 32 |  |  | unknown | inferred | AMD Radeon R5xx Acceleration, revision 1.5, 10.3.2.3 (the name and the global-register stall rule) |
| `filter0` | 0x4400 | rw | 32 | 16 |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 50 |
| `filter1` | 0x4440 | rw | 32 | 16 |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 51 |
| `format0` | 0x4480 | rw | 32 | 16 |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |
| `format1` | 0x44c0 | rw | 32 | 16 |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |
| `format2` | 0x4500 | rw | 32 | 16 |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 56 |
| `offset` | 0x4540 | rw | 32 | 16 |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 56 |
| `chroma_key` | 0x4580 | rw | 32 | 16 |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |
| `border_color` | 0x45c0 | rw | 32 | 16 |  | unknown | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |

### Register `invaltags`

### Register `enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `tex_15_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 14 | `tex_14_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 13 | `tex_13_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 12 | `tex_12_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 11 | `tex_11_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 10 | `tex_10_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 9 | `tex_9_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 8 | `tex_8_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 7 | `tex_7_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 6 | `tex_6_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 5 | `tex_5_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 4 | `tex_4_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 3 | `tex_3_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 2 | `tex_2_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 1 | `tex_1_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |
| 0 | `tex_0_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |

### Register `tx_perf`

The R3xx guide has no entry. A shipped diagnostic tool writes this offset with four 5-bit performance counter event selects; the tx page lists the events.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:15 | `perf3_sel` | inferred |  | IRIX olsg, routine at 0x100cc65c |  |
| 14:10 | `perf2_sel` | inferred |  | IRIX olsg, routine at 0x100cc65c |  |
| 9:5 | `perf1_sel` | inferred |  | IRIX olsg, routine at 0x100cc65c |  |
| 4:0 | `perf0_sel` | inferred |  | IRIX olsg, routine at 0x100cc65c |  |

### Register `filter0`

Array of 16 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `id` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 50 |  |
| 20:17 | `max_mip_level` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 50 |  |
| 16:15 | `vol_filter` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 50 |  |
| 14:13 | `mip_filter` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 50 |  |
| 12:11 | `min_filter` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 50 |  |
| 10:9 | `mag_filter` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 50 |  |
| 8:6 | `clamp_r` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 50 |  |
| 5:3 | `clamp_t` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 50 |  |
| 2:0 | `clamp_s` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 50 |  |

### Register `filter1`

Array of 16 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 14 | `mc_coord_truncate` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 51 |  |
| 12:3 | `lod_bias` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 51 |  |
| 2 | `mc_round` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 51 |  |
| 1:0 | `chroma_key_mode` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 51 |  |

### Register `format0`

Array of 16 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `txpitch_en` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 30 | `projected` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 29:26 | `num_levels` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 25:22 | `txdepth` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 21:11 | `txheight` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 10:0 | `txwidth` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |

### Register `format1`

The R3xx guide lists format values 15 to 17 as reserved; Linux and Mesa use them for DXT1, DXT3 and DXT5 (inferred). Value 31 is the two-channel ATI2N format on the R420 (R5xx guide p. 224; Linux accepts it from the R420 up). Components are numbered from the least significant bits. The component selects choose a component, 0 or 1 for each channel of the shader input. software/linux-sn2/r300-formats.md has the byte size, the lane order and the expansion of every value.

Array of 16 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:27 | `cache` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 26:25 | `tex_coord_type` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 24 | `swap_yuv` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 23:22 | `yuv_to_rgb` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 21 | `gamma` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 20:18 | `sel_blue` | established | comp0=0, comp1=1, comp2=2, comp3=3, zero=4, one=5 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 17:15 | `sel_green` | established | comp0=0, comp1=1, comp2=2, comp3=3, zero=4, one=5 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 14:12 | `sel_red` | established | comp0=0, comp1=1, comp2=2, comp3=3, zero=4, one=5 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 11:9 | `sel_alpha` | established | comp0=0, comp1=1, comp2=2, comp3=3, zero=4, one=5 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 8 | `signed_comp3` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 7 | `signed_comp2` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 6 | `signed_comp1` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 5 | `signed_comp0` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |
| 4:0 | `txformat` | established | fmt_8=0, fmt_16=1, fmt_4_4=2, fmt_8_8=3, fmt_16_16=4, fmt_3_3_2=5, fmt_5_6_5=6, fmt_6_5_5=7, fmt_11_11_10=8, fmt_10_11_11=9, fmt_4_4_4_4=10, fmt_1_5_5_5=11, fmt_8_8_8_8=12, fmt_2_10_10_10=13, fmt_16_16_16_16=14, dxt1=15, dxt3=16, dxt5=17, fmt_y8=18, fmt_avyu444=19, fmt_vyuy422=20, fmt_yvyu422=21, fmt_16_mpeg=22, fmt_16_16_mpeg=23, fmt_16f=24, fmt_16f_16f=25, fmt_16f_16f_16f_16f=26, fmt_32f=27, fmt_32f_32f=28, fmt_32f_32f_32f_32f=29, fmt_w24_fp=30, ati2n=31 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 52 |  |

### Register `format2`

Bits 14 to 17 are in the R5xx guide (p. 227) and not in the R3xx guide; the R300, R350 and R420 define only the pitch.

Array of 16 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 17 | `pow2fix2flt` | inferred |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 56 |  |
| 16 | `txheight_11` | inferred |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 56 |  |
| 15 | `txwidth_11` | inferred |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 56 |  |
| 14 | `txformat_msb` | inferred |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 56 |  |
| 13:0 | `txpitch` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 56 |  |

### Register `offset`

Array of 16 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:5 | `txoffset` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 56 |  |
| 4:3 | `micro_tile` | established | linear=0, tiled=1, tiled_square=2 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 56 |  |
| 2 | `macro_tile` | established | linear=0, tiled=1 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 56 |  |
| 1:0 | `endian_swap` | established | no_swap=0, swap_16=1, swap_32=2, half_dword_swap=3 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 56 |  |

### Register `chroma_key`

Array of 16 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `chroma_key` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |

### Register `border_color`

Array of 16 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `border_color` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 48 |  |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `offset` | 0xc | vector | txoffset=0, macro_tile=1, micro_tile=1, endian_swap=0 |
