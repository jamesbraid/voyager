<!-- generated from devices/rbbm/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 41662cd74c6a3ea37eea9fd599b8021d7fae093d621f20a1078c056c926d8e5e -->

# register backbone manager registers of the R3xx-class FireGL boards

Host-visible backbone registers beyond the status, reset and wait registers the display unit already holds. Names and offsets come from the public Linux radeon header, so the grade is inferred. The IRIX X module writes the idle synchronisation register once (the value 3); no shipped IRIX binary read here touches the other.

Unit `rbbm`, macro prefix `R300_RBBM`.
Default source: Linux drivers/gpu/drm/radeon/radeon_reg.h.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `isync_cntl` | 0x1724 | rw | 32 |  |  | unknown | inferred | Linux drivers/gpu/drm/radeon/r500_reg.h, RADEON_ISYNC_CNTL |
| `guicntl` | 0x172c | rw | 32 |  |  | unknown | inferred | Linux drivers/gpu/drm/radeon/radeon_reg.h, RADEON_RBBM_GUICNTL |

### Register `isync_cntl`

Idle synchronisation between the 2D and 3D engines. Bits 0 to 5 are named by Linux (r500_reg.h); the meaning of each is by name only.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `cpscratch_idlegui` | inferred |  | Linux drivers/gpu/drm/radeon/r500_reg.h, RADEON_ISYNC_CNTL |  |
| 4 | `wait_idlegui` | inferred |  | Linux drivers/gpu/drm/radeon/r500_reg.h, RADEON_ISYNC_CNTL |  |
| 3 | `trig3d_idle2d` | inferred |  | Linux drivers/gpu/drm/radeon/r500_reg.h, RADEON_ISYNC_CNTL |  |
| 2 | `trig2d_idle3d` | inferred |  | Linux drivers/gpu/drm/radeon/r500_reg.h, RADEON_ISYNC_CNTL |  |
| 1 | `any3d_idle2d` | inferred |  | Linux drivers/gpu/drm/radeon/r500_reg.h, RADEON_ISYNC_CNTL |  |
| 0 | `any2d_idle3d` | inferred |  | Linux drivers/gpu/drm/radeon/r500_reg.h, RADEON_ISYNC_CNTL |  |

### Register `guicntl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1:0 | `host_data_swap` | inferred |  | Linux drivers/gpu/drm/radeon/radeon_reg.h, RADEON_RBBM_GUICNTL |  |
