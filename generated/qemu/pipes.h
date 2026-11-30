/* generated from devices/pipes/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 8765f25d8d53a45426331a00dae4263a2cffe94fa6f5ccdf062320bbec68f4b7 */
/* per-pipe select and Z-buffer registers of the R3xx-class FireGL boards */
/* Names are R300_PIPES_*; name source: public (AMD Radeon R3xx 3D Register
 * Reference, revision 1.0). */
#ifndef HW_R300_PIPES_REGS_H
#define HW_R300_PIPES_REGS_H

#include "hw/core/registerfields.h"

REG32(R300_PIPES_SU_REG_DEST, 0x42c8) /* established */
#define R300_PIPES_SU_REG_DEST_RESET 0xfu /* inferred */
FIELD(R300_PIPES_SU_REG_DEST, PIPE1, 3, 1) /* established */
FIELD(R300_PIPES_SU_REG_DEST, PIPE0, 0, 1) /* established */

REG32(R300_PIPES_ZB_BW_CNTL, 0x4f1c) /* established */
#define R300_PIPES_ZB_BW_CNTL_RESET 0x0u /* inferred */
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
