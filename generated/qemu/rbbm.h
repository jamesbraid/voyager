/* generated from devices/rbbm/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 41662cd74c6a3ea37eea9fd599b8021d7fae093d621f20a1078c056c926d8e5e */
/* register backbone manager registers of the R3xx-class FireGL boards */
/* Names are R300_RBBM_*; name source: public (Linux
 * drivers/gpu/drm/radeon/radeon_reg.h). */
#ifndef HW_R300_RBBM_REGS_H
#define HW_R300_RBBM_REGS_H

#include "hw/core/registerfields.h"

REG32(R300_RBBM_ISYNC_CNTL, 0x1724) /* inferred */
FIELD(R300_RBBM_ISYNC_CNTL, CPSCRATCH_IDLEGUI, 5, 1) /* inferred */
FIELD(R300_RBBM_ISYNC_CNTL, WAIT_IDLEGUI, 4, 1) /* inferred */
FIELD(R300_RBBM_ISYNC_CNTL, TRIG3D_IDLE2D, 3, 1) /* inferred */
FIELD(R300_RBBM_ISYNC_CNTL, TRIG2D_IDLE3D, 2, 1) /* inferred */
FIELD(R300_RBBM_ISYNC_CNTL, ANY3D_IDLE2D, 1, 1) /* inferred */
FIELD(R300_RBBM_ISYNC_CNTL, ANY2D_IDLE3D, 0, 1) /* inferred */

REG32(R300_RBBM_GUICNTL, 0x172c) /* inferred */
FIELD(R300_RBBM_GUICNTL, HOST_DATA_SWAP, 0, 2) /* inferred */

#endif /* HW_R300_RBBM_REGS_H */
