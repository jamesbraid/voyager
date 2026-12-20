<!-- generated from devices/gart/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 81828c6f7d36dc5c35cec11bd9a351f2e40108388b46d8bad7c09bb3ce1bb4f9 -->

# AGP and PCI GART registers of the R3xx-class FireGL boards

The chip-side translation of bus addresses: the AGP control word and the PCI GART table registers of the public Linux driver. The shipped IRIX driver parks the aperture and never touches the table registers, so these describe the chip for a guest that uses them, not what IRIX does.

Unit `gart`, macro prefix `R300_GART`.
Default source: Linux drivers/gpu/drm/radeon/radeon_reg.h.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `agp_base_2` | 0x15c | rw | 32 |  |  | unknown | inferred | Linux drivers/gpu/drm/radeon/radeon_reg.h, RADEON_AGP_BASE_2 |
| `agp_cntl` | 0x174 | rw | 32 |  |  | unknown | inferred | Linux drivers/gpu/drm/radeon/radeon_reg.h, RADEON_AGP_CNTL |
| `aic_cntl` | 0x1d0 | rw | 32 |  |  | unknown | inferred | Linux drivers/gpu/drm/radeon/radeon_reg.h, RADEON_AIC_CNTL |
| `aic_pt_base` | 0x1d8 | rw | 32 |  |  | unknown | inferred | Linux drivers/gpu/drm/radeon/radeon_reg.h, RADEON_AIC_PT_BASE |
| `aic_lo_addr` | 0x1dc | rw | 32 |  |  | unknown | inferred | Linux drivers/gpu/drm/radeon/radeon_reg.h, RADEON_AIC_LO_ADDR |
| `aic_hi_addr` | 0x1e0 | rw | 32 |  |  | unknown | inferred | Linux drivers/gpu/drm/radeon/radeon_reg.h, RADEON_AIC_HI_ADDR |

### Register `agp_base_2`

High address bits of the AGP aperture base, for chips after the RV200 (the header comment says R200 and later). Linux writes bits 39:32 of the base into the low byte and zero when AGP is off. Nothing else is known of the register.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `agp_base_hi` | inferred |  | Linux drivers/gpu/drm/radeon/radeon_reg.h, RADEON_AGP_BASE_2 |  |

### Register `agp_cntl`

Bits 5:0 select the aperture size. Bits 19:17 are set (0xe0000) by Linux as a hardware workaround on chips older than the R200 only, so no R300 or R350 use is known.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:17 | `pre_r200_workaround` | inferred |  | Linux drivers/gpu/drm/radeon/radeon_reg.h, RADEON_AGP_CNTL |  |
| 5:0 | `aperture_size` | inferred |  | Linux drivers/gpu/drm/radeon/radeon_reg.h, RADEON_AGP_CNTL |  |

### Register `aic_cntl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `dis_out_of_pci_gart_access` | inferred |  | Linux drivers/gpu/drm/radeon/radeon_reg.h, RADEON_AIC_CNTL |  |
| 0 | `pcigart_translate_en` | inferred |  | Linux drivers/gpu/drm/radeon/radeon_reg.h, RADEON_AIC_CNTL |  |

### Register `aic_pt_base`

### Register `aic_lo_addr`

### Register `aic_hi_addr`
