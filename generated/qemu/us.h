/* generated from devices/us/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 41dd6eedf8e038f881f77a65c05d640211ea96c0423a85214bde3e32b5987af2 */
/* fragment shader (unified shader) registers of the R300 and R350 3D engine */
/* Names are R300_US_*; name source: public (AMD Radeon R3xx 3D Register
 * Reference, revision 1.0). */
#ifndef HW_R300_US_REGS_H
#define HW_R300_US_REGS_H

#include "hw/core/registerfields.h"

REG32(R300_US_CONFIG, 0x4600) /* established */
#define R300_US_CONFIG_RESET 0x0u /* inferred */
FIELD(R300_US_CONFIG, FIRST_TEX, 3, 1) /* established */
FIELD(R300_US_CONFIG, NLEVEL, 0, 3) /* established */

REG32(R300_US_PIXSIZE, 0x4604) /* established */
#define R300_US_PIXSIZE_RESET 0x0u /* inferred */
FIELD(R300_US_PIXSIZE, PIX_SIZE, 0, 5) /* established */

REG32(R300_US_CODE_OFFSET, 0x4608) /* established */
#define R300_US_CODE_OFFSET_RESET 0x0u /* inferred */
FIELD(R300_US_CODE_OFFSET, TEX_END_MSB, 28, 4) /* inferred */
FIELD(R300_US_CODE_OFFSET, TEX_OFFSET_MSB, 24, 4) /* inferred */
FIELD(R300_US_CODE_OFFSET, TEX_SIZE, 18, 6) /* established */
FIELD(R300_US_CODE_OFFSET, TEX_OFFSET, 13, 5) /* established */
FIELD(R300_US_CODE_OFFSET, ALU_SIZE, 6, 7) /* established */
FIELD(R300_US_CODE_OFFSET, ALU_OFFSET, 0, 6) /* established */

REG32(R300_US_CODE_ADDR, 0x4610) /* established */
#define R300_US_CODE_ADDR_COUNT 4
#define R300_US_CODE_ADDR_STRIDE 0x4
#define R300_US_CODE_ADDR_RESET 0x0u /* inferred */
FIELD(R300_US_CODE_ADDR, TEX_SIZE_MSB, 28, 4) /* inferred */
FIELD(R300_US_CODE_ADDR, TEX_START_MSB, 24, 4) /* inferred */
FIELD(R300_US_CODE_ADDR, W_OUT, 23, 1) /* established */
FIELD(R300_US_CODE_ADDR, RGBA_OUT, 22, 1) /* established */
FIELD(R300_US_CODE_ADDR, TEX_SIZE, 17, 5) /* established */
FIELD(R300_US_CODE_ADDR, TEX_START, 12, 5) /* established */
FIELD(R300_US_CODE_ADDR, ALU_SIZE, 6, 6) /* established */
FIELD(R300_US_CODE_ADDR, ALU_START, 0, 6) /* established */

REG32(R300_US_TEX_INST, 0x4620) /* established */
#define R300_US_TEX_INST_COUNT 32
#define R300_US_TEX_INST_STRIDE 0x4
#define R300_US_TEX_INST_RESET 0x0u /* inferred */
FIELD(R300_US_TEX_INST, DST_ADDR_MSB, 20, 1) /* inferred */
FIELD(R300_US_TEX_INST, SRC_ADDR_MSB, 19, 1) /* inferred */
FIELD(R300_US_TEX_INST, OMOD, 18, 1) /* established */
FIELD(R300_US_TEX_INST, INST, 15, 3) /* established */
FIELD(R300_US_TEX_INST, TEX_ID, 11, 4) /* established */
FIELD(R300_US_TEX_INST, DST_ADDR, 6, 5) /* established */
FIELD(R300_US_TEX_INST, SRC_ADDR, 0, 5) /* established */

REG32(R300_US_OUT_FMT, 0x46a4) /* established */
#define R300_US_OUT_FMT_COUNT 4
#define R300_US_OUT_FMT_STRIDE 0x4
#define R300_US_OUT_FMT_RESET 0x0u /* inferred */
FIELD(R300_US_OUT_FMT, OUT_SIGN, 16, 4) /* established */
FIELD(R300_US_OUT_FMT, C3_SEL, 14, 2) /* established */
#define R300_US_OUT_FMT_C3_SEL_ALPHA 0 /* established */
#define R300_US_OUT_FMT_C3_SEL_RED 1 /* established */
#define R300_US_OUT_FMT_C3_SEL_GREEN 2 /* established */
#define R300_US_OUT_FMT_C3_SEL_BLUE 3 /* established */
FIELD(R300_US_OUT_FMT, C2_SEL, 12, 2) /* established */
#define R300_US_OUT_FMT_C2_SEL_ALPHA 0 /* established */
#define R300_US_OUT_FMT_C2_SEL_RED 1 /* established */
#define R300_US_OUT_FMT_C2_SEL_GREEN 2 /* established */
#define R300_US_OUT_FMT_C2_SEL_BLUE 3 /* established */
FIELD(R300_US_OUT_FMT, C1_SEL, 10, 2) /* established */
#define R300_US_OUT_FMT_C1_SEL_ALPHA 0 /* established */
#define R300_US_OUT_FMT_C1_SEL_RED 1 /* established */
#define R300_US_OUT_FMT_C1_SEL_GREEN 2 /* established */
#define R300_US_OUT_FMT_C1_SEL_BLUE 3 /* established */
FIELD(R300_US_OUT_FMT, C0_SEL, 8, 2) /* established */
#define R300_US_OUT_FMT_C0_SEL_ALPHA 0 /* established */
#define R300_US_OUT_FMT_C0_SEL_RED 1 /* established */
#define R300_US_OUT_FMT_C0_SEL_GREEN 2 /* established */
#define R300_US_OUT_FMT_C0_SEL_BLUE 3 /* established */
FIELD(R300_US_OUT_FMT, OUT_FMT, 0, 5) /* established */
#define R300_US_OUT_FMT_OUT_FMT_C4_8 0 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C4_10 1 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C4_10_GAMMA 2 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_16 3 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C2_16 4 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C4_16 5 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_16_MPEG 6 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C2_16_MPEG 7 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C2_4 8 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_3_3_2 9 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_6_5_6 10 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_11_11_10 11 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_10_11_11 12 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_2_10_10_10 13 /* established */
#define R300_US_OUT_FMT_OUT_FMT_UNUSED 15 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_16_FP 16 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C2_16_FP 17 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C4_16_FP 18 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_32_FP 19 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C2_32_FP 20 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C4_32_FP 21 /* established */

REG32(R300_US_W_FMT, 0x46b4) /* established */
#define R300_US_W_FMT_RESET 0x0u /* inferred */
FIELD(R300_US_W_FMT, W_SRC, 2, 1) /* established */
FIELD(R300_US_W_FMT, W_FMT, 0, 2) /* established */

REG32(R300_US_CODE_BANK, 0x46b8) /* inferred */
FIELD(R300_US_CODE_BANK, R390_MODE_ENABLE, 4, 1) /* inferred */
FIELD(R300_US_CODE_BANK, BANK, 0, 4) /* inferred */

REG32(R300_US_CODE_EXT, 0x46bc) /* inferred */
FIELD(R300_US_CODE_EXT, ALU_SIZE3_MSB, 27, 3) /* inferred */
FIELD(R300_US_CODE_EXT, ALU_START3_MSB, 24, 3) /* inferred */
FIELD(R300_US_CODE_EXT, ALU_SIZE2_MSB, 21, 3) /* inferred */
FIELD(R300_US_CODE_EXT, ALU_START2_MSB, 18, 3) /* inferred */
FIELD(R300_US_CODE_EXT, ALU_SIZE1_MSB, 15, 3) /* inferred */
FIELD(R300_US_CODE_EXT, ALU_START1_MSB, 12, 3) /* inferred */
FIELD(R300_US_CODE_EXT, ALU_SIZE0_MSB, 9, 3) /* inferred */
FIELD(R300_US_CODE_EXT, ALU_START0_MSB, 6, 3) /* inferred */
FIELD(R300_US_CODE_EXT, ALU_SIZE_MSB, 3, 3) /* inferred */
FIELD(R300_US_CODE_EXT, ALU_OFFSET_MSB, 0, 3) /* inferred */

REG32(R300_US_ALU_RGB_ADDR, 0x46c0) /* established */
#define R300_US_ALU_RGB_ADDR_COUNT 64
#define R300_US_ALU_RGB_ADDR_STRIDE 0x4
#define R300_US_ALU_RGB_ADDR_RESET 0x0u /* inferred */
FIELD(R300_US_ALU_RGB_ADDR, TARGET, 29, 2) /* established */
FIELD(R300_US_ALU_RGB_ADDR, OMASK, 26, 3) /* established */
FIELD(R300_US_ALU_RGB_ADDR, WMASK, 23, 3) /* established */
FIELD(R300_US_ALU_RGB_ADDR, ADDRD, 18, 5) /* established */
FIELD(R300_US_ALU_RGB_ADDR, ADDR2, 12, 6) /* established */
FIELD(R300_US_ALU_RGB_ADDR, ADDR1, 6, 6) /* established */
FIELD(R300_US_ALU_RGB_ADDR, ADDR0, 0, 6) /* established */

REG32(R300_US_ALU_ALPHA_ADDR, 0x47c0) /* established */
#define R300_US_ALU_ALPHA_ADDR_COUNT 64
#define R300_US_ALU_ALPHA_ADDR_STRIDE 0x4
#define R300_US_ALU_ALPHA_ADDR_RESET 0x0u /* inferred */
FIELD(R300_US_ALU_ALPHA_ADDR, STAT_WE, 28, 4) /* established */
FIELD(R300_US_ALU_ALPHA_ADDR, OMASK_W, 27, 1) /* established */
FIELD(R300_US_ALU_ALPHA_ADDR, TARGET, 25, 2) /* established */
FIELD(R300_US_ALU_ALPHA_ADDR, OMASK, 24, 1) /* established */
FIELD(R300_US_ALU_ALPHA_ADDR, WMASK, 23, 1) /* established */
FIELD(R300_US_ALU_ALPHA_ADDR, ADDRD, 18, 5) /* established */
FIELD(R300_US_ALU_ALPHA_ADDR, ADDR2, 12, 6) /* established */
FIELD(R300_US_ALU_ALPHA_ADDR, ADDR1, 6, 6) /* established */
FIELD(R300_US_ALU_ALPHA_ADDR, ADDR0, 0, 6) /* established */

REG32(R300_US_ALU_RGB_INST, 0x48c0) /* established */
#define R300_US_ALU_RGB_INST_COUNT 64
#define R300_US_ALU_RGB_INST_STRIDE 0x4
#define R300_US_ALU_RGB_INST_RESET 0x0u /* inferred */
FIELD(R300_US_ALU_RGB_INST, NOP, 31, 1) /* established */
FIELD(R300_US_ALU_RGB_INST, CLAMP, 30, 1) /* established */
FIELD(R300_US_ALU_RGB_INST, OMOD, 27, 3) /* established */
FIELD(R300_US_ALU_RGB_INST, OP, 23, 4) /* established */
FIELD(R300_US_ALU_RGB_INST, SRCP_OP, 21, 2) /* established */
FIELD(R300_US_ALU_RGB_INST, MOD_C, 19, 2) /* established */
FIELD(R300_US_ALU_RGB_INST, SEL_C, 14, 5) /* established */
FIELD(R300_US_ALU_RGB_INST, MOD_B, 12, 2) /* established */
FIELD(R300_US_ALU_RGB_INST, SEL_B, 7, 5) /* established */
FIELD(R300_US_ALU_RGB_INST, MOD_A, 5, 2) /* established */
FIELD(R300_US_ALU_RGB_INST, SEL_A, 0, 5) /* established */

REG32(R300_US_ALU_ALPHA_INST, 0x49c0) /* established */
#define R300_US_ALU_ALPHA_INST_COUNT 64
#define R300_US_ALU_ALPHA_INST_STRIDE 0x4
#define R300_US_ALU_ALPHA_INST_RESET 0x0u /* inferred */
FIELD(R300_US_ALU_ALPHA_INST, CLAMP, 30, 1) /* established */
FIELD(R300_US_ALU_ALPHA_INST, OMOD, 27, 3) /* established */
FIELD(R300_US_ALU_ALPHA_INST, OP, 23, 4) /* established */
FIELD(R300_US_ALU_ALPHA_INST, SRCP_OP, 21, 2) /* established */
FIELD(R300_US_ALU_ALPHA_INST, MOD_C, 19, 2) /* established */
FIELD(R300_US_ALU_ALPHA_INST, SEL_C, 14, 5) /* established */
FIELD(R300_US_ALU_ALPHA_INST, MOD_B, 12, 2) /* established */
FIELD(R300_US_ALU_ALPHA_INST, SEL_B, 7, 5) /* established */
FIELD(R300_US_ALU_ALPHA_INST, MOD_A, 5, 2) /* established */
FIELD(R300_US_ALU_ALPHA_INST, SEL_A, 0, 5) /* established */

REG32(R300_US_ALU_EXT_ADDR, 0x4ac0) /* inferred */
#define R300_US_ALU_EXT_ADDR_COUNT 64
#define R300_US_ALU_EXT_ADDR_STRIDE 0x4
FIELD(R300_US_ALU_EXT_ADDR, ALPHA_DST_MSB, 7, 1) /* inferred */
FIELD(R300_US_ALU_EXT_ADDR, ALPHA_SRC2_MSB, 6, 1) /* inferred */
FIELD(R300_US_ALU_EXT_ADDR, ALPHA_SRC1_MSB, 5, 1) /* inferred */
FIELD(R300_US_ALU_EXT_ADDR, ALPHA_SRC0_MSB, 4, 1) /* inferred */
FIELD(R300_US_ALU_EXT_ADDR, RGB_DST_MSB, 3, 1) /* inferred */
FIELD(R300_US_ALU_EXT_ADDR, RGB_SRC2_MSB, 2, 1) /* inferred */
FIELD(R300_US_ALU_EXT_ADDR, RGB_SRC1_MSB, 1, 1) /* inferred */
FIELD(R300_US_ALU_EXT_ADDR, RGB_SRC0_MSB, 0, 1) /* inferred */

REG32(R300_US_ALU_CONST_R, 0x4c00) /* established */
#define R300_US_ALU_CONST_R_COUNT 32
#define R300_US_ALU_CONST_R_STRIDE 0x10
#define R300_US_ALU_CONST_R_RESET 0x0u /* inferred */
FIELD(R300_US_ALU_CONST_R, KR, 0, 24) /* established */

REG32(R300_US_ALU_CONST_G, 0x4c04) /* established */
#define R300_US_ALU_CONST_G_COUNT 32
#define R300_US_ALU_CONST_G_STRIDE 0x10
#define R300_US_ALU_CONST_G_RESET 0x0u /* inferred */
FIELD(R300_US_ALU_CONST_G, KG, 0, 24) /* established */

REG32(R300_US_ALU_CONST_B, 0x4c08) /* established */
#define R300_US_ALU_CONST_B_COUNT 32
#define R300_US_ALU_CONST_B_STRIDE 0x10
#define R300_US_ALU_CONST_B_RESET 0x0u /* inferred */
FIELD(R300_US_ALU_CONST_B, KB, 0, 24) /* established */

REG32(R300_US_ALU_CONST_A, 0x4c0c) /* established */
#define R300_US_ALU_CONST_A_COUNT 32
#define R300_US_ALU_CONST_A_STRIDE 0x10
#define R300_US_ALU_CONST_A_RESET 0x0u /* inferred */
FIELD(R300_US_ALU_CONST_A, KA, 0, 24) /* established */

#endif /* HW_R300_US_REGS_H */
