<!-- generated from devices/us/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 41dd6eedf8e038f881f77a65c05d640211ea96c0423a85214bde3e32b5987af2 -->

# fragment shader (unified shader) registers of the R300 and R350 3D engine

Layout of the block from AMD's public register reference; the chip is documented as the R3xx family, which includes the R300 and R350. Registers already defined in the display or pipes unit are not repeated.

Unit `us`, macro prefix `R300_US`.
Default source: AMD Radeon R3xx 3D Register Reference, revision 1.0.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `config` | 0x4600 | rw | 32 |  |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |
| `pixsize` | 0x4604 | rw | 32 |  |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 68 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 68 |
| `code_offset` | 0x4608 | rw | 32 |  |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |
| `code_addr` | 0x4610 | rw | 32 | 4 |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |
| `tex_inst` | 0x4620 | rw | 32 | 32 |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 68 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 68 |
| `out_fmt` | 0x46a4 | rw | 32 | 4 |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 67 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 67 |
| `w_fmt` | 0x46b4 | rw | 32 |  |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 69 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 69 |
| `code_bank` | 0x46b8 | rw | 32 |  |  | unknown | inferred | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_CODE_BANK) and r300_emit_fs; Linux radeon drm driver, reg_srcs/r420 |
| `code_ext` | 0x46bc | rw | 32 |  |  | unknown | inferred | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_CODE_EXT) and r300BuildFragmentProgramHwCode |
| `alu_rgb_addr` | 0x46c0 | rw | 32 | 64 |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 61 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 61 |
| `alu_alpha_addr` | 0x47c0 | rw | 32 | 64 |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 58 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 58 |
| `alu_rgb_inst` | 0x48c0 | rw | 32 | 64 |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 62 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 62 |
| `alu_alpha_inst` | 0x49c0 | rw | 32 | 64 |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 59 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 59 |
| `alu_ext_addr` | 0x4ac0 | rw | 32 | 64 |  | unknown | inferred | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_ALU_EXT_ADDR_0 to 63) and emit_alu |
| `alu_const_r` | 0x4c00 | rw | 32 | 32 |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 70 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 70 |
| `alu_const_g` | 0x4c04 | rw | 32 | 32 |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 69 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 69 |
| `alu_const_b` | 0x4c08 | rw | 32 | 32 |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 69 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 69 |
| `alu_const_a` | 0x4c0c | rw | 32 | 32 |  | 0x0 (inferred; AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 69 (default column; stated for the R3xx family, applied to the R300 and R350)) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 69 |

### Register `config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `first_tex` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |
| 2:0 | `nlevel` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |

### Register `pixsize`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4:0 | `pix_size` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 68 |  |

### Register `code_offset`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `tex_end_msb` | inferred |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |
| 27:24 | `tex_offset_msb` | inferred |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |
| 23:18 | `tex_size` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |
| 17:13 | `tex_offset` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |
| 12:6 | `alu_size` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |
| 5:0 | `alu_offset` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |

### Register `code_addr`

Array of 4 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `tex_size_msb` | inferred |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |
| 27:24 | `tex_start_msb` | inferred |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |
| 23 | `w_out` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |
| 22 | `rgba_out` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |
| 21:17 | `tex_size` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |
| 16:12 | `tex_start` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |
| 11:6 | `alu_size` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |
| 5:0 | `alu_start` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 66 |  |

### Register `tex_inst`

Array of 32 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 20 | `dst_addr_msb` | inferred |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 68 |  |
| 19 | `src_addr_msb` | inferred |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 68 |  |
| 18 | `omod` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 68 |  |
| 17:15 | `inst` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 68 |  |
| 14:11 | `tex_id` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 68 |  |
| 10:6 | `dst_addr` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 68 |  |
| 4:0 | `src_addr` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 68 |  |

### Register `out_fmt`

Component C0 is stored in the least significant bits of the colour buffer word, C3 in the most significant. For a 565, 1555, 4444 or 8888 buffer Mesa writes C4_8 and the lanes C0 blue, C1 green, C2 red, C3 alpha. software/linux-sn2/r300-formats.md section 4 has the lane order of every colour format.

Array of 4 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:16 | `out_sign` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 67 |  |
| 15:14 | `c3_sel` | established | alpha=0, red=1, green=2, blue=3 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 67 |  |
| 13:12 | `c2_sel` | established | alpha=0, red=1, green=2, blue=3 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 67 |  |
| 11:10 | `c1_sel` | established | alpha=0, red=1, green=2, blue=3 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 67 |  |
| 9:8 | `c0_sel` | established | alpha=0, red=1, green=2, blue=3 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 67 |  |
| 4:0 | `out_fmt` | established | c4_8=0, c4_10=1, c4_10_gamma=2, c_16=3, c2_16=4, c4_16=5, c_16_mpeg=6, c2_16_mpeg=7, c2_4=8, c_3_3_2=9, c_6_5_6=10, c_11_11_10=11, c_10_11_11=12, c_2_10_10_10=13, unused=15, c_16_fp=16, c2_16_fp=17, c4_16_fp=18, c_32_fp=19, c2_32_fp=20, c4_32_fp=21 | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 67 |  |

### Register `w_fmt`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2 | `w_src` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 69 |  |
| 1:0 | `w_fmt` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 69 |  |

### Register `code_bank`

R420 only. Selects which 64 ALU and 32 texture instruction slots the US_ALU_* and US_TEX_INST registers address, so a program of up to 512 ALU and 512 texture instructions is written through the same 64 and 32 register slots. Bit 4 turns on the R390 mode (512 ALU instructions and 64 temporaries); Mesa writes it with the bank number in bits 3:0 for a program that needs the mode and 0 otherwise.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `r390_mode_enable` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_CODE_BANK) and r300_emit_fs; Linux radeon drm driver, reg_srcs/r420 |  |
| 3:0 | `bank` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_CODE_BANK) and r300_emit_fs; Linux radeon drm driver, reg_srcs/r420 |  |

### Register `code_ext`

R420 only. The three high bits of each node's ALU start and size, and of the program's ALU offset and size, so those values are nine bits wide with the low six bits in US_CODE_OFFSET and US_CODE_ADDR_n. Mesa writes 0 for a program that does not use the R390 mode, because the register affects shaders even then.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:27 | `alu_size3_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_CODE_EXT) and r300BuildFragmentProgramHwCode |  |
| 26:24 | `alu_start3_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_CODE_EXT) and r300BuildFragmentProgramHwCode |  |
| 23:21 | `alu_size2_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_CODE_EXT) and r300BuildFragmentProgramHwCode |  |
| 20:18 | `alu_start2_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_CODE_EXT) and r300BuildFragmentProgramHwCode |  |
| 17:15 | `alu_size1_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_CODE_EXT) and r300BuildFragmentProgramHwCode |  |
| 14:12 | `alu_start1_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_CODE_EXT) and r300BuildFragmentProgramHwCode |  |
| 11:9 | `alu_size0_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_CODE_EXT) and r300BuildFragmentProgramHwCode |  |
| 8:6 | `alu_start0_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_CODE_EXT) and r300BuildFragmentProgramHwCode |  |
| 5:3 | `alu_size_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_CODE_EXT) and r300BuildFragmentProgramHwCode |  |
| 2:0 | `alu_offset_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_CODE_EXT) and r300BuildFragmentProgramHwCode |  |

### Register `alu_rgb_addr`

Array of 64 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:29 | `target` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 61 |  |
| 28:26 | `omask` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 61 |  |
| 25:23 | `wmask` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 61 |  |
| 22:18 | `addrd` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 61 |  |
| 17:12 | `addr2` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 61 |  |
| 11:6 | `addr1` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 61 |  |
| 5:0 | `addr0` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 61 |  |

### Register `alu_alpha_addr`

Array of 64 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `stat_we` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 58 |  |
| 27 | `omask_w` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 58 |  |
| 26:25 | `target` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 58 |  |
| 24 | `omask` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 58 |  |
| 23 | `wmask` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 58 |  |
| 22:18 | `addrd` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 58 |  |
| 17:12 | `addr2` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 58 |  |
| 11:6 | `addr1` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 58 |  |
| 5:0 | `addr0` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 58 |  |

### Register `alu_rgb_inst`

Array of 64 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `nop` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 62 |  |
| 30 | `clamp` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 62 |  |
| 29:27 | `omod` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 62 |  |
| 26:23 | `op` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 62 |  |
| 22:21 | `srcp_op` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 62 |  |
| 20:19 | `mod_c` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 62 |  |
| 18:14 | `sel_c` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 62 |  |
| 13:12 | `mod_b` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 62 |  |
| 11:7 | `sel_b` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 62 |  |
| 6:5 | `mod_a` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 62 |  |
| 4:0 | `sel_a` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 62 |  |

### Register `alu_alpha_inst`

Array of 64 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30 | `clamp` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 59 |  |
| 29:27 | `omod` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 59 |  |
| 26:23 | `op` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 59 |  |
| 22:21 | `srcp_op` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 59 |  |
| 20:19 | `mod_c` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 59 |  |
| 18:14 | `sel_c` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 59 |  |
| 13:12 | `mod_b` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 59 |  |
| 11:7 | `sel_b` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 59 |  |
| 6:5 | `mod_a` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 59 |  |
| 4:0 | `sel_a` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 59 |  |

### Register `alu_ext_addr`

R420 only. One word per ALU instruction slot of the selected bank: the sixth bit of the three RGB and three alpha source addresses and of the two destination addresses, which lets an instruction name temporaries 32 to 63. Mesa writes it only in the R390 mode.

Array of 64 registers, stride 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `alpha_dst_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_ALU_EXT_ADDR_0 to 63) and emit_alu |  |
| 6 | `alpha_src2_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_ALU_EXT_ADDR_0 to 63) and emit_alu |  |
| 5 | `alpha_src1_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_ALU_EXT_ADDR_0 to 63) and emit_alu |  |
| 4 | `alpha_src0_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_ALU_EXT_ADDR_0 to 63) and emit_alu |  |
| 3 | `rgb_dst_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_ALU_EXT_ADDR_0 to 63) and emit_alu |  |
| 2 | `rgb_src2_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_ALU_EXT_ADDR_0 to 63) and emit_alu |  |
| 1 | `rgb_src1_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_ALU_EXT_ADDR_0 to 63) and emit_alu |  |
| 0 | `rgb_src0_msb` | inferred |  | Mesa 26.2.4 r300 driver, r300_reg.h (R400_US_ALU_EXT_ADDR_0 to 63) and emit_alu |  |

### Register `alu_const_r`

Array of 32 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:0 | `kr` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 70 |  |

### Register `alu_const_g`

Array of 32 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:0 | `kg` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 69 |  |

### Register `alu_const_b`

Array of 32 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:0 | `kb` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 69 |  |

### Register `alu_const_a`

Array of 32 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:0 | `ka` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 69 |  |
