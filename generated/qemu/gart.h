/* generated from devices/gart/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 81828c6f7d36dc5c35cec11bd9a351f2e40108388b46d8bad7c09bb3ce1bb4f9 */
/* AGP and PCI GART registers of the R3xx-class FireGL boards */
/* Names are R300_GART_*; name source: public (Linux
 * drivers/gpu/drm/radeon/radeon_reg.h). */
#ifndef HW_R300_GART_REGS_H
#define HW_R300_GART_REGS_H

#include "hw/core/registerfields.h"

REG32(R300_GART_AGP_BASE_2, 0x15c) /* inferred */
FIELD(R300_GART_AGP_BASE_2, AGP_BASE_HI, 0, 8) /* inferred */

REG32(R300_GART_AGP_CNTL, 0x174) /* inferred */
FIELD(R300_GART_AGP_CNTL, PRE_R200_WORKAROUND, 17, 3) /* inferred */
FIELD(R300_GART_AGP_CNTL, APERTURE_SIZE, 0, 6) /* inferred */

REG32(R300_GART_AIC_CNTL, 0x1d0) /* inferred */
FIELD(R300_GART_AIC_CNTL, DIS_OUT_OF_PCI_GART_ACCESS, 1, 1) /* inferred */
FIELD(R300_GART_AIC_CNTL, PCIGART_TRANSLATE_EN, 0, 1) /* inferred */

REG32(R300_GART_AIC_PT_BASE, 0x1d8) /* inferred */

REG32(R300_GART_AIC_LO_ADDR, 0x1dc) /* inferred */

REG32(R300_GART_AIC_HI_ADDR, 0x1e0) /* inferred */

#endif /* HW_R300_GART_REGS_H */
