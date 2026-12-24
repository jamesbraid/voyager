/* generated from devices/tx/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 d97ee7197234a59095e5c2d30aa8a79535ae7bea6ded9669c05560cdb99bceba */
/* texture unit registers of the R300 and R350 3D engine */
/* Names are R300_TX_*; name source: public (AMD Radeon R3xx 3D Register
 * Reference, revision 1.0). */
#ifndef HW_R300_TX_REGS_H
#define HW_R300_TX_REGS_H

#include "hw/core/registerfields.h"

REG32(R300_TX_INVALTAGS, 0x4100) /* established */

REG32(R300_TX_ENABLE, 0x4104) /* established */
FIELD(R300_TX_ENABLE, TEX_15_ENABLE, 15, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_14_ENABLE, 14, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_13_ENABLE, 13, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_12_ENABLE, 12, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_11_ENABLE, 11, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_10_ENABLE, 10, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_9_ENABLE, 9, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_8_ENABLE, 8, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_7_ENABLE, 7, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_6_ENABLE, 6, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_5_ENABLE, 5, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_4_ENABLE, 4, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_3_ENABLE, 3, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_2_ENABLE, 2, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_1_ENABLE, 1, 1) /* established */
FIELD(R300_TX_ENABLE, TEX_0_ENABLE, 0, 1) /* established */

REG32(R300_TX_TX_PERF, 0x4108) /* inferred */
FIELD(R300_TX_TX_PERF, PERF3_SEL, 15, 5) /* inferred */
FIELD(R300_TX_TX_PERF, PERF2_SEL, 10, 5) /* inferred */
FIELD(R300_TX_TX_PERF, PERF1_SEL, 5, 5) /* inferred */
FIELD(R300_TX_TX_PERF, PERF0_SEL, 0, 5) /* inferred */

REG32(R300_TX_FILTER0, 0x4400) /* established */
#define R300_TX_FILTER0_COUNT 16
#define R300_TX_FILTER0_STRIDE 0x4
FIELD(R300_TX_FILTER0, ID, 28, 4) /* established */
FIELD(R300_TX_FILTER0, MAX_MIP_LEVEL, 17, 4) /* established */
FIELD(R300_TX_FILTER0, VOL_FILTER, 15, 2) /* established */
FIELD(R300_TX_FILTER0, MIP_FILTER, 13, 2) /* established */
FIELD(R300_TX_FILTER0, MIN_FILTER, 11, 2) /* established */
FIELD(R300_TX_FILTER0, MAG_FILTER, 9, 2) /* established */
FIELD(R300_TX_FILTER0, CLAMP_R, 6, 3) /* established */
FIELD(R300_TX_FILTER0, CLAMP_T, 3, 3) /* established */
FIELD(R300_TX_FILTER0, CLAMP_S, 0, 3) /* established */

REG32(R300_TX_FILTER1, 0x4440) /* established */
#define R300_TX_FILTER1_COUNT 16
#define R300_TX_FILTER1_STRIDE 0x4
FIELD(R300_TX_FILTER1, MC_COORD_TRUNCATE, 14, 1) /* established */
FIELD(R300_TX_FILTER1, LOD_BIAS, 3, 10) /* established */
FIELD(R300_TX_FILTER1, MC_ROUND, 2, 1) /* established */
FIELD(R300_TX_FILTER1, CHROMA_KEY_MODE, 0, 2) /* established */

REG32(R300_TX_FORMAT0, 0x4480) /* established */
#define R300_TX_FORMAT0_COUNT 16
#define R300_TX_FORMAT0_STRIDE 0x4
FIELD(R300_TX_FORMAT0, TXPITCH_EN, 31, 1) /* established */
FIELD(R300_TX_FORMAT0, PROJECTED, 30, 1) /* established */
FIELD(R300_TX_FORMAT0, NUM_LEVELS, 26, 4) /* established */
FIELD(R300_TX_FORMAT0, TXDEPTH, 22, 4) /* established */
FIELD(R300_TX_FORMAT0, TXHEIGHT, 11, 11) /* established */
FIELD(R300_TX_FORMAT0, TXWIDTH, 0, 11) /* established */

REG32(R300_TX_FORMAT1, 0x44c0) /* established */
#define R300_TX_FORMAT1_COUNT 16
#define R300_TX_FORMAT1_STRIDE 0x4
FIELD(R300_TX_FORMAT1, CACHE, 27, 5) /* established */
FIELD(R300_TX_FORMAT1, TEX_COORD_TYPE, 25, 2) /* established */
FIELD(R300_TX_FORMAT1, SWAP_YUV, 24, 1) /* established */
FIELD(R300_TX_FORMAT1, YUV_TO_RGB, 22, 2) /* established */
FIELD(R300_TX_FORMAT1, GAMMA, 21, 1) /* established */
FIELD(R300_TX_FORMAT1, SEL_BLUE, 18, 3) /* established */
#define R300_TX_FORMAT1_SEL_BLUE_COMP0 0 /* established */
#define R300_TX_FORMAT1_SEL_BLUE_COMP1 1 /* established */
#define R300_TX_FORMAT1_SEL_BLUE_COMP2 2 /* established */
#define R300_TX_FORMAT1_SEL_BLUE_COMP3 3 /* established */
#define R300_TX_FORMAT1_SEL_BLUE_ZERO 4 /* established */
#define R300_TX_FORMAT1_SEL_BLUE_ONE 5 /* established */
FIELD(R300_TX_FORMAT1, SEL_GREEN, 15, 3) /* established */
#define R300_TX_FORMAT1_SEL_GREEN_COMP0 0 /* established */
#define R300_TX_FORMAT1_SEL_GREEN_COMP1 1 /* established */
#define R300_TX_FORMAT1_SEL_GREEN_COMP2 2 /* established */
#define R300_TX_FORMAT1_SEL_GREEN_COMP3 3 /* established */
#define R300_TX_FORMAT1_SEL_GREEN_ZERO 4 /* established */
#define R300_TX_FORMAT1_SEL_GREEN_ONE 5 /* established */
FIELD(R300_TX_FORMAT1, SEL_RED, 12, 3) /* established */
#define R300_TX_FORMAT1_SEL_RED_COMP0 0 /* established */
#define R300_TX_FORMAT1_SEL_RED_COMP1 1 /* established */
#define R300_TX_FORMAT1_SEL_RED_COMP2 2 /* established */
#define R300_TX_FORMAT1_SEL_RED_COMP3 3 /* established */
#define R300_TX_FORMAT1_SEL_RED_ZERO 4 /* established */
#define R300_TX_FORMAT1_SEL_RED_ONE 5 /* established */
FIELD(R300_TX_FORMAT1, SEL_ALPHA, 9, 3) /* established */
#define R300_TX_FORMAT1_SEL_ALPHA_COMP0 0 /* established */
#define R300_TX_FORMAT1_SEL_ALPHA_COMP1 1 /* established */
#define R300_TX_FORMAT1_SEL_ALPHA_COMP2 2 /* established */
#define R300_TX_FORMAT1_SEL_ALPHA_COMP3 3 /* established */
#define R300_TX_FORMAT1_SEL_ALPHA_ZERO 4 /* established */
#define R300_TX_FORMAT1_SEL_ALPHA_ONE 5 /* established */
FIELD(R300_TX_FORMAT1, SIGNED_COMP3, 8, 1) /* established */
FIELD(R300_TX_FORMAT1, SIGNED_COMP2, 7, 1) /* established */
FIELD(R300_TX_FORMAT1, SIGNED_COMP1, 6, 1) /* established */
FIELD(R300_TX_FORMAT1, SIGNED_COMP0, 5, 1) /* established */
FIELD(R300_TX_FORMAT1, TXFORMAT, 0, 5) /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_8 0 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16 1 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_4_4 2 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_8_8 3 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16_16 4 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_3_3_2 5 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_5_6_5 6 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_6_5_5 7 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_11_11_10 8 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_10_11_11 9 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_4_4_4_4 10 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_1_5_5_5 11 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_8_8_8_8 12 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_2_10_10_10 13 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16_16_16_16 14 /* established */
#define R300_TX_FORMAT1_TXFORMAT_DXT1 15 /* inferred */
#define R300_TX_FORMAT1_TXFORMAT_DXT3 16 /* inferred */
#define R300_TX_FORMAT1_TXFORMAT_DXT5 17 /* inferred */
#define R300_TX_FORMAT1_TXFORMAT_FMT_Y8 18 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_AVYU444 19 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_VYUY422 20 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_YVYU422 21 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16_MPEG 22 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16_16_MPEG 23 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16F 24 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16F_16F 25 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16F_16F_16F_16F 26 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_32F 27 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_32F_32F 28 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_32F_32F_32F_32F 29 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_W24_FP 30 /* established */
#define R300_TX_FORMAT1_TXFORMAT_ATI2N 31 /* inferred */

REG32(R300_TX_FORMAT2, 0x4500) /* established */
#define R300_TX_FORMAT2_COUNT 16
#define R300_TX_FORMAT2_STRIDE 0x4
FIELD(R300_TX_FORMAT2, POW2FIX2FLT, 17, 1) /* inferred */
FIELD(R300_TX_FORMAT2, TXHEIGHT_11, 16, 1) /* inferred */
FIELD(R300_TX_FORMAT2, TXWIDTH_11, 15, 1) /* inferred */
FIELD(R300_TX_FORMAT2, TXFORMAT_MSB, 14, 1) /* inferred */
FIELD(R300_TX_FORMAT2, TXPITCH, 0, 14) /* established */

REG32(R300_TX_OFFSET, 0x4540) /* established */
#define R300_TX_OFFSET_COUNT 16
#define R300_TX_OFFSET_STRIDE 0x4
FIELD(R300_TX_OFFSET, TXOFFSET, 5, 27) /* established */
FIELD(R300_TX_OFFSET, MICRO_TILE, 3, 2) /* established */
#define R300_TX_OFFSET_MICRO_TILE_LINEAR 0 /* established */
#define R300_TX_OFFSET_MICRO_TILE_TILED 1 /* established */
#define R300_TX_OFFSET_MICRO_TILE_TILED_SQUARE 2 /* established */
FIELD(R300_TX_OFFSET, MACRO_TILE, 2, 1) /* established */
#define R300_TX_OFFSET_MACRO_TILE_LINEAR 0 /* established */
#define R300_TX_OFFSET_MACRO_TILE_TILED 1 /* established */
FIELD(R300_TX_OFFSET, ENDIAN_SWAP, 0, 2) /* established */
#define R300_TX_OFFSET_ENDIAN_SWAP_NO_SWAP 0 /* established */
#define R300_TX_OFFSET_ENDIAN_SWAP_SWAP_16 1 /* established */
#define R300_TX_OFFSET_ENDIAN_SWAP_SWAP_32 2 /* established */
#define R300_TX_OFFSET_ENDIAN_SWAP_HALF_DWORD_SWAP 3 /* established */

REG32(R300_TX_CHROMA_KEY, 0x4580) /* established */
#define R300_TX_CHROMA_KEY_COUNT 16
#define R300_TX_CHROMA_KEY_STRIDE 0x4
FIELD(R300_TX_CHROMA_KEY, CHROMA_KEY, 0, 32) /* established */

REG32(R300_TX_BORDER_COLOR, 0x45c0) /* established */
#define R300_TX_BORDER_COLOR_COUNT 16
#define R300_TX_BORDER_COLOR_STRIDE 0x4
FIELD(R300_TX_BORDER_COLOR, BORDER_COLOR, 0, 32) /* established */

#endif /* HW_R300_TX_REGS_H */
