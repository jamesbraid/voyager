/* generated from devices/pipes/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 b505ab8c19c2f9569f10c9f98fa965430cae0b97eaf31eb89dfa4409a0263cb7 */
/* per-pipe select and Z-buffer registers of the R3xx-class FireGL boards */
#ifndef VOYAGER_GEN_H
#define VOYAGER_GEN_H

#include <stdint.h>


/*
 * Destination pipe configuration. Linux sets the auto-configure bit with a
 * read-modify-write after it programs GB_TILE_CONFIG on the R300, R350 and
 * R420, and the kernel ring start writes it as a CP packet.
 */
/* dst_pipe_config: rw32, reset unknown; Linux radeon drm driver, r500_reg.h
 * (R300_DST_PIPE_CONFIG), r300_gpu_init and r420_pipes_init */
#define VOYAGER_DST_PIPE_CONFIG_OFFSET               0x170cu /* inferred */
#define VOYAGER_DST_PIPE_CONFIG_PIPE_AUTO_CONFIG_SHIFT 31 /* inferred */
#define VOYAGER_DST_PIPE_CONFIG_PIPE_AUTO_CONFIG_MASK 0x1u
#define VOYAGER_DST_PIPE_CONFIG_PIPE_AUTO_CONFIG_INPLACE (VOYAGER_DST_PIPE_CONFIG_PIPE_AUTO_CONFIG_MASK << VOYAGER_DST_PIPE_CONFIG_PIPE_AUTO_CONFIG_SHIFT)

/*
 * Z plane equation size. Chips from the RV350 on support 8x8 plane compression;
 * with compression off the mode must stay 4x4 so the setup unit and the Z
 * buffer agree. Mesa writes 0 in its hyper-Z state on every RV350-or-later
 * chip, which includes the R420. The Linux command checker accepts it only from
 * the RV350 on.
 */
/* gb_z_peq_config: rw32, reset 0x0; AMD Radeon R5xx Acceleration, revision 1.5,
 * p. 141 and 194; Mesa 26.2.4 r300 driver, r300_context_init */
#define VOYAGER_GB_Z_PEQ_CONFIG_OFFSET               0x4028u /* established */
#define VOYAGER_GB_Z_PEQ_CONFIG_Z_PEQ_SIZE_SHIFT     0 /* established */
#define VOYAGER_GB_Z_PEQ_CONFIG_Z_PEQ_SIZE_MASK      0x1u
#define VOYAGER_GB_Z_PEQ_CONFIG_Z_PEQ_SIZE_INPLACE (VOYAGER_GB_Z_PEQ_CONFIG_Z_PEQ_SIZE_MASK << VOYAGER_GB_Z_PEQ_CONFIG_Z_PEQ_SIZE_SHIFT)

/*
 * Pipe mapping and pipe count of the R420 and later. The guide is the R5xx
 * generation's; Linux reads bits 13:12 plus one as the pipe count on the R420
 * and nowhere else, so the register is graded inferred for the R420. MAX_PIPE
 * and BAD_PIPES are read-only and reflect fuses. Linux never writes it. The
 * guide's default for PIPE_MASK (none) and for BAD_PIPES (0xf, with a
 * contradicting description) leaves a fused four-pipe part's read-back value
 * unknown beyond MAX_PIPE.
 */
/* gb_pipe_select: rw32, reset 0x0; AMD Radeon R5xx Acceleration, revision 1.5,
 * p. 137 to 139 and 190 to 191; Linux radeon drm driver, r420_pipes_init */
#define VOYAGER_GB_PIPE_SELECT_OFFSET                0x402cu /* inferred */
#define VOYAGER_GB_PIPE_SELECT_CONFIG_PIPES_SHIFT    18 /* inferred */
#define VOYAGER_GB_PIPE_SELECT_CONFIG_PIPES_MASK     0x1u
#define VOYAGER_GB_PIPE_SELECT_CONFIG_PIPES_INPLACE (VOYAGER_GB_PIPE_SELECT_CONFIG_PIPES_MASK << VOYAGER_GB_PIPE_SELECT_CONFIG_PIPES_SHIFT)
#define VOYAGER_GB_PIPE_SELECT_BAD_PIPES_SHIFT       14 /* inferred */
#define VOYAGER_GB_PIPE_SELECT_BAD_PIPES_MASK        0xfu
#define VOYAGER_GB_PIPE_SELECT_BAD_PIPES_INPLACE (VOYAGER_GB_PIPE_SELECT_BAD_PIPES_MASK << VOYAGER_GB_PIPE_SELECT_BAD_PIPES_SHIFT)
#define VOYAGER_GB_PIPE_SELECT_MAX_PIPE_SHIFT        12 /* inferred */
#define VOYAGER_GB_PIPE_SELECT_MAX_PIPE_MASK         0x3u
#define VOYAGER_GB_PIPE_SELECT_MAX_PIPE_INPLACE (VOYAGER_GB_PIPE_SELECT_MAX_PIPE_MASK << VOYAGER_GB_PIPE_SELECT_MAX_PIPE_SHIFT)
#define VOYAGER_GB_PIPE_SELECT_PIPE_MASK_SHIFT       8 /* inferred */
#define VOYAGER_GB_PIPE_SELECT_PIPE_MASK_MASK        0xfu
#define VOYAGER_GB_PIPE_SELECT_PIPE_MASK_INPLACE (VOYAGER_GB_PIPE_SELECT_PIPE_MASK_MASK << VOYAGER_GB_PIPE_SELECT_PIPE_MASK_SHIFT)
#define VOYAGER_GB_PIPE_SELECT_PIPE3_ID_SHIFT        6 /* inferred */
#define VOYAGER_GB_PIPE_SELECT_PIPE3_ID_MASK         0x3u
#define VOYAGER_GB_PIPE_SELECT_PIPE3_ID_INPLACE (VOYAGER_GB_PIPE_SELECT_PIPE3_ID_MASK << VOYAGER_GB_PIPE_SELECT_PIPE3_ID_SHIFT)
#define VOYAGER_GB_PIPE_SELECT_PIPE2_ID_SHIFT        4 /* inferred */
#define VOYAGER_GB_PIPE_SELECT_PIPE2_ID_MASK         0x3u
#define VOYAGER_GB_PIPE_SELECT_PIPE2_ID_INPLACE (VOYAGER_GB_PIPE_SELECT_PIPE2_ID_MASK << VOYAGER_GB_PIPE_SELECT_PIPE2_ID_SHIFT)
#define VOYAGER_GB_PIPE_SELECT_PIPE1_ID_SHIFT        2 /* inferred */
#define VOYAGER_GB_PIPE_SELECT_PIPE1_ID_MASK         0x3u
#define VOYAGER_GB_PIPE_SELECT_PIPE1_ID_INPLACE (VOYAGER_GB_PIPE_SELECT_PIPE1_ID_MASK << VOYAGER_GB_PIPE_SELECT_PIPE1_ID_SHIFT)
#define VOYAGER_GB_PIPE_SELECT_PIPE0_ID_SHIFT        0 /* inferred */
#define VOYAGER_GB_PIPE_SELECT_PIPE0_ID_MASK         0x3u
#define VOYAGER_GB_PIPE_SELECT_PIPE0_ID_INPLACE (VOYAGER_GB_PIPE_SELECT_PIPE0_ID_MASK << VOYAGER_GB_PIPE_SELECT_PIPE0_ID_SHIFT)

/*
 * Selects the pixel pipes that receive register writes. On the R300 and R350
 * bit 0 is pipe 0 and bit 3 is pipe 1 (AMD R3xx p. 45; Mesa selects pipe 1 with
 * 1 << 3 there). On the R420 each bit is the logical pipe of the same number,
 * so 0xf reaches all four (AMD R5xx p. 212; Mesa selects pipe n with 1 << n;
 * Linux writes (1 << pipes) - 1). The R4xx field names pipe1_r4xx and
 * pipe2_r4xx are the R420 reading of bits 1 and 2; bit 3 is pipe 3 there.
 */
/* su_reg_dest: rw32, reset 0xf; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 45 */
#define VOYAGER_SU_REG_DEST_OFFSET                   0x42c8u /* established */
#define VOYAGER_SU_REG_DEST_PIPE1_SHIFT              3 /* established */
#define VOYAGER_SU_REG_DEST_PIPE1_MASK               0x1u
#define VOYAGER_SU_REG_DEST_PIPE1_INPLACE (VOYAGER_SU_REG_DEST_PIPE1_MASK << VOYAGER_SU_REG_DEST_PIPE1_SHIFT)
#define VOYAGER_SU_REG_DEST_PIPE2_R4XX_SHIFT         2 /* inferred */
#define VOYAGER_SU_REG_DEST_PIPE2_R4XX_MASK          0x1u
#define VOYAGER_SU_REG_DEST_PIPE2_R4XX_INPLACE (VOYAGER_SU_REG_DEST_PIPE2_R4XX_MASK << VOYAGER_SU_REG_DEST_PIPE2_R4XX_SHIFT)
#define VOYAGER_SU_REG_DEST_PIPE1_R4XX_SHIFT         1 /* inferred */
#define VOYAGER_SU_REG_DEST_PIPE1_R4XX_MASK          0x1u
#define VOYAGER_SU_REG_DEST_PIPE1_R4XX_INPLACE (VOYAGER_SU_REG_DEST_PIPE1_R4XX_MASK << VOYAGER_SU_REG_DEST_PIPE1_R4XX_SHIFT)
#define VOYAGER_SU_REG_DEST_PIPE0_SHIFT              0 /* established */
#define VOYAGER_SU_REG_DEST_PIPE0_MASK               0x1u
#define VOYAGER_SU_REG_DEST_PIPE0_INPLACE (VOYAGER_SU_REG_DEST_PIPE0_MASK << VOYAGER_SU_REG_DEST_PIPE0_SHIFT)

/*
 * Z buffer bandwidth control. Hierarchical Z, compressed Z and the fast fill
 * are switched on and off here; the Linux command checker refuses a stream that
 * sets bits 0 to 4 unless the process owns Hyper-Z. ZB_CB_CLEAR makes the Z
 * buffer cache write whole 32-byte lines without reading them first, so the Z
 * unit can clear part of a colour buffer.
 */
/* zb_bw_cntl: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference, revision
 * 1.0, p. 92 */
#define VOYAGER_ZB_BW_CNTL_OFFSET                    0x4f1cu /* established */
/* established */
#define VOYAGER_ZB_BW_CNTL_FORCE_COMPRESSED_STENCIL_VALUE_SHIFT 6
#define VOYAGER_ZB_BW_CNTL_FORCE_COMPRESSED_STENCIL_VALUE_MASK 0x1u
#define VOYAGER_ZB_BW_CNTL_FORCE_COMPRESSED_STENCIL_VALUE_INPLACE (VOYAGER_ZB_BW_CNTL_FORCE_COMPRESSED_STENCIL_VALUE_MASK << VOYAGER_ZB_BW_CNTL_FORCE_COMPRESSED_STENCIL_VALUE_SHIFT)
#define VOYAGER_ZB_BW_CNTL_ZB_CB_CLEAR_SHIFT         5 /* established */
#define VOYAGER_ZB_BW_CNTL_ZB_CB_CLEAR_MASK          0x1u
#define VOYAGER_ZB_BW_CNTL_ZB_CB_CLEAR_INPLACE (VOYAGER_ZB_BW_CNTL_ZB_CB_CLEAR_MASK << VOYAGER_ZB_BW_CNTL_ZB_CB_CLEAR_SHIFT)
#define VOYAGER_ZB_BW_CNTL_WR_COMP_ENABLE_SHIFT      4 /* established */
#define VOYAGER_ZB_BW_CNTL_WR_COMP_ENABLE_MASK       0x1u
#define VOYAGER_ZB_BW_CNTL_WR_COMP_ENABLE_INPLACE (VOYAGER_ZB_BW_CNTL_WR_COMP_ENABLE_MASK << VOYAGER_ZB_BW_CNTL_WR_COMP_ENABLE_SHIFT)
#define VOYAGER_ZB_BW_CNTL_RD_COMP_ENABLE_SHIFT      3 /* established */
#define VOYAGER_ZB_BW_CNTL_RD_COMP_ENABLE_MASK       0x1u
#define VOYAGER_ZB_BW_CNTL_RD_COMP_ENABLE_INPLACE (VOYAGER_ZB_BW_CNTL_RD_COMP_ENABLE_MASK << VOYAGER_ZB_BW_CNTL_RD_COMP_ENABLE_SHIFT)
#define VOYAGER_ZB_BW_CNTL_FAST_FILL_SHIFT           2 /* established */
#define VOYAGER_ZB_BW_CNTL_FAST_FILL_MASK            0x1u
#define VOYAGER_ZB_BW_CNTL_FAST_FILL_INPLACE (VOYAGER_ZB_BW_CNTL_FAST_FILL_MASK << VOYAGER_ZB_BW_CNTL_FAST_FILL_SHIFT)
#define VOYAGER_ZB_BW_CNTL_HIZ_MIN_SHIFT             1 /* established */
#define VOYAGER_ZB_BW_CNTL_HIZ_MIN_MASK              0x1u
#define VOYAGER_ZB_BW_CNTL_HIZ_MIN_INPLACE (VOYAGER_ZB_BW_CNTL_HIZ_MIN_MASK << VOYAGER_ZB_BW_CNTL_HIZ_MIN_SHIFT)
#define VOYAGER_ZB_BW_CNTL_HIZ_ENABLE_SHIFT          0 /* established */
#define VOYAGER_ZB_BW_CNTL_HIZ_ENABLE_MASK           0x1u
#define VOYAGER_ZB_BW_CNTL_HIZ_ENABLE_INPLACE (VOYAGER_ZB_BW_CNTL_HIZ_ENABLE_MASK << VOYAGER_ZB_BW_CNTL_HIZ_ENABLE_SHIFT)

/*
 * Base of the hierarchical Z RAM in each pipe, in dwords. The Z RAM address of
 * pixel (x, y) is the base in bits 16:3, plus the Y block index times the
 * pitch, plus the X block index. One dword holds an 8-bit Z value for each of
 * four 4x4 blocks.
 */
/* zb_hiz_offset: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference,
 * revision 1.0, p. 95 */
#define VOYAGER_ZB_HIZ_OFFSET_OFFSET                 0x4f44u /* established */
#define VOYAGER_ZB_HIZ_OFFSET_HIZ_OFFSET_SHIFT       2 /* established */
#define VOYAGER_ZB_HIZ_OFFSET_HIZ_OFFSET_MASK        0x7fffu
#define VOYAGER_ZB_HIZ_OFFSET_HIZ_OFFSET_INPLACE (VOYAGER_ZB_HIZ_OFFSET_HIZ_OFFSET_MASK << VOYAGER_ZB_HIZ_OFFSET_HIZ_OFFSET_SHIFT)

/*
 * Dword index for writes to the Z RAM data port. Each write to the data port
 * advances it by two dwords, because the data goes to both pipes.
 */
/* zb_hiz_wrindex: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference,
 * revision 1.0, p. 96 */
#define VOYAGER_ZB_HIZ_WRINDEX_OFFSET                0x4f48u /* established */
#define VOYAGER_ZB_HIZ_WRINDEX_INDEX_SHIFT           2 /* established */
#define VOYAGER_ZB_HIZ_WRINDEX_INDEX_MASK            0x7fffu
#define VOYAGER_ZB_HIZ_WRINDEX_INDEX_INPLACE (VOYAGER_ZB_HIZ_WRINDEX_INDEX_MASK << VOYAGER_ZB_HIZ_WRINDEX_INDEX_SHIFT)

/*
 * Z RAM data port. One write carries four 8-bit values for a 2x2 group of 4x4
 * blocks; the byte for block (X, Y) sits at bit 16 times X bit 2 plus 8 times Y
 * bit 2.
 */
/* zb_hiz_dword: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference,
 * revision 1.0, p. 95 */
#define VOYAGER_ZB_HIZ_DWORD_OFFSET                  0x4f4cu /* established */

/*
 * Dword index for reads of the Z RAM data port. Each read advances it by two
 * dwords.
 */
/* zb_hiz_rdindex: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference,
 * revision 1.0, p. 96 */
#define VOYAGER_ZB_HIZ_RDINDEX_OFFSET                0x4f50u /* established */
#define VOYAGER_ZB_HIZ_RDINDEX_INDEX_SHIFT           2 /* established */
#define VOYAGER_ZB_HIZ_RDINDEX_INDEX_MASK            0x7fffu
#define VOYAGER_ZB_HIZ_RDINDEX_INDEX_INPLACE (VOYAGER_ZB_HIZ_RDINDEX_INDEX_MASK << VOYAGER_ZB_HIZ_RDINDEX_INDEX_SHIFT)

/*
 * Row pitch of the hierarchical Z RAM, used with the base to address a block.
 */
/* zb_hiz_pitch: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference,
 * revision 1.0, p. 96 */
#define VOYAGER_ZB_HIZ_PITCH_OFFSET                  0x4f54u /* established */
#define VOYAGER_ZB_HIZ_PITCH_PITCH_SHIFT             4 /* established */
#define VOYAGER_ZB_HIZ_PITCH_PITCH_MASK              0x3ffu
#define VOYAGER_ZB_HIZ_PITCH_PITCH_INPLACE (VOYAGER_ZB_HIZ_PITCH_PITCH_MASK << VOYAGER_ZB_HIZ_PITCH_PITCH_SHIFT)

/*
 * Count of samples that passed the Z test since this register was last written.
 * A write sets the count to the value written. Each pipe keeps its own count.
 */
/* zb_zpass_data: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference,
 * revision 1.0, p. 97-98 */
#define VOYAGER_ZB_ZPASS_DATA_OFFSET                 0x4f58u /* established */

/*
 * Writing a dword address makes each selected pipe write its occlusion count to
 * memory at that address. A write that reaches both pipes makes both write to
 * the same address in no guaranteed order, so a driver selects one pipe at a
 * time.
 */
/* zb_zpass_addr: rw32, reset 0x0; AMD Radeon R3xx 3D Register Reference,
 * revision 1.0, p. 97 */
#define VOYAGER_ZB_ZPASS_ADDR_OFFSET                 0x4f5cu /* established */
#define VOYAGER_ZB_ZPASS_ADDR_ADDRESS_SHIFT          2 /* established */
#define VOYAGER_ZB_ZPASS_ADDR_ADDRESS_MASK           0x3fffffffu
#define VOYAGER_ZB_ZPASS_ADDR_ADDRESS_INPLACE (VOYAGER_ZB_ZPASS_ADDR_ADDRESS_MASK << VOYAGER_ZB_ZPASS_ADDR_ADDRESS_SHIFT)

#endif /* VOYAGER_GEN_H */
