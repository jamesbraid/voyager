/* generated from devices/tx/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 d97ee7197234a59095e5c2d30aa8a79535ae7bea6ded9669c05560cdb99bceba */
/* texture unit registers of the R300 and R350 3D engine */
#ifndef R300_TX_GEN_H
#define R300_TX_GEN_H

#include <stdint.h>


/* invaltags: rw32, reset unknown; AMD Radeon R3xx 3D Register Reference,
 * revision 1.0, p. 56 */
#define R300_TX_INVALTAGS_OFFSET                     0x4100u /* established */

/* enable: rw32, reset unknown; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 48 */
#define R300_TX_ENABLE_OFFSET                        0x4104u /* established */
#define R300_TX_ENABLE_TEX_15_ENABLE_SHIFT           15 /* established */
#define R300_TX_ENABLE_TEX_15_ENABLE_MASK            0x1u
#define R300_TX_ENABLE_TEX_15_ENABLE_INPLACE (R300_TX_ENABLE_TEX_15_ENABLE_MASK << R300_TX_ENABLE_TEX_15_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_14_ENABLE_SHIFT           14 /* established */
#define R300_TX_ENABLE_TEX_14_ENABLE_MASK            0x1u
#define R300_TX_ENABLE_TEX_14_ENABLE_INPLACE (R300_TX_ENABLE_TEX_14_ENABLE_MASK << R300_TX_ENABLE_TEX_14_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_13_ENABLE_SHIFT           13 /* established */
#define R300_TX_ENABLE_TEX_13_ENABLE_MASK            0x1u
#define R300_TX_ENABLE_TEX_13_ENABLE_INPLACE (R300_TX_ENABLE_TEX_13_ENABLE_MASK << R300_TX_ENABLE_TEX_13_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_12_ENABLE_SHIFT           12 /* established */
#define R300_TX_ENABLE_TEX_12_ENABLE_MASK            0x1u
#define R300_TX_ENABLE_TEX_12_ENABLE_INPLACE (R300_TX_ENABLE_TEX_12_ENABLE_MASK << R300_TX_ENABLE_TEX_12_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_11_ENABLE_SHIFT           11 /* established */
#define R300_TX_ENABLE_TEX_11_ENABLE_MASK            0x1u
#define R300_TX_ENABLE_TEX_11_ENABLE_INPLACE (R300_TX_ENABLE_TEX_11_ENABLE_MASK << R300_TX_ENABLE_TEX_11_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_10_ENABLE_SHIFT           10 /* established */
#define R300_TX_ENABLE_TEX_10_ENABLE_MASK            0x1u
#define R300_TX_ENABLE_TEX_10_ENABLE_INPLACE (R300_TX_ENABLE_TEX_10_ENABLE_MASK << R300_TX_ENABLE_TEX_10_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_9_ENABLE_SHIFT            9 /* established */
#define R300_TX_ENABLE_TEX_9_ENABLE_MASK             0x1u
#define R300_TX_ENABLE_TEX_9_ENABLE_INPLACE (R300_TX_ENABLE_TEX_9_ENABLE_MASK << R300_TX_ENABLE_TEX_9_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_8_ENABLE_SHIFT            8 /* established */
#define R300_TX_ENABLE_TEX_8_ENABLE_MASK             0x1u
#define R300_TX_ENABLE_TEX_8_ENABLE_INPLACE (R300_TX_ENABLE_TEX_8_ENABLE_MASK << R300_TX_ENABLE_TEX_8_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_7_ENABLE_SHIFT            7 /* established */
#define R300_TX_ENABLE_TEX_7_ENABLE_MASK             0x1u
#define R300_TX_ENABLE_TEX_7_ENABLE_INPLACE (R300_TX_ENABLE_TEX_7_ENABLE_MASK << R300_TX_ENABLE_TEX_7_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_6_ENABLE_SHIFT            6 /* established */
#define R300_TX_ENABLE_TEX_6_ENABLE_MASK             0x1u
#define R300_TX_ENABLE_TEX_6_ENABLE_INPLACE (R300_TX_ENABLE_TEX_6_ENABLE_MASK << R300_TX_ENABLE_TEX_6_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_5_ENABLE_SHIFT            5 /* established */
#define R300_TX_ENABLE_TEX_5_ENABLE_MASK             0x1u
#define R300_TX_ENABLE_TEX_5_ENABLE_INPLACE (R300_TX_ENABLE_TEX_5_ENABLE_MASK << R300_TX_ENABLE_TEX_5_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_4_ENABLE_SHIFT            4 /* established */
#define R300_TX_ENABLE_TEX_4_ENABLE_MASK             0x1u
#define R300_TX_ENABLE_TEX_4_ENABLE_INPLACE (R300_TX_ENABLE_TEX_4_ENABLE_MASK << R300_TX_ENABLE_TEX_4_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_3_ENABLE_SHIFT            3 /* established */
#define R300_TX_ENABLE_TEX_3_ENABLE_MASK             0x1u
#define R300_TX_ENABLE_TEX_3_ENABLE_INPLACE (R300_TX_ENABLE_TEX_3_ENABLE_MASK << R300_TX_ENABLE_TEX_3_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_2_ENABLE_SHIFT            2 /* established */
#define R300_TX_ENABLE_TEX_2_ENABLE_MASK             0x1u
#define R300_TX_ENABLE_TEX_2_ENABLE_INPLACE (R300_TX_ENABLE_TEX_2_ENABLE_MASK << R300_TX_ENABLE_TEX_2_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_1_ENABLE_SHIFT            1 /* established */
#define R300_TX_ENABLE_TEX_1_ENABLE_MASK             0x1u
#define R300_TX_ENABLE_TEX_1_ENABLE_INPLACE (R300_TX_ENABLE_TEX_1_ENABLE_MASK << R300_TX_ENABLE_TEX_1_ENABLE_SHIFT)
#define R300_TX_ENABLE_TEX_0_ENABLE_SHIFT            0 /* established */
#define R300_TX_ENABLE_TEX_0_ENABLE_MASK             0x1u
#define R300_TX_ENABLE_TEX_0_ENABLE_INPLACE (R300_TX_ENABLE_TEX_0_ENABLE_MASK << R300_TX_ENABLE_TEX_0_ENABLE_SHIFT)

/*
 * The R3xx guide has no entry. A shipped diagnostic tool writes this offset
 * with four 5-bit performance counter event selects; the tx page lists the
 * events.
 */
/* tx_perf: rw32, reset unknown; AMD Radeon R5xx Acceleration, revision 1.5,
 * 10.3.2.3 (the name and the global-register stall rule) */
#define R300_TX_TX_PERF_OFFSET                       0x4108u /* inferred */
#define R300_TX_TX_PERF_PERF3_SEL_SHIFT              15 /* inferred */
#define R300_TX_TX_PERF_PERF3_SEL_MASK               0x1fu
#define R300_TX_TX_PERF_PERF3_SEL_INPLACE (R300_TX_TX_PERF_PERF3_SEL_MASK << R300_TX_TX_PERF_PERF3_SEL_SHIFT)
#define R300_TX_TX_PERF_PERF2_SEL_SHIFT              10 /* inferred */
#define R300_TX_TX_PERF_PERF2_SEL_MASK               0x1fu
#define R300_TX_TX_PERF_PERF2_SEL_INPLACE (R300_TX_TX_PERF_PERF2_SEL_MASK << R300_TX_TX_PERF_PERF2_SEL_SHIFT)
#define R300_TX_TX_PERF_PERF1_SEL_SHIFT              5 /* inferred */
#define R300_TX_TX_PERF_PERF1_SEL_MASK               0x1fu
#define R300_TX_TX_PERF_PERF1_SEL_INPLACE (R300_TX_TX_PERF_PERF1_SEL_MASK << R300_TX_TX_PERF_PERF1_SEL_SHIFT)
#define R300_TX_TX_PERF_PERF0_SEL_SHIFT              0 /* inferred */
#define R300_TX_TX_PERF_PERF0_SEL_MASK               0x1fu
#define R300_TX_TX_PERF_PERF0_SEL_INPLACE (R300_TX_TX_PERF_PERF0_SEL_MASK << R300_TX_TX_PERF_PERF0_SEL_SHIFT)

/* filter0: rw32, reset unknown; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 50 */
#define R300_TX_FILTER0_OFFSET                       0x4400u /* established */
#define R300_TX_FILTER0_COUNT                        16
#define R300_TX_FILTER0_STRIDE                       4
#define R300_TX_FILTER0_ID_SHIFT                     28 /* established */
#define R300_TX_FILTER0_ID_MASK                      0xfu
#define R300_TX_FILTER0_ID_INPLACE (R300_TX_FILTER0_ID_MASK << R300_TX_FILTER0_ID_SHIFT)
#define R300_TX_FILTER0_MAX_MIP_LEVEL_SHIFT          17 /* established */
#define R300_TX_FILTER0_MAX_MIP_LEVEL_MASK           0xfu
#define R300_TX_FILTER0_MAX_MIP_LEVEL_INPLACE (R300_TX_FILTER0_MAX_MIP_LEVEL_MASK << R300_TX_FILTER0_MAX_MIP_LEVEL_SHIFT)
#define R300_TX_FILTER0_VOL_FILTER_SHIFT             15 /* established */
#define R300_TX_FILTER0_VOL_FILTER_MASK              0x3u
#define R300_TX_FILTER0_VOL_FILTER_INPLACE (R300_TX_FILTER0_VOL_FILTER_MASK << R300_TX_FILTER0_VOL_FILTER_SHIFT)
#define R300_TX_FILTER0_MIP_FILTER_SHIFT             13 /* established */
#define R300_TX_FILTER0_MIP_FILTER_MASK              0x3u
#define R300_TX_FILTER0_MIP_FILTER_INPLACE (R300_TX_FILTER0_MIP_FILTER_MASK << R300_TX_FILTER0_MIP_FILTER_SHIFT)
#define R300_TX_FILTER0_MIN_FILTER_SHIFT             11 /* established */
#define R300_TX_FILTER0_MIN_FILTER_MASK              0x3u
#define R300_TX_FILTER0_MIN_FILTER_INPLACE (R300_TX_FILTER0_MIN_FILTER_MASK << R300_TX_FILTER0_MIN_FILTER_SHIFT)
#define R300_TX_FILTER0_MAG_FILTER_SHIFT             9 /* established */
#define R300_TX_FILTER0_MAG_FILTER_MASK              0x3u
#define R300_TX_FILTER0_MAG_FILTER_INPLACE (R300_TX_FILTER0_MAG_FILTER_MASK << R300_TX_FILTER0_MAG_FILTER_SHIFT)
#define R300_TX_FILTER0_CLAMP_R_SHIFT                6 /* established */
#define R300_TX_FILTER0_CLAMP_R_MASK                 0x7u
#define R300_TX_FILTER0_CLAMP_R_INPLACE (R300_TX_FILTER0_CLAMP_R_MASK << R300_TX_FILTER0_CLAMP_R_SHIFT)
#define R300_TX_FILTER0_CLAMP_T_SHIFT                3 /* established */
#define R300_TX_FILTER0_CLAMP_T_MASK                 0x7u
#define R300_TX_FILTER0_CLAMP_T_INPLACE (R300_TX_FILTER0_CLAMP_T_MASK << R300_TX_FILTER0_CLAMP_T_SHIFT)
#define R300_TX_FILTER0_CLAMP_S_SHIFT                0 /* established */
#define R300_TX_FILTER0_CLAMP_S_MASK                 0x7u
#define R300_TX_FILTER0_CLAMP_S_INPLACE (R300_TX_FILTER0_CLAMP_S_MASK << R300_TX_FILTER0_CLAMP_S_SHIFT)

/* filter1: rw32, reset unknown; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 51 */
#define R300_TX_FILTER1_OFFSET                       0x4440u /* established */
#define R300_TX_FILTER1_COUNT                        16
#define R300_TX_FILTER1_STRIDE                       4
#define R300_TX_FILTER1_MC_COORD_TRUNCATE_SHIFT      14 /* established */
#define R300_TX_FILTER1_MC_COORD_TRUNCATE_MASK       0x1u
#define R300_TX_FILTER1_MC_COORD_TRUNCATE_INPLACE (R300_TX_FILTER1_MC_COORD_TRUNCATE_MASK << R300_TX_FILTER1_MC_COORD_TRUNCATE_SHIFT)
#define R300_TX_FILTER1_LOD_BIAS_SHIFT               3 /* established */
#define R300_TX_FILTER1_LOD_BIAS_MASK                0x3ffu
#define R300_TX_FILTER1_LOD_BIAS_INPLACE (R300_TX_FILTER1_LOD_BIAS_MASK << R300_TX_FILTER1_LOD_BIAS_SHIFT)
#define R300_TX_FILTER1_MC_ROUND_SHIFT               2 /* established */
#define R300_TX_FILTER1_MC_ROUND_MASK                0x1u
#define R300_TX_FILTER1_MC_ROUND_INPLACE (R300_TX_FILTER1_MC_ROUND_MASK << R300_TX_FILTER1_MC_ROUND_SHIFT)
#define R300_TX_FILTER1_CHROMA_KEY_MODE_SHIFT        0 /* established */
#define R300_TX_FILTER1_CHROMA_KEY_MODE_MASK         0x3u
#define R300_TX_FILTER1_CHROMA_KEY_MODE_INPLACE (R300_TX_FILTER1_CHROMA_KEY_MODE_MASK << R300_TX_FILTER1_CHROMA_KEY_MODE_SHIFT)

/* format0: rw32, reset unknown; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 52 */
#define R300_TX_FORMAT0_OFFSET                       0x4480u /* established */
#define R300_TX_FORMAT0_COUNT                        16
#define R300_TX_FORMAT0_STRIDE                       4
#define R300_TX_FORMAT0_TXPITCH_EN_SHIFT             31 /* established */
#define R300_TX_FORMAT0_TXPITCH_EN_MASK              0x1u
#define R300_TX_FORMAT0_TXPITCH_EN_INPLACE (R300_TX_FORMAT0_TXPITCH_EN_MASK << R300_TX_FORMAT0_TXPITCH_EN_SHIFT)
#define R300_TX_FORMAT0_PROJECTED_SHIFT              30 /* established */
#define R300_TX_FORMAT0_PROJECTED_MASK               0x1u
#define R300_TX_FORMAT0_PROJECTED_INPLACE (R300_TX_FORMAT0_PROJECTED_MASK << R300_TX_FORMAT0_PROJECTED_SHIFT)
#define R300_TX_FORMAT0_NUM_LEVELS_SHIFT             26 /* established */
#define R300_TX_FORMAT0_NUM_LEVELS_MASK              0xfu
#define R300_TX_FORMAT0_NUM_LEVELS_INPLACE (R300_TX_FORMAT0_NUM_LEVELS_MASK << R300_TX_FORMAT0_NUM_LEVELS_SHIFT)
#define R300_TX_FORMAT0_TXDEPTH_SHIFT                22 /* established */
#define R300_TX_FORMAT0_TXDEPTH_MASK                 0xfu
#define R300_TX_FORMAT0_TXDEPTH_INPLACE (R300_TX_FORMAT0_TXDEPTH_MASK << R300_TX_FORMAT0_TXDEPTH_SHIFT)
#define R300_TX_FORMAT0_TXHEIGHT_SHIFT               11 /* established */
#define R300_TX_FORMAT0_TXHEIGHT_MASK                0x7ffu
#define R300_TX_FORMAT0_TXHEIGHT_INPLACE (R300_TX_FORMAT0_TXHEIGHT_MASK << R300_TX_FORMAT0_TXHEIGHT_SHIFT)
#define R300_TX_FORMAT0_TXWIDTH_SHIFT                0 /* established */
#define R300_TX_FORMAT0_TXWIDTH_MASK                 0x7ffu
#define R300_TX_FORMAT0_TXWIDTH_INPLACE (R300_TX_FORMAT0_TXWIDTH_MASK << R300_TX_FORMAT0_TXWIDTH_SHIFT)

/*
 * The R3xx guide lists format values 15 to 17 as reserved; Linux and Mesa use
 * them for DXT1, DXT3 and DXT5 (inferred). Value 31 is the two-channel ATI2N
 * format on the R420 (R5xx guide p. 224; Linux accepts it from the R420 up).
 * Components are numbered from the least significant bits. The component
 * selects choose a component, 0 or 1 for each channel of the shader input.
 * software/linux-sn2/r300-formats.md has the byte size, the lane order and the
 * expansion of every value.
 */
/* format1: rw32, reset unknown; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 52 */
#define R300_TX_FORMAT1_OFFSET                       0x44c0u /* established */
#define R300_TX_FORMAT1_COUNT                        16
#define R300_TX_FORMAT1_STRIDE                       4
#define R300_TX_FORMAT1_CACHE_SHIFT                  27 /* established */
#define R300_TX_FORMAT1_CACHE_MASK                   0x1fu
#define R300_TX_FORMAT1_CACHE_INPLACE (R300_TX_FORMAT1_CACHE_MASK << R300_TX_FORMAT1_CACHE_SHIFT)
#define R300_TX_FORMAT1_TEX_COORD_TYPE_SHIFT         25 /* established */
#define R300_TX_FORMAT1_TEX_COORD_TYPE_MASK          0x3u
#define R300_TX_FORMAT1_TEX_COORD_TYPE_INPLACE (R300_TX_FORMAT1_TEX_COORD_TYPE_MASK << R300_TX_FORMAT1_TEX_COORD_TYPE_SHIFT)
#define R300_TX_FORMAT1_SWAP_YUV_SHIFT               24 /* established */
#define R300_TX_FORMAT1_SWAP_YUV_MASK                0x1u
#define R300_TX_FORMAT1_SWAP_YUV_INPLACE (R300_TX_FORMAT1_SWAP_YUV_MASK << R300_TX_FORMAT1_SWAP_YUV_SHIFT)
#define R300_TX_FORMAT1_YUV_TO_RGB_SHIFT             22 /* established */
#define R300_TX_FORMAT1_YUV_TO_RGB_MASK              0x3u
#define R300_TX_FORMAT1_YUV_TO_RGB_INPLACE (R300_TX_FORMAT1_YUV_TO_RGB_MASK << R300_TX_FORMAT1_YUV_TO_RGB_SHIFT)
#define R300_TX_FORMAT1_GAMMA_SHIFT                  21 /* established */
#define R300_TX_FORMAT1_GAMMA_MASK                   0x1u
#define R300_TX_FORMAT1_GAMMA_INPLACE (R300_TX_FORMAT1_GAMMA_MASK << R300_TX_FORMAT1_GAMMA_SHIFT)
#define R300_TX_FORMAT1_SEL_BLUE_SHIFT               18 /* established */
#define R300_TX_FORMAT1_SEL_BLUE_MASK                0x7u
#define R300_TX_FORMAT1_SEL_BLUE_INPLACE (R300_TX_FORMAT1_SEL_BLUE_MASK << R300_TX_FORMAT1_SEL_BLUE_SHIFT)
#define R300_TX_FORMAT1_SEL_BLUE_COMP0               0 /* established */
#define R300_TX_FORMAT1_SEL_BLUE_COMP1               1 /* established */
#define R300_TX_FORMAT1_SEL_BLUE_COMP2               2 /* established */
#define R300_TX_FORMAT1_SEL_BLUE_COMP3               3 /* established */
#define R300_TX_FORMAT1_SEL_BLUE_ZERO                4 /* established */
#define R300_TX_FORMAT1_SEL_BLUE_ONE                 5 /* established */
#define R300_TX_FORMAT1_SEL_GREEN_SHIFT              15 /* established */
#define R300_TX_FORMAT1_SEL_GREEN_MASK               0x7u
#define R300_TX_FORMAT1_SEL_GREEN_INPLACE (R300_TX_FORMAT1_SEL_GREEN_MASK << R300_TX_FORMAT1_SEL_GREEN_SHIFT)
#define R300_TX_FORMAT1_SEL_GREEN_COMP0              0 /* established */
#define R300_TX_FORMAT1_SEL_GREEN_COMP1              1 /* established */
#define R300_TX_FORMAT1_SEL_GREEN_COMP2              2 /* established */
#define R300_TX_FORMAT1_SEL_GREEN_COMP3              3 /* established */
#define R300_TX_FORMAT1_SEL_GREEN_ZERO               4 /* established */
#define R300_TX_FORMAT1_SEL_GREEN_ONE                5 /* established */
#define R300_TX_FORMAT1_SEL_RED_SHIFT                12 /* established */
#define R300_TX_FORMAT1_SEL_RED_MASK                 0x7u
#define R300_TX_FORMAT1_SEL_RED_INPLACE (R300_TX_FORMAT1_SEL_RED_MASK << R300_TX_FORMAT1_SEL_RED_SHIFT)
#define R300_TX_FORMAT1_SEL_RED_COMP0                0 /* established */
#define R300_TX_FORMAT1_SEL_RED_COMP1                1 /* established */
#define R300_TX_FORMAT1_SEL_RED_COMP2                2 /* established */
#define R300_TX_FORMAT1_SEL_RED_COMP3                3 /* established */
#define R300_TX_FORMAT1_SEL_RED_ZERO                 4 /* established */
#define R300_TX_FORMAT1_SEL_RED_ONE                  5 /* established */
#define R300_TX_FORMAT1_SEL_ALPHA_SHIFT              9 /* established */
#define R300_TX_FORMAT1_SEL_ALPHA_MASK               0x7u
#define R300_TX_FORMAT1_SEL_ALPHA_INPLACE (R300_TX_FORMAT1_SEL_ALPHA_MASK << R300_TX_FORMAT1_SEL_ALPHA_SHIFT)
#define R300_TX_FORMAT1_SEL_ALPHA_COMP0              0 /* established */
#define R300_TX_FORMAT1_SEL_ALPHA_COMP1              1 /* established */
#define R300_TX_FORMAT1_SEL_ALPHA_COMP2              2 /* established */
#define R300_TX_FORMAT1_SEL_ALPHA_COMP3              3 /* established */
#define R300_TX_FORMAT1_SEL_ALPHA_ZERO               4 /* established */
#define R300_TX_FORMAT1_SEL_ALPHA_ONE                5 /* established */
#define R300_TX_FORMAT1_SIGNED_COMP3_SHIFT           8 /* established */
#define R300_TX_FORMAT1_SIGNED_COMP3_MASK            0x1u
#define R300_TX_FORMAT1_SIGNED_COMP3_INPLACE (R300_TX_FORMAT1_SIGNED_COMP3_MASK << R300_TX_FORMAT1_SIGNED_COMP3_SHIFT)
#define R300_TX_FORMAT1_SIGNED_COMP2_SHIFT           7 /* established */
#define R300_TX_FORMAT1_SIGNED_COMP2_MASK            0x1u
#define R300_TX_FORMAT1_SIGNED_COMP2_INPLACE (R300_TX_FORMAT1_SIGNED_COMP2_MASK << R300_TX_FORMAT1_SIGNED_COMP2_SHIFT)
#define R300_TX_FORMAT1_SIGNED_COMP1_SHIFT           6 /* established */
#define R300_TX_FORMAT1_SIGNED_COMP1_MASK            0x1u
#define R300_TX_FORMAT1_SIGNED_COMP1_INPLACE (R300_TX_FORMAT1_SIGNED_COMP1_MASK << R300_TX_FORMAT1_SIGNED_COMP1_SHIFT)
#define R300_TX_FORMAT1_SIGNED_COMP0_SHIFT           5 /* established */
#define R300_TX_FORMAT1_SIGNED_COMP0_MASK            0x1u
#define R300_TX_FORMAT1_SIGNED_COMP0_INPLACE (R300_TX_FORMAT1_SIGNED_COMP0_MASK << R300_TX_FORMAT1_SIGNED_COMP0_SHIFT)
#define R300_TX_FORMAT1_TXFORMAT_SHIFT               0 /* established */
#define R300_TX_FORMAT1_TXFORMAT_MASK                0x1fu
#define R300_TX_FORMAT1_TXFORMAT_INPLACE (R300_TX_FORMAT1_TXFORMAT_MASK << R300_TX_FORMAT1_TXFORMAT_SHIFT)
#define R300_TX_FORMAT1_TXFORMAT_FMT_8               0 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16              1 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_4_4             2 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_8_8             3 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16_16           4 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_3_3_2           5 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_5_6_5           6 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_6_5_5           7 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_11_11_10        8 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_10_11_11        9 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_4_4_4_4         10 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_1_5_5_5         11 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_8_8_8_8         12 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_2_10_10_10      13 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16_16_16_16     14 /* established */
#define R300_TX_FORMAT1_TXFORMAT_DXT1                15 /* inferred */
#define R300_TX_FORMAT1_TXFORMAT_DXT3                16 /* inferred */
#define R300_TX_FORMAT1_TXFORMAT_DXT5                17 /* inferred */
#define R300_TX_FORMAT1_TXFORMAT_FMT_Y8              18 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_AVYU444         19 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_VYUY422         20 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_YVYU422         21 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16_MPEG         22 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16_16_MPEG      23 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16F             24 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16F_16F         25 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_16F_16F_16F_16F 26 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_32F             27 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_32F_32F         28 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_32F_32F_32F_32F 29 /* established */
#define R300_TX_FORMAT1_TXFORMAT_FMT_W24_FP          30 /* established */
#define R300_TX_FORMAT1_TXFORMAT_ATI2N               31 /* inferred */

/*
 * Bits 14 to 17 are in the R5xx guide (p. 227) and not in the R3xx guide; the
 * R300, R350 and R420 define only the pitch.
 */
/* format2: rw32, reset unknown; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 56 */
#define R300_TX_FORMAT2_OFFSET                       0x4500u /* established */
#define R300_TX_FORMAT2_COUNT                        16
#define R300_TX_FORMAT2_STRIDE                       4
#define R300_TX_FORMAT2_POW2FIX2FLT_SHIFT            17 /* inferred */
#define R300_TX_FORMAT2_POW2FIX2FLT_MASK             0x1u
#define R300_TX_FORMAT2_POW2FIX2FLT_INPLACE (R300_TX_FORMAT2_POW2FIX2FLT_MASK << R300_TX_FORMAT2_POW2FIX2FLT_SHIFT)
#define R300_TX_FORMAT2_TXHEIGHT_11_SHIFT            16 /* inferred */
#define R300_TX_FORMAT2_TXHEIGHT_11_MASK             0x1u
#define R300_TX_FORMAT2_TXHEIGHT_11_INPLACE (R300_TX_FORMAT2_TXHEIGHT_11_MASK << R300_TX_FORMAT2_TXHEIGHT_11_SHIFT)
#define R300_TX_FORMAT2_TXWIDTH_11_SHIFT             15 /* inferred */
#define R300_TX_FORMAT2_TXWIDTH_11_MASK              0x1u
#define R300_TX_FORMAT2_TXWIDTH_11_INPLACE (R300_TX_FORMAT2_TXWIDTH_11_MASK << R300_TX_FORMAT2_TXWIDTH_11_SHIFT)
#define R300_TX_FORMAT2_TXFORMAT_MSB_SHIFT           14 /* inferred */
#define R300_TX_FORMAT2_TXFORMAT_MSB_MASK            0x1u
#define R300_TX_FORMAT2_TXFORMAT_MSB_INPLACE (R300_TX_FORMAT2_TXFORMAT_MSB_MASK << R300_TX_FORMAT2_TXFORMAT_MSB_SHIFT)
#define R300_TX_FORMAT2_TXPITCH_SHIFT                0 /* established */
#define R300_TX_FORMAT2_TXPITCH_MASK                 0x3fffu
#define R300_TX_FORMAT2_TXPITCH_INPLACE (R300_TX_FORMAT2_TXPITCH_MASK << R300_TX_FORMAT2_TXPITCH_SHIFT)

/* offset: rw32, reset unknown; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 56 */
#define R300_TX_OFFSET_OFFSET                        0x4540u /* established */
#define R300_TX_OFFSET_COUNT                         16
#define R300_TX_OFFSET_STRIDE                        4
#define R300_TX_OFFSET_TXOFFSET_SHIFT                5 /* established */
#define R300_TX_OFFSET_TXOFFSET_MASK                 0x7ffffffu
#define R300_TX_OFFSET_TXOFFSET_INPLACE (R300_TX_OFFSET_TXOFFSET_MASK << R300_TX_OFFSET_TXOFFSET_SHIFT)
#define R300_TX_OFFSET_MICRO_TILE_SHIFT              3 /* established */
#define R300_TX_OFFSET_MICRO_TILE_MASK               0x3u
#define R300_TX_OFFSET_MICRO_TILE_INPLACE (R300_TX_OFFSET_MICRO_TILE_MASK << R300_TX_OFFSET_MICRO_TILE_SHIFT)
#define R300_TX_OFFSET_MICRO_TILE_LINEAR             0 /* established */
#define R300_TX_OFFSET_MICRO_TILE_TILED              1 /* established */
#define R300_TX_OFFSET_MICRO_TILE_TILED_SQUARE       2 /* established */
#define R300_TX_OFFSET_MACRO_TILE_SHIFT              2 /* established */
#define R300_TX_OFFSET_MACRO_TILE_MASK               0x1u
#define R300_TX_OFFSET_MACRO_TILE_INPLACE (R300_TX_OFFSET_MACRO_TILE_MASK << R300_TX_OFFSET_MACRO_TILE_SHIFT)
#define R300_TX_OFFSET_MACRO_TILE_LINEAR             0 /* established */
#define R300_TX_OFFSET_MACRO_TILE_TILED              1 /* established */
#define R300_TX_OFFSET_ENDIAN_SWAP_SHIFT             0 /* established */
#define R300_TX_OFFSET_ENDIAN_SWAP_MASK              0x3u
#define R300_TX_OFFSET_ENDIAN_SWAP_INPLACE (R300_TX_OFFSET_ENDIAN_SWAP_MASK << R300_TX_OFFSET_ENDIAN_SWAP_SHIFT)
#define R300_TX_OFFSET_ENDIAN_SWAP_NO_SWAP           0 /* established */
#define R300_TX_OFFSET_ENDIAN_SWAP_SWAP_16           1 /* established */
#define R300_TX_OFFSET_ENDIAN_SWAP_SWAP_32           2 /* established */
#define R300_TX_OFFSET_ENDIAN_SWAP_HALF_DWORD_SWAP   3 /* established */

/* chroma_key: rw32, reset unknown; AMD Radeon R3xx 3D Register Reference,
 * revision 1.0, p. 48 */
#define R300_TX_CHROMA_KEY_OFFSET                    0x4580u /* established */
#define R300_TX_CHROMA_KEY_COUNT                     16
#define R300_TX_CHROMA_KEY_STRIDE                    4
#define R300_TX_CHROMA_KEY_CHROMA_KEY_SHIFT          0 /* established */
#define R300_TX_CHROMA_KEY_CHROMA_KEY_MASK           0xffffffffu
#define R300_TX_CHROMA_KEY_CHROMA_KEY_INPLACE (R300_TX_CHROMA_KEY_CHROMA_KEY_MASK << R300_TX_CHROMA_KEY_CHROMA_KEY_SHIFT)

/* border_color: rw32, reset unknown; AMD Radeon R3xx 3D Register Reference,
 * revision 1.0, p. 48 */
#define R300_TX_BORDER_COLOR_OFFSET                  0x45c0u /* established */
#define R300_TX_BORDER_COLOR_COUNT                   16
#define R300_TX_BORDER_COLOR_STRIDE                  4
#define R300_TX_BORDER_COLOR_BORDER_COLOR_SHIFT      0 /* established */
#define R300_TX_BORDER_COLOR_BORDER_COLOR_MASK       0xffffffffu
#define R300_TX_BORDER_COLOR_BORDER_COLOR_INPLACE (R300_TX_BORDER_COLOR_BORDER_COLOR_MASK << R300_TX_BORDER_COLOR_BORDER_COLOR_SHIFT)

#endif /* R300_TX_GEN_H */
