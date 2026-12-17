/* generated from devices/us/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 41dd6eedf8e038f881f77a65c05d640211ea96c0423a85214bde3e32b5987af2 */
/* fragment shader (unified shader) registers of the R300 and R350 3D engine */
#ifndef R300_US_GEN_H
#define R300_US_GEN_H

#include <stdint.h>


/* config: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference, revision 1.0,
 * p. 66 */
#define R300_US_CONFIG_OFFSET                        0x4600u /* established */
#define R300_US_CONFIG_FIRST_TEX_SHIFT               3 /* established */
#define R300_US_CONFIG_FIRST_TEX_MASK                0x1u
#define R300_US_CONFIG_FIRST_TEX_INPLACE (R300_US_CONFIG_FIRST_TEX_MASK << R300_US_CONFIG_FIRST_TEX_SHIFT)
#define R300_US_CONFIG_NLEVEL_SHIFT                  0 /* established */
#define R300_US_CONFIG_NLEVEL_MASK                   0x7u
#define R300_US_CONFIG_NLEVEL_INPLACE (R300_US_CONFIG_NLEVEL_MASK << R300_US_CONFIG_NLEVEL_SHIFT)

/* pixsize: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 68 */
#define R300_US_PIXSIZE_OFFSET                       0x4604u /* established */
#define R300_US_PIXSIZE_PIX_SIZE_SHIFT               0 /* established */
#define R300_US_PIXSIZE_PIX_SIZE_MASK                0x1fu
#define R300_US_PIXSIZE_PIX_SIZE_INPLACE (R300_US_PIXSIZE_PIX_SIZE_MASK << R300_US_PIXSIZE_PIX_SIZE_SHIFT)

/* code_offset: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 66 */
#define R300_US_CODE_OFFSET_OFFSET                   0x4608u /* established */
#define R300_US_CODE_OFFSET_TEX_END_MSB_SHIFT        28 /* inferred */
#define R300_US_CODE_OFFSET_TEX_END_MSB_MASK         0xfu
#define R300_US_CODE_OFFSET_TEX_END_MSB_INPLACE (R300_US_CODE_OFFSET_TEX_END_MSB_MASK << R300_US_CODE_OFFSET_TEX_END_MSB_SHIFT)
#define R300_US_CODE_OFFSET_TEX_OFFSET_MSB_SHIFT     24 /* inferred */
#define R300_US_CODE_OFFSET_TEX_OFFSET_MSB_MASK      0xfu
#define R300_US_CODE_OFFSET_TEX_OFFSET_MSB_INPLACE (R300_US_CODE_OFFSET_TEX_OFFSET_MSB_MASK << R300_US_CODE_OFFSET_TEX_OFFSET_MSB_SHIFT)
#define R300_US_CODE_OFFSET_TEX_SIZE_SHIFT           18 /* established */
#define R300_US_CODE_OFFSET_TEX_SIZE_MASK            0x3fu
#define R300_US_CODE_OFFSET_TEX_SIZE_INPLACE (R300_US_CODE_OFFSET_TEX_SIZE_MASK << R300_US_CODE_OFFSET_TEX_SIZE_SHIFT)
#define R300_US_CODE_OFFSET_TEX_OFFSET_SHIFT         13 /* established */
#define R300_US_CODE_OFFSET_TEX_OFFSET_MASK          0x1fu
#define R300_US_CODE_OFFSET_TEX_OFFSET_INPLACE (R300_US_CODE_OFFSET_TEX_OFFSET_MASK << R300_US_CODE_OFFSET_TEX_OFFSET_SHIFT)
#define R300_US_CODE_OFFSET_ALU_SIZE_SHIFT           6 /* established */
#define R300_US_CODE_OFFSET_ALU_SIZE_MASK            0x7fu
#define R300_US_CODE_OFFSET_ALU_SIZE_INPLACE (R300_US_CODE_OFFSET_ALU_SIZE_MASK << R300_US_CODE_OFFSET_ALU_SIZE_SHIFT)
#define R300_US_CODE_OFFSET_ALU_OFFSET_SHIFT         0 /* established */
#define R300_US_CODE_OFFSET_ALU_OFFSET_MASK          0x3fu
#define R300_US_CODE_OFFSET_ALU_OFFSET_INPLACE (R300_US_CODE_OFFSET_ALU_OFFSET_MASK << R300_US_CODE_OFFSET_ALU_OFFSET_SHIFT)

/* code_addr: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 66 */
#define R300_US_CODE_ADDR_OFFSET                     0x4610u /* established */
#define R300_US_CODE_ADDR_COUNT                      4
#define R300_US_CODE_ADDR_STRIDE                     4
#define R300_US_CODE_ADDR_TEX_SIZE_MSB_SHIFT         28 /* inferred */
#define R300_US_CODE_ADDR_TEX_SIZE_MSB_MASK          0xfu
#define R300_US_CODE_ADDR_TEX_SIZE_MSB_INPLACE (R300_US_CODE_ADDR_TEX_SIZE_MSB_MASK << R300_US_CODE_ADDR_TEX_SIZE_MSB_SHIFT)
#define R300_US_CODE_ADDR_TEX_START_MSB_SHIFT        24 /* inferred */
#define R300_US_CODE_ADDR_TEX_START_MSB_MASK         0xfu
#define R300_US_CODE_ADDR_TEX_START_MSB_INPLACE (R300_US_CODE_ADDR_TEX_START_MSB_MASK << R300_US_CODE_ADDR_TEX_START_MSB_SHIFT)
#define R300_US_CODE_ADDR_W_OUT_SHIFT                23 /* established */
#define R300_US_CODE_ADDR_W_OUT_MASK                 0x1u
#define R300_US_CODE_ADDR_W_OUT_INPLACE (R300_US_CODE_ADDR_W_OUT_MASK << R300_US_CODE_ADDR_W_OUT_SHIFT)
#define R300_US_CODE_ADDR_RGBA_OUT_SHIFT             22 /* established */
#define R300_US_CODE_ADDR_RGBA_OUT_MASK              0x1u
#define R300_US_CODE_ADDR_RGBA_OUT_INPLACE (R300_US_CODE_ADDR_RGBA_OUT_MASK << R300_US_CODE_ADDR_RGBA_OUT_SHIFT)
#define R300_US_CODE_ADDR_TEX_SIZE_SHIFT             17 /* established */
#define R300_US_CODE_ADDR_TEX_SIZE_MASK              0x1fu
#define R300_US_CODE_ADDR_TEX_SIZE_INPLACE (R300_US_CODE_ADDR_TEX_SIZE_MASK << R300_US_CODE_ADDR_TEX_SIZE_SHIFT)
#define R300_US_CODE_ADDR_TEX_START_SHIFT            12 /* established */
#define R300_US_CODE_ADDR_TEX_START_MASK             0x1fu
#define R300_US_CODE_ADDR_TEX_START_INPLACE (R300_US_CODE_ADDR_TEX_START_MASK << R300_US_CODE_ADDR_TEX_START_SHIFT)
#define R300_US_CODE_ADDR_ALU_SIZE_SHIFT             6 /* established */
#define R300_US_CODE_ADDR_ALU_SIZE_MASK              0x3fu
#define R300_US_CODE_ADDR_ALU_SIZE_INPLACE (R300_US_CODE_ADDR_ALU_SIZE_MASK << R300_US_CODE_ADDR_ALU_SIZE_SHIFT)
#define R300_US_CODE_ADDR_ALU_START_SHIFT            0 /* established */
#define R300_US_CODE_ADDR_ALU_START_MASK             0x3fu
#define R300_US_CODE_ADDR_ALU_START_INPLACE (R300_US_CODE_ADDR_ALU_START_MASK << R300_US_CODE_ADDR_ALU_START_SHIFT)

/* tex_inst: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 68 */
#define R300_US_TEX_INST_OFFSET                      0x4620u /* established */
#define R300_US_TEX_INST_COUNT                       32
#define R300_US_TEX_INST_STRIDE                      4
#define R300_US_TEX_INST_DST_ADDR_MSB_SHIFT          20 /* inferred */
#define R300_US_TEX_INST_DST_ADDR_MSB_MASK           0x1u
#define R300_US_TEX_INST_DST_ADDR_MSB_INPLACE (R300_US_TEX_INST_DST_ADDR_MSB_MASK << R300_US_TEX_INST_DST_ADDR_MSB_SHIFT)
#define R300_US_TEX_INST_SRC_ADDR_MSB_SHIFT          19 /* inferred */
#define R300_US_TEX_INST_SRC_ADDR_MSB_MASK           0x1u
#define R300_US_TEX_INST_SRC_ADDR_MSB_INPLACE (R300_US_TEX_INST_SRC_ADDR_MSB_MASK << R300_US_TEX_INST_SRC_ADDR_MSB_SHIFT)
#define R300_US_TEX_INST_OMOD_SHIFT                  18 /* established */
#define R300_US_TEX_INST_OMOD_MASK                   0x1u
#define R300_US_TEX_INST_OMOD_INPLACE (R300_US_TEX_INST_OMOD_MASK << R300_US_TEX_INST_OMOD_SHIFT)
#define R300_US_TEX_INST_INST_SHIFT                  15 /* established */
#define R300_US_TEX_INST_INST_MASK                   0x7u
#define R300_US_TEX_INST_INST_INPLACE (R300_US_TEX_INST_INST_MASK << R300_US_TEX_INST_INST_SHIFT)
#define R300_US_TEX_INST_TEX_ID_SHIFT                11 /* established */
#define R300_US_TEX_INST_TEX_ID_MASK                 0xfu
#define R300_US_TEX_INST_TEX_ID_INPLACE (R300_US_TEX_INST_TEX_ID_MASK << R300_US_TEX_INST_TEX_ID_SHIFT)
#define R300_US_TEX_INST_DST_ADDR_SHIFT              6 /* established */
#define R300_US_TEX_INST_DST_ADDR_MASK               0x1fu
#define R300_US_TEX_INST_DST_ADDR_INPLACE (R300_US_TEX_INST_DST_ADDR_MASK << R300_US_TEX_INST_DST_ADDR_SHIFT)
#define R300_US_TEX_INST_SRC_ADDR_SHIFT              0 /* established */
#define R300_US_TEX_INST_SRC_ADDR_MASK               0x1fu
#define R300_US_TEX_INST_SRC_ADDR_INPLACE (R300_US_TEX_INST_SRC_ADDR_MASK << R300_US_TEX_INST_SRC_ADDR_SHIFT)

/*
 * Component C0 is stored in the least significant bits of the colour buffer
 * word, C3 in the most significant. For a 565, 1555, 4444 or 8888 buffer Mesa
 * writes C4_8 and the lanes C0 blue, C1 green, C2 red, C3 alpha.
 * software/linux-sn2/r300-formats.md section 4 has the lane order of every
 * colour format.
 */
/* out_fmt: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 67 */
#define R300_US_OUT_FMT_OFFSET                       0x46a4u /* established */
#define R300_US_OUT_FMT_COUNT                        4
#define R300_US_OUT_FMT_STRIDE                       4
#define R300_US_OUT_FMT_OUT_SIGN_SHIFT               16 /* established */
#define R300_US_OUT_FMT_OUT_SIGN_MASK                0xfu
#define R300_US_OUT_FMT_OUT_SIGN_INPLACE (R300_US_OUT_FMT_OUT_SIGN_MASK << R300_US_OUT_FMT_OUT_SIGN_SHIFT)
#define R300_US_OUT_FMT_C3_SEL_SHIFT                 14 /* established */
#define R300_US_OUT_FMT_C3_SEL_MASK                  0x3u
#define R300_US_OUT_FMT_C3_SEL_INPLACE (R300_US_OUT_FMT_C3_SEL_MASK << R300_US_OUT_FMT_C3_SEL_SHIFT)
#define R300_US_OUT_FMT_C3_SEL_ALPHA                 0 /* established */
#define R300_US_OUT_FMT_C3_SEL_RED                   1 /* established */
#define R300_US_OUT_FMT_C3_SEL_GREEN                 2 /* established */
#define R300_US_OUT_FMT_C3_SEL_BLUE                  3 /* established */
#define R300_US_OUT_FMT_C2_SEL_SHIFT                 12 /* established */
#define R300_US_OUT_FMT_C2_SEL_MASK                  0x3u
#define R300_US_OUT_FMT_C2_SEL_INPLACE (R300_US_OUT_FMT_C2_SEL_MASK << R300_US_OUT_FMT_C2_SEL_SHIFT)
#define R300_US_OUT_FMT_C2_SEL_ALPHA                 0 /* established */
#define R300_US_OUT_FMT_C2_SEL_RED                   1 /* established */
#define R300_US_OUT_FMT_C2_SEL_GREEN                 2 /* established */
#define R300_US_OUT_FMT_C2_SEL_BLUE                  3 /* established */
#define R300_US_OUT_FMT_C1_SEL_SHIFT                 10 /* established */
#define R300_US_OUT_FMT_C1_SEL_MASK                  0x3u
#define R300_US_OUT_FMT_C1_SEL_INPLACE (R300_US_OUT_FMT_C1_SEL_MASK << R300_US_OUT_FMT_C1_SEL_SHIFT)
#define R300_US_OUT_FMT_C1_SEL_ALPHA                 0 /* established */
#define R300_US_OUT_FMT_C1_SEL_RED                   1 /* established */
#define R300_US_OUT_FMT_C1_SEL_GREEN                 2 /* established */
#define R300_US_OUT_FMT_C1_SEL_BLUE                  3 /* established */
#define R300_US_OUT_FMT_C0_SEL_SHIFT                 8 /* established */
#define R300_US_OUT_FMT_C0_SEL_MASK                  0x3u
#define R300_US_OUT_FMT_C0_SEL_INPLACE (R300_US_OUT_FMT_C0_SEL_MASK << R300_US_OUT_FMT_C0_SEL_SHIFT)
#define R300_US_OUT_FMT_C0_SEL_ALPHA                 0 /* established */
#define R300_US_OUT_FMT_C0_SEL_RED                   1 /* established */
#define R300_US_OUT_FMT_C0_SEL_GREEN                 2 /* established */
#define R300_US_OUT_FMT_C0_SEL_BLUE                  3 /* established */
#define R300_US_OUT_FMT_OUT_FMT_SHIFT                0 /* established */
#define R300_US_OUT_FMT_OUT_FMT_MASK                 0x1fu
#define R300_US_OUT_FMT_OUT_FMT_INPLACE (R300_US_OUT_FMT_OUT_FMT_MASK << R300_US_OUT_FMT_OUT_FMT_SHIFT)
#define R300_US_OUT_FMT_OUT_FMT_C4_8                 0 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C4_10                1 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C4_10_GAMMA          2 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_16                 3 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C2_16                4 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C4_16                5 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_16_MPEG            6 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C2_16_MPEG           7 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C2_4                 8 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_3_3_2              9 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_6_5_6              10 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_11_11_10           11 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_10_11_11           12 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_2_10_10_10         13 /* established */
#define R300_US_OUT_FMT_OUT_FMT_UNUSED               15 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_16_FP              16 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C2_16_FP             17 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C4_16_FP             18 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C_32_FP              19 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C2_32_FP             20 /* established */
#define R300_US_OUT_FMT_OUT_FMT_C4_32_FP             21 /* established */

/* w_fmt: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference, revision 1.0,
 * p. 69 */
#define R300_US_W_FMT_OFFSET                         0x46b4u /* established */
#define R300_US_W_FMT_W_SRC_SHIFT                    2 /* established */
#define R300_US_W_FMT_W_SRC_MASK                     0x1u
#define R300_US_W_FMT_W_SRC_INPLACE (R300_US_W_FMT_W_SRC_MASK << R300_US_W_FMT_W_SRC_SHIFT)
#define R300_US_W_FMT_W_FMT_SHIFT                    0 /* established */
#define R300_US_W_FMT_W_FMT_MASK                     0x3u
#define R300_US_W_FMT_W_FMT_INPLACE (R300_US_W_FMT_W_FMT_MASK << R300_US_W_FMT_W_FMT_SHIFT)

/*
 * R420 only. Selects which 64 ALU and 32 texture instruction slots the US_ALU_*
 * and US_TEX_INST registers address, so a program of up to 512 ALU and 512
 * texture instructions is written through the same 64 and 32 register slots.
 * Bit 4 turns on the R390 mode (512 ALU instructions and 64 temporaries); Mesa
 * writes it with the bank number in bits 3:0 for a program that needs the mode
 * and 0 otherwise.
 */
/* code_bank: rw32, reset unknown; Mesa 26.2.4 r300 driver, r300_reg.h
 * (R400_US_CODE_BANK) and r300_emit_fs; Linux radeon drm driver, reg_srcs/r420
 */
#define R300_US_CODE_BANK_OFFSET                     0x46b8u /* inferred */
#define R300_US_CODE_BANK_R390_MODE_ENABLE_SHIFT     4 /* inferred */
#define R300_US_CODE_BANK_R390_MODE_ENABLE_MASK      0x1u
#define R300_US_CODE_BANK_R390_MODE_ENABLE_INPLACE (R300_US_CODE_BANK_R390_MODE_ENABLE_MASK << R300_US_CODE_BANK_R390_MODE_ENABLE_SHIFT)
#define R300_US_CODE_BANK_BANK_SHIFT                 0 /* inferred */
#define R300_US_CODE_BANK_BANK_MASK                  0xfu
#define R300_US_CODE_BANK_BANK_INPLACE (R300_US_CODE_BANK_BANK_MASK << R300_US_CODE_BANK_BANK_SHIFT)

/*
 * R420 only. The three high bits of each node's ALU start and size, and of the
 * program's ALU offset and size, so those values are nine bits wide with the
 * low six bits in US_CODE_OFFSET and US_CODE_ADDR_n. Mesa writes 0 for a
 * program that does not use the R390 mode, because the register affects shaders
 * even then.
 */
/* code_ext: rw32, reset unknown; Mesa 26.2.4 r300 driver, r300_reg.h
 * (R400_US_CODE_EXT) and r300BuildFragmentProgramHwCode */
#define R300_US_CODE_EXT_OFFSET                      0x46bcu /* inferred */
#define R300_US_CODE_EXT_ALU_SIZE3_MSB_SHIFT         27 /* inferred */
#define R300_US_CODE_EXT_ALU_SIZE3_MSB_MASK          0x7u
#define R300_US_CODE_EXT_ALU_SIZE3_MSB_INPLACE (R300_US_CODE_EXT_ALU_SIZE3_MSB_MASK << R300_US_CODE_EXT_ALU_SIZE3_MSB_SHIFT)
#define R300_US_CODE_EXT_ALU_START3_MSB_SHIFT        24 /* inferred */
#define R300_US_CODE_EXT_ALU_START3_MSB_MASK         0x7u
#define R300_US_CODE_EXT_ALU_START3_MSB_INPLACE (R300_US_CODE_EXT_ALU_START3_MSB_MASK << R300_US_CODE_EXT_ALU_START3_MSB_SHIFT)
#define R300_US_CODE_EXT_ALU_SIZE2_MSB_SHIFT         21 /* inferred */
#define R300_US_CODE_EXT_ALU_SIZE2_MSB_MASK          0x7u
#define R300_US_CODE_EXT_ALU_SIZE2_MSB_INPLACE (R300_US_CODE_EXT_ALU_SIZE2_MSB_MASK << R300_US_CODE_EXT_ALU_SIZE2_MSB_SHIFT)
#define R300_US_CODE_EXT_ALU_START2_MSB_SHIFT        18 /* inferred */
#define R300_US_CODE_EXT_ALU_START2_MSB_MASK         0x7u
#define R300_US_CODE_EXT_ALU_START2_MSB_INPLACE (R300_US_CODE_EXT_ALU_START2_MSB_MASK << R300_US_CODE_EXT_ALU_START2_MSB_SHIFT)
#define R300_US_CODE_EXT_ALU_SIZE1_MSB_SHIFT         15 /* inferred */
#define R300_US_CODE_EXT_ALU_SIZE1_MSB_MASK          0x7u
#define R300_US_CODE_EXT_ALU_SIZE1_MSB_INPLACE (R300_US_CODE_EXT_ALU_SIZE1_MSB_MASK << R300_US_CODE_EXT_ALU_SIZE1_MSB_SHIFT)
#define R300_US_CODE_EXT_ALU_START1_MSB_SHIFT        12 /* inferred */
#define R300_US_CODE_EXT_ALU_START1_MSB_MASK         0x7u
#define R300_US_CODE_EXT_ALU_START1_MSB_INPLACE (R300_US_CODE_EXT_ALU_START1_MSB_MASK << R300_US_CODE_EXT_ALU_START1_MSB_SHIFT)
#define R300_US_CODE_EXT_ALU_SIZE0_MSB_SHIFT         9 /* inferred */
#define R300_US_CODE_EXT_ALU_SIZE0_MSB_MASK          0x7u
#define R300_US_CODE_EXT_ALU_SIZE0_MSB_INPLACE (R300_US_CODE_EXT_ALU_SIZE0_MSB_MASK << R300_US_CODE_EXT_ALU_SIZE0_MSB_SHIFT)
#define R300_US_CODE_EXT_ALU_START0_MSB_SHIFT        6 /* inferred */
#define R300_US_CODE_EXT_ALU_START0_MSB_MASK         0x7u
#define R300_US_CODE_EXT_ALU_START0_MSB_INPLACE (R300_US_CODE_EXT_ALU_START0_MSB_MASK << R300_US_CODE_EXT_ALU_START0_MSB_SHIFT)
#define R300_US_CODE_EXT_ALU_SIZE_MSB_SHIFT          3 /* inferred */
#define R300_US_CODE_EXT_ALU_SIZE_MSB_MASK           0x7u
#define R300_US_CODE_EXT_ALU_SIZE_MSB_INPLACE (R300_US_CODE_EXT_ALU_SIZE_MSB_MASK << R300_US_CODE_EXT_ALU_SIZE_MSB_SHIFT)
#define R300_US_CODE_EXT_ALU_OFFSET_MSB_SHIFT        0 /* inferred */
#define R300_US_CODE_EXT_ALU_OFFSET_MSB_MASK         0x7u
#define R300_US_CODE_EXT_ALU_OFFSET_MSB_INPLACE (R300_US_CODE_EXT_ALU_OFFSET_MSB_MASK << R300_US_CODE_EXT_ALU_OFFSET_MSB_SHIFT)

/* alu_rgb_addr: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference,
 * revision 1.0, p. 61 */
#define R300_US_ALU_RGB_ADDR_OFFSET                  0x46c0u /* established */
#define R300_US_ALU_RGB_ADDR_COUNT                   64
#define R300_US_ALU_RGB_ADDR_STRIDE                  4
#define R300_US_ALU_RGB_ADDR_TARGET_SHIFT            29 /* established */
#define R300_US_ALU_RGB_ADDR_TARGET_MASK             0x3u
#define R300_US_ALU_RGB_ADDR_TARGET_INPLACE (R300_US_ALU_RGB_ADDR_TARGET_MASK << R300_US_ALU_RGB_ADDR_TARGET_SHIFT)
#define R300_US_ALU_RGB_ADDR_OMASK_SHIFT             26 /* established */
#define R300_US_ALU_RGB_ADDR_OMASK_MASK              0x7u
#define R300_US_ALU_RGB_ADDR_OMASK_INPLACE (R300_US_ALU_RGB_ADDR_OMASK_MASK << R300_US_ALU_RGB_ADDR_OMASK_SHIFT)
#define R300_US_ALU_RGB_ADDR_WMASK_SHIFT             23 /* established */
#define R300_US_ALU_RGB_ADDR_WMASK_MASK              0x7u
#define R300_US_ALU_RGB_ADDR_WMASK_INPLACE (R300_US_ALU_RGB_ADDR_WMASK_MASK << R300_US_ALU_RGB_ADDR_WMASK_SHIFT)
#define R300_US_ALU_RGB_ADDR_ADDRD_SHIFT             18 /* established */
#define R300_US_ALU_RGB_ADDR_ADDRD_MASK              0x1fu
#define R300_US_ALU_RGB_ADDR_ADDRD_INPLACE (R300_US_ALU_RGB_ADDR_ADDRD_MASK << R300_US_ALU_RGB_ADDR_ADDRD_SHIFT)
#define R300_US_ALU_RGB_ADDR_ADDR2_SHIFT             12 /* established */
#define R300_US_ALU_RGB_ADDR_ADDR2_MASK              0x3fu
#define R300_US_ALU_RGB_ADDR_ADDR2_INPLACE (R300_US_ALU_RGB_ADDR_ADDR2_MASK << R300_US_ALU_RGB_ADDR_ADDR2_SHIFT)
#define R300_US_ALU_RGB_ADDR_ADDR1_SHIFT             6 /* established */
#define R300_US_ALU_RGB_ADDR_ADDR1_MASK              0x3fu
#define R300_US_ALU_RGB_ADDR_ADDR1_INPLACE (R300_US_ALU_RGB_ADDR_ADDR1_MASK << R300_US_ALU_RGB_ADDR_ADDR1_SHIFT)
#define R300_US_ALU_RGB_ADDR_ADDR0_SHIFT             0 /* established */
#define R300_US_ALU_RGB_ADDR_ADDR0_MASK              0x3fu
#define R300_US_ALU_RGB_ADDR_ADDR0_INPLACE (R300_US_ALU_RGB_ADDR_ADDR0_MASK << R300_US_ALU_RGB_ADDR_ADDR0_SHIFT)

/* alu_alpha_addr: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference,
 * revision 1.0, p. 58 */
#define R300_US_ALU_ALPHA_ADDR_OFFSET                0x47c0u /* established */
#define R300_US_ALU_ALPHA_ADDR_COUNT                 64
#define R300_US_ALU_ALPHA_ADDR_STRIDE                4
#define R300_US_ALU_ALPHA_ADDR_STAT_WE_SHIFT         28 /* established */
#define R300_US_ALU_ALPHA_ADDR_STAT_WE_MASK          0xfu
#define R300_US_ALU_ALPHA_ADDR_STAT_WE_INPLACE (R300_US_ALU_ALPHA_ADDR_STAT_WE_MASK << R300_US_ALU_ALPHA_ADDR_STAT_WE_SHIFT)
#define R300_US_ALU_ALPHA_ADDR_OMASK_W_SHIFT         27 /* established */
#define R300_US_ALU_ALPHA_ADDR_OMASK_W_MASK          0x1u
#define R300_US_ALU_ALPHA_ADDR_OMASK_W_INPLACE (R300_US_ALU_ALPHA_ADDR_OMASK_W_MASK << R300_US_ALU_ALPHA_ADDR_OMASK_W_SHIFT)
#define R300_US_ALU_ALPHA_ADDR_TARGET_SHIFT          25 /* established */
#define R300_US_ALU_ALPHA_ADDR_TARGET_MASK           0x3u
#define R300_US_ALU_ALPHA_ADDR_TARGET_INPLACE (R300_US_ALU_ALPHA_ADDR_TARGET_MASK << R300_US_ALU_ALPHA_ADDR_TARGET_SHIFT)
#define R300_US_ALU_ALPHA_ADDR_OMASK_SHIFT           24 /* established */
#define R300_US_ALU_ALPHA_ADDR_OMASK_MASK            0x1u
#define R300_US_ALU_ALPHA_ADDR_OMASK_INPLACE (R300_US_ALU_ALPHA_ADDR_OMASK_MASK << R300_US_ALU_ALPHA_ADDR_OMASK_SHIFT)
#define R300_US_ALU_ALPHA_ADDR_WMASK_SHIFT           23 /* established */
#define R300_US_ALU_ALPHA_ADDR_WMASK_MASK            0x1u
#define R300_US_ALU_ALPHA_ADDR_WMASK_INPLACE (R300_US_ALU_ALPHA_ADDR_WMASK_MASK << R300_US_ALU_ALPHA_ADDR_WMASK_SHIFT)
#define R300_US_ALU_ALPHA_ADDR_ADDRD_SHIFT           18 /* established */
#define R300_US_ALU_ALPHA_ADDR_ADDRD_MASK            0x1fu
#define R300_US_ALU_ALPHA_ADDR_ADDRD_INPLACE (R300_US_ALU_ALPHA_ADDR_ADDRD_MASK << R300_US_ALU_ALPHA_ADDR_ADDRD_SHIFT)
#define R300_US_ALU_ALPHA_ADDR_ADDR2_SHIFT           12 /* established */
#define R300_US_ALU_ALPHA_ADDR_ADDR2_MASK            0x3fu
#define R300_US_ALU_ALPHA_ADDR_ADDR2_INPLACE (R300_US_ALU_ALPHA_ADDR_ADDR2_MASK << R300_US_ALU_ALPHA_ADDR_ADDR2_SHIFT)
#define R300_US_ALU_ALPHA_ADDR_ADDR1_SHIFT           6 /* established */
#define R300_US_ALU_ALPHA_ADDR_ADDR1_MASK            0x3fu
#define R300_US_ALU_ALPHA_ADDR_ADDR1_INPLACE (R300_US_ALU_ALPHA_ADDR_ADDR1_MASK << R300_US_ALU_ALPHA_ADDR_ADDR1_SHIFT)
#define R300_US_ALU_ALPHA_ADDR_ADDR0_SHIFT           0 /* established */
#define R300_US_ALU_ALPHA_ADDR_ADDR0_MASK            0x3fu
#define R300_US_ALU_ALPHA_ADDR_ADDR0_INPLACE (R300_US_ALU_ALPHA_ADDR_ADDR0_MASK << R300_US_ALU_ALPHA_ADDR_ADDR0_SHIFT)

/* alu_rgb_inst: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference,
 * revision 1.0, p. 62 */
#define R300_US_ALU_RGB_INST_OFFSET                  0x48c0u /* established */
#define R300_US_ALU_RGB_INST_COUNT                   64
#define R300_US_ALU_RGB_INST_STRIDE                  4
#define R300_US_ALU_RGB_INST_NOP_SHIFT               31 /* established */
#define R300_US_ALU_RGB_INST_NOP_MASK                0x1u
#define R300_US_ALU_RGB_INST_NOP_INPLACE (R300_US_ALU_RGB_INST_NOP_MASK << R300_US_ALU_RGB_INST_NOP_SHIFT)
#define R300_US_ALU_RGB_INST_CLAMP_SHIFT             30 /* established */
#define R300_US_ALU_RGB_INST_CLAMP_MASK              0x1u
#define R300_US_ALU_RGB_INST_CLAMP_INPLACE (R300_US_ALU_RGB_INST_CLAMP_MASK << R300_US_ALU_RGB_INST_CLAMP_SHIFT)
#define R300_US_ALU_RGB_INST_OMOD_SHIFT              27 /* established */
#define R300_US_ALU_RGB_INST_OMOD_MASK               0x7u
#define R300_US_ALU_RGB_INST_OMOD_INPLACE (R300_US_ALU_RGB_INST_OMOD_MASK << R300_US_ALU_RGB_INST_OMOD_SHIFT)
#define R300_US_ALU_RGB_INST_OP_SHIFT                23 /* established */
#define R300_US_ALU_RGB_INST_OP_MASK                 0xfu
#define R300_US_ALU_RGB_INST_OP_INPLACE (R300_US_ALU_RGB_INST_OP_MASK << R300_US_ALU_RGB_INST_OP_SHIFT)
#define R300_US_ALU_RGB_INST_SRCP_OP_SHIFT           21 /* established */
#define R300_US_ALU_RGB_INST_SRCP_OP_MASK            0x3u
#define R300_US_ALU_RGB_INST_SRCP_OP_INPLACE (R300_US_ALU_RGB_INST_SRCP_OP_MASK << R300_US_ALU_RGB_INST_SRCP_OP_SHIFT)
#define R300_US_ALU_RGB_INST_MOD_C_SHIFT             19 /* established */
#define R300_US_ALU_RGB_INST_MOD_C_MASK              0x3u
#define R300_US_ALU_RGB_INST_MOD_C_INPLACE (R300_US_ALU_RGB_INST_MOD_C_MASK << R300_US_ALU_RGB_INST_MOD_C_SHIFT)
#define R300_US_ALU_RGB_INST_SEL_C_SHIFT             14 /* established */
#define R300_US_ALU_RGB_INST_SEL_C_MASK              0x1fu
#define R300_US_ALU_RGB_INST_SEL_C_INPLACE (R300_US_ALU_RGB_INST_SEL_C_MASK << R300_US_ALU_RGB_INST_SEL_C_SHIFT)
#define R300_US_ALU_RGB_INST_MOD_B_SHIFT             12 /* established */
#define R300_US_ALU_RGB_INST_MOD_B_MASK              0x3u
#define R300_US_ALU_RGB_INST_MOD_B_INPLACE (R300_US_ALU_RGB_INST_MOD_B_MASK << R300_US_ALU_RGB_INST_MOD_B_SHIFT)
#define R300_US_ALU_RGB_INST_SEL_B_SHIFT             7 /* established */
#define R300_US_ALU_RGB_INST_SEL_B_MASK              0x1fu
#define R300_US_ALU_RGB_INST_SEL_B_INPLACE (R300_US_ALU_RGB_INST_SEL_B_MASK << R300_US_ALU_RGB_INST_SEL_B_SHIFT)
#define R300_US_ALU_RGB_INST_MOD_A_SHIFT             5 /* established */
#define R300_US_ALU_RGB_INST_MOD_A_MASK              0x3u
#define R300_US_ALU_RGB_INST_MOD_A_INPLACE (R300_US_ALU_RGB_INST_MOD_A_MASK << R300_US_ALU_RGB_INST_MOD_A_SHIFT)
#define R300_US_ALU_RGB_INST_SEL_A_SHIFT             0 /* established */
#define R300_US_ALU_RGB_INST_SEL_A_MASK              0x1fu
#define R300_US_ALU_RGB_INST_SEL_A_INPLACE (R300_US_ALU_RGB_INST_SEL_A_MASK << R300_US_ALU_RGB_INST_SEL_A_SHIFT)

/* alu_alpha_inst: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference,
 * revision 1.0, p. 59 */
#define R300_US_ALU_ALPHA_INST_OFFSET                0x49c0u /* established */
#define R300_US_ALU_ALPHA_INST_COUNT                 64
#define R300_US_ALU_ALPHA_INST_STRIDE                4
#define R300_US_ALU_ALPHA_INST_CLAMP_SHIFT           30 /* established */
#define R300_US_ALU_ALPHA_INST_CLAMP_MASK            0x1u
#define R300_US_ALU_ALPHA_INST_CLAMP_INPLACE (R300_US_ALU_ALPHA_INST_CLAMP_MASK << R300_US_ALU_ALPHA_INST_CLAMP_SHIFT)
#define R300_US_ALU_ALPHA_INST_OMOD_SHIFT            27 /* established */
#define R300_US_ALU_ALPHA_INST_OMOD_MASK             0x7u
#define R300_US_ALU_ALPHA_INST_OMOD_INPLACE (R300_US_ALU_ALPHA_INST_OMOD_MASK << R300_US_ALU_ALPHA_INST_OMOD_SHIFT)
#define R300_US_ALU_ALPHA_INST_OP_SHIFT              23 /* established */
#define R300_US_ALU_ALPHA_INST_OP_MASK               0xfu
#define R300_US_ALU_ALPHA_INST_OP_INPLACE (R300_US_ALU_ALPHA_INST_OP_MASK << R300_US_ALU_ALPHA_INST_OP_SHIFT)
#define R300_US_ALU_ALPHA_INST_SRCP_OP_SHIFT         21 /* established */
#define R300_US_ALU_ALPHA_INST_SRCP_OP_MASK          0x3u
#define R300_US_ALU_ALPHA_INST_SRCP_OP_INPLACE (R300_US_ALU_ALPHA_INST_SRCP_OP_MASK << R300_US_ALU_ALPHA_INST_SRCP_OP_SHIFT)
#define R300_US_ALU_ALPHA_INST_MOD_C_SHIFT           19 /* established */
#define R300_US_ALU_ALPHA_INST_MOD_C_MASK            0x3u
#define R300_US_ALU_ALPHA_INST_MOD_C_INPLACE (R300_US_ALU_ALPHA_INST_MOD_C_MASK << R300_US_ALU_ALPHA_INST_MOD_C_SHIFT)
#define R300_US_ALU_ALPHA_INST_SEL_C_SHIFT           14 /* established */
#define R300_US_ALU_ALPHA_INST_SEL_C_MASK            0x1fu
#define R300_US_ALU_ALPHA_INST_SEL_C_INPLACE (R300_US_ALU_ALPHA_INST_SEL_C_MASK << R300_US_ALU_ALPHA_INST_SEL_C_SHIFT)
#define R300_US_ALU_ALPHA_INST_MOD_B_SHIFT           12 /* established */
#define R300_US_ALU_ALPHA_INST_MOD_B_MASK            0x3u
#define R300_US_ALU_ALPHA_INST_MOD_B_INPLACE (R300_US_ALU_ALPHA_INST_MOD_B_MASK << R300_US_ALU_ALPHA_INST_MOD_B_SHIFT)
#define R300_US_ALU_ALPHA_INST_SEL_B_SHIFT           7 /* established */
#define R300_US_ALU_ALPHA_INST_SEL_B_MASK            0x1fu
#define R300_US_ALU_ALPHA_INST_SEL_B_INPLACE (R300_US_ALU_ALPHA_INST_SEL_B_MASK << R300_US_ALU_ALPHA_INST_SEL_B_SHIFT)
#define R300_US_ALU_ALPHA_INST_MOD_A_SHIFT           5 /* established */
#define R300_US_ALU_ALPHA_INST_MOD_A_MASK            0x3u
#define R300_US_ALU_ALPHA_INST_MOD_A_INPLACE (R300_US_ALU_ALPHA_INST_MOD_A_MASK << R300_US_ALU_ALPHA_INST_MOD_A_SHIFT)
#define R300_US_ALU_ALPHA_INST_SEL_A_SHIFT           0 /* established */
#define R300_US_ALU_ALPHA_INST_SEL_A_MASK            0x1fu
#define R300_US_ALU_ALPHA_INST_SEL_A_INPLACE (R300_US_ALU_ALPHA_INST_SEL_A_MASK << R300_US_ALU_ALPHA_INST_SEL_A_SHIFT)

/*
 * R420 only. One word per ALU instruction slot of the selected bank: the sixth
 * bit of the three RGB and three alpha source addresses and of the two
 * destination addresses, which lets an instruction name temporaries 32 to 63.
 * Mesa writes it only in the R390 mode.
 */
/* alu_ext_addr: rw32, reset unknown; Mesa 26.2.4 r300 driver, r300_reg.h
 * (R400_US_ALU_EXT_ADDR_0 to 63) and emit_alu */
#define R300_US_ALU_EXT_ADDR_OFFSET                  0x4ac0u /* inferred */
#define R300_US_ALU_EXT_ADDR_COUNT                   64
#define R300_US_ALU_EXT_ADDR_STRIDE                  4
#define R300_US_ALU_EXT_ADDR_ALPHA_DST_MSB_SHIFT     7 /* inferred */
#define R300_US_ALU_EXT_ADDR_ALPHA_DST_MSB_MASK      0x1u
#define R300_US_ALU_EXT_ADDR_ALPHA_DST_MSB_INPLACE (R300_US_ALU_EXT_ADDR_ALPHA_DST_MSB_MASK << R300_US_ALU_EXT_ADDR_ALPHA_DST_MSB_SHIFT)
#define R300_US_ALU_EXT_ADDR_ALPHA_SRC2_MSB_SHIFT    6 /* inferred */
#define R300_US_ALU_EXT_ADDR_ALPHA_SRC2_MSB_MASK     0x1u
#define R300_US_ALU_EXT_ADDR_ALPHA_SRC2_MSB_INPLACE (R300_US_ALU_EXT_ADDR_ALPHA_SRC2_MSB_MASK << R300_US_ALU_EXT_ADDR_ALPHA_SRC2_MSB_SHIFT)
#define R300_US_ALU_EXT_ADDR_ALPHA_SRC1_MSB_SHIFT    5 /* inferred */
#define R300_US_ALU_EXT_ADDR_ALPHA_SRC1_MSB_MASK     0x1u
#define R300_US_ALU_EXT_ADDR_ALPHA_SRC1_MSB_INPLACE (R300_US_ALU_EXT_ADDR_ALPHA_SRC1_MSB_MASK << R300_US_ALU_EXT_ADDR_ALPHA_SRC1_MSB_SHIFT)
#define R300_US_ALU_EXT_ADDR_ALPHA_SRC0_MSB_SHIFT    4 /* inferred */
#define R300_US_ALU_EXT_ADDR_ALPHA_SRC0_MSB_MASK     0x1u
#define R300_US_ALU_EXT_ADDR_ALPHA_SRC0_MSB_INPLACE (R300_US_ALU_EXT_ADDR_ALPHA_SRC0_MSB_MASK << R300_US_ALU_EXT_ADDR_ALPHA_SRC0_MSB_SHIFT)
#define R300_US_ALU_EXT_ADDR_RGB_DST_MSB_SHIFT       3 /* inferred */
#define R300_US_ALU_EXT_ADDR_RGB_DST_MSB_MASK        0x1u
#define R300_US_ALU_EXT_ADDR_RGB_DST_MSB_INPLACE (R300_US_ALU_EXT_ADDR_RGB_DST_MSB_MASK << R300_US_ALU_EXT_ADDR_RGB_DST_MSB_SHIFT)
#define R300_US_ALU_EXT_ADDR_RGB_SRC2_MSB_SHIFT      2 /* inferred */
#define R300_US_ALU_EXT_ADDR_RGB_SRC2_MSB_MASK       0x1u
#define R300_US_ALU_EXT_ADDR_RGB_SRC2_MSB_INPLACE (R300_US_ALU_EXT_ADDR_RGB_SRC2_MSB_MASK << R300_US_ALU_EXT_ADDR_RGB_SRC2_MSB_SHIFT)
#define R300_US_ALU_EXT_ADDR_RGB_SRC1_MSB_SHIFT      1 /* inferred */
#define R300_US_ALU_EXT_ADDR_RGB_SRC1_MSB_MASK       0x1u
#define R300_US_ALU_EXT_ADDR_RGB_SRC1_MSB_INPLACE (R300_US_ALU_EXT_ADDR_RGB_SRC1_MSB_MASK << R300_US_ALU_EXT_ADDR_RGB_SRC1_MSB_SHIFT)
#define R300_US_ALU_EXT_ADDR_RGB_SRC0_MSB_SHIFT      0 /* inferred */
#define R300_US_ALU_EXT_ADDR_RGB_SRC0_MSB_MASK       0x1u
#define R300_US_ALU_EXT_ADDR_RGB_SRC0_MSB_INPLACE (R300_US_ALU_EXT_ADDR_RGB_SRC0_MSB_MASK << R300_US_ALU_EXT_ADDR_RGB_SRC0_MSB_SHIFT)

/* alu_const_r: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 70 */
#define R300_US_ALU_CONST_R_OFFSET                   0x4c00u /* established */
#define R300_US_ALU_CONST_R_COUNT                    32
#define R300_US_ALU_CONST_R_STRIDE                   16
#define R300_US_ALU_CONST_R_KR_SHIFT                 0 /* established */
#define R300_US_ALU_CONST_R_KR_MASK                  0xffffffu
#define R300_US_ALU_CONST_R_KR_INPLACE (R300_US_ALU_CONST_R_KR_MASK << R300_US_ALU_CONST_R_KR_SHIFT)

/* alu_const_g: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 69 */
#define R300_US_ALU_CONST_G_OFFSET                   0x4c04u /* established */
#define R300_US_ALU_CONST_G_COUNT                    32
#define R300_US_ALU_CONST_G_STRIDE                   16
#define R300_US_ALU_CONST_G_KG_SHIFT                 0 /* established */
#define R300_US_ALU_CONST_G_KG_MASK                  0xffffffu
#define R300_US_ALU_CONST_G_KG_INPLACE (R300_US_ALU_CONST_G_KG_MASK << R300_US_ALU_CONST_G_KG_SHIFT)

/* alu_const_b: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 69 */
#define R300_US_ALU_CONST_B_OFFSET                   0x4c08u /* established */
#define R300_US_ALU_CONST_B_COUNT                    32
#define R300_US_ALU_CONST_B_STRIDE                   16
#define R300_US_ALU_CONST_B_KB_SHIFT                 0 /* established */
#define R300_US_ALU_CONST_B_KB_MASK                  0xffffffu
#define R300_US_ALU_CONST_B_KB_INPLACE (R300_US_ALU_CONST_B_KB_MASK << R300_US_ALU_CONST_B_KB_SHIFT)

/* alu_const_a: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 69 */
#define R300_US_ALU_CONST_A_OFFSET                   0x4c0cu /* established */
#define R300_US_ALU_CONST_A_COUNT                    32
#define R300_US_ALU_CONST_A_STRIDE                   16
#define R300_US_ALU_CONST_A_KA_SHIFT                 0 /* established */
#define R300_US_ALU_CONST_A_KA_MASK                  0xffffffu
#define R300_US_ALU_CONST_A_KA_INPLACE (R300_US_ALU_CONST_A_KA_MASK << R300_US_ALU_CONST_A_KA_SHIFT)

#endif /* R300_US_GEN_H */
