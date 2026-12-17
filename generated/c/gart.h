/* generated from devices/gart/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 81828c6f7d36dc5c35cec11bd9a351f2e40108388b46d8bad7c09bb3ce1bb4f9 */
/* AGP and PCI GART registers of the R3xx-class FireGL boards */
#ifndef R300_GART_GEN_H
#define R300_GART_GEN_H

#include <stdint.h>


/*
 * High address bits of the AGP aperture base, for chips after the RV200 (the
 * header comment says R200 and later). Linux writes bits 39:32 of the base into
 * the low byte and zero when AGP is off. Nothing else is known of the register.
 */
/* agp_base_2: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_AGP_BASE_2 */
#define R300_GART_AGP_BASE_2_OFFSET                  0x15cu /* inferred */
#define R300_GART_AGP_BASE_2_AGP_BASE_HI_SHIFT       0 /* inferred */
#define R300_GART_AGP_BASE_2_AGP_BASE_HI_MASK        0xffu
#define R300_GART_AGP_BASE_2_AGP_BASE_HI_INPLACE (R300_GART_AGP_BASE_2_AGP_BASE_HI_MASK << R300_GART_AGP_BASE_2_AGP_BASE_HI_SHIFT)

/*
 * Bits 5:0 select the aperture size. Bits 19:17 are set (0xe0000) by Linux as a
 * hardware workaround on chips older than the R200 only, so no R300 or R350 use
 * is known.
 */
/* agp_cntl: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_AGP_CNTL */
#define R300_GART_AGP_CNTL_OFFSET                    0x174u /* inferred */
#define R300_GART_AGP_CNTL_PRE_R200_WORKAROUND_SHIFT 17 /* inferred */
#define R300_GART_AGP_CNTL_PRE_R200_WORKAROUND_MASK  0x7u
#define R300_GART_AGP_CNTL_PRE_R200_WORKAROUND_INPLACE (R300_GART_AGP_CNTL_PRE_R200_WORKAROUND_MASK << R300_GART_AGP_CNTL_PRE_R200_WORKAROUND_SHIFT)
#define R300_GART_AGP_CNTL_APERTURE_SIZE_SHIFT       0 /* inferred */
#define R300_GART_AGP_CNTL_APERTURE_SIZE_MASK        0x3fu
#define R300_GART_AGP_CNTL_APERTURE_SIZE_INPLACE (R300_GART_AGP_CNTL_APERTURE_SIZE_MASK << R300_GART_AGP_CNTL_APERTURE_SIZE_SHIFT)

/* aic_cntl: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_AIC_CNTL */
#define R300_GART_AIC_CNTL_OFFSET                    0x1d0u /* inferred */
#define R300_GART_AIC_CNTL_DIS_OUT_OF_PCI_GART_ACCESS_SHIFT 1 /* inferred */
#define R300_GART_AIC_CNTL_DIS_OUT_OF_PCI_GART_ACCESS_MASK 0x1u
#define R300_GART_AIC_CNTL_DIS_OUT_OF_PCI_GART_ACCESS_INPLACE (R300_GART_AIC_CNTL_DIS_OUT_OF_PCI_GART_ACCESS_MASK << R300_GART_AIC_CNTL_DIS_OUT_OF_PCI_GART_ACCESS_SHIFT)
#define R300_GART_AIC_CNTL_PCIGART_TRANSLATE_EN_SHIFT 0 /* inferred */
#define R300_GART_AIC_CNTL_PCIGART_TRANSLATE_EN_MASK 0x1u
#define R300_GART_AIC_CNTL_PCIGART_TRANSLATE_EN_INPLACE (R300_GART_AIC_CNTL_PCIGART_TRANSLATE_EN_MASK << R300_GART_AIC_CNTL_PCIGART_TRANSLATE_EN_SHIFT)

/* aic_pt_base: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_AIC_PT_BASE */
#define R300_GART_AIC_PT_BASE_OFFSET                 0x1d8u /* inferred */

/* aic_lo_addr: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_AIC_LO_ADDR */
#define R300_GART_AIC_LO_ADDR_OFFSET                 0x1dcu /* inferred */

/* aic_hi_addr: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_AIC_HI_ADDR */
#define R300_GART_AIC_HI_ADDR_OFFSET                 0x1e0u /* inferred */

#endif /* R300_GART_GEN_H */
