/* generated from devices/pipes/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 b505ab8c19c2f9569f10c9f98fa965430cae0b97eaf31eb89dfa4409a0263cb7 */
/* per-pipe select and Z-buffer registers of the R3xx-class FireGL boards */
/* Names are R300_PIPES_*; name source: public (AMD Radeon R3xx 3D Register
 * Reference, revision 1.0). */
#ifndef HW_R300_PIPES_REGS_H
#define HW_R300_PIPES_REGS_H

#include "hw/core/registerfields.h"

REG32(R300_PIPES_DST_PIPE_CONFIG, 0x170c) /* inferred */
FIELD(R300_PIPES_DST_PIPE_CONFIG, PIPE_AUTO_CONFIG, 31, 1) /* inferred */

REG32(R300_PIPES_GB_Z_PEQ_CONFIG, 0x4028) /* established */
#define R300_PIPES_GB_Z_PEQ_CONFIG_RESET 0x0u /* inferred */
FIELD(R300_PIPES_GB_Z_PEQ_CONFIG, Z_PEQ_SIZE, 0, 1) /* established */

REG32(R300_PIPES_GB_PIPE_SELECT, 0x402c) /* inferred */
#define R300_PIPES_GB_PIPE_SELECT_RESET 0x0u /* unknown */
FIELD(R300_PIPES_GB_PIPE_SELECT, CONFIG_PIPES, 18, 1) /* inferred */
FIELD(R300_PIPES_GB_PIPE_SELECT, BAD_PIPES, 14, 4) /* inferred */
FIELD(R300_PIPES_GB_PIPE_SELECT, MAX_PIPE, 12, 2) /* inferred */
FIELD(R300_PIPES_GB_PIPE_SELECT, PIPE_MASK, 8, 4) /* inferred */
FIELD(R300_PIPES_GB_PIPE_SELECT, PIPE3_ID, 6, 2) /* inferred */
FIELD(R300_PIPES_GB_PIPE_SELECT, PIPE2_ID, 4, 2) /* inferred */
FIELD(R300_PIPES_GB_PIPE_SELECT, PIPE1_ID, 2, 2) /* inferred */
FIELD(R300_PIPES_GB_PIPE_SELECT, PIPE0_ID, 0, 2) /* inferred */

REG32(R300_PIPES_SU_REG_DEST, 0x42c8) /* established */
#define R300_PIPES_SU_REG_DEST_RESET 0xfu /* inferred */
FIELD(R300_PIPES_SU_REG_DEST, PIPE1, 3, 1) /* established */
FIELD(R300_PIPES_SU_REG_DEST, PIPE2_R4XX, 2, 1) /* inferred */
FIELD(R300_PIPES_SU_REG_DEST, PIPE1_R4XX, 1, 1) /* inferred */
FIELD(R300_PIPES_SU_REG_DEST, PIPE0, 0, 1) /* established */

REG32(R300_PIPES_ZB_BW_CNTL, 0x4f1c) /* established */
#define R300_PIPES_ZB_BW_CNTL_RESET 0x0u /* inferred */
/* established */
FIELD(R300_PIPES_ZB_BW_CNTL, FORCE_COMPRESSED_STENCIL_VALUE, 6, 1)
FIELD(R300_PIPES_ZB_BW_CNTL, ZB_CB_CLEAR, 5, 1) /* established */
FIELD(R300_PIPES_ZB_BW_CNTL, WR_COMP_ENABLE, 4, 1) /* established */
FIELD(R300_PIPES_ZB_BW_CNTL, RD_COMP_ENABLE, 3, 1) /* established */
FIELD(R300_PIPES_ZB_BW_CNTL, FAST_FILL, 2, 1) /* established */
FIELD(R300_PIPES_ZB_BW_CNTL, HIZ_MIN, 1, 1) /* established */
FIELD(R300_PIPES_ZB_BW_CNTL, HIZ_ENABLE, 0, 1) /* established */

REG32(R300_PIPES_ZB_HIZ_OFFSET, 0x4f44) /* established */
#define R300_PIPES_ZB_HIZ_OFFSET_RESET 0x0u /* inferred */
FIELD(R300_PIPES_ZB_HIZ_OFFSET, HIZ_OFFSET, 2, 15) /* established */

REG32(R300_PIPES_ZB_HIZ_WRINDEX, 0x4f48) /* established */
#define R300_PIPES_ZB_HIZ_WRINDEX_RESET 0x0u /* inferred */
FIELD(R300_PIPES_ZB_HIZ_WRINDEX, INDEX, 2, 15) /* established */

REG32(R300_PIPES_ZB_HIZ_DWORD, 0x4f4c) /* established */
#define R300_PIPES_ZB_HIZ_DWORD_RESET 0x0u /* inferred */

REG32(R300_PIPES_ZB_HIZ_RDINDEX, 0x4f50) /* established */
#define R300_PIPES_ZB_HIZ_RDINDEX_RESET 0x0u /* inferred */
FIELD(R300_PIPES_ZB_HIZ_RDINDEX, INDEX, 2, 15) /* established */

REG32(R300_PIPES_ZB_HIZ_PITCH, 0x4f54) /* established */
#define R300_PIPES_ZB_HIZ_PITCH_RESET 0x0u /* inferred */
FIELD(R300_PIPES_ZB_HIZ_PITCH, PITCH, 4, 10) /* established */

REG32(R300_PIPES_ZB_ZPASS_DATA, 0x4f58) /* established */
#define R300_PIPES_ZB_ZPASS_DATA_RESET 0x0u /* inferred */

REG32(R300_PIPES_ZB_ZPASS_ADDR, 0x4f5c) /* established */
#define R300_PIPES_ZB_ZPASS_ADDR_RESET 0x0u /* inferred */
FIELD(R300_PIPES_ZB_ZPASS_ADDR, ADDRESS, 2, 30) /* established */

#endif /* HW_R300_PIPES_REGS_H */
