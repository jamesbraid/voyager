<!-- generated from devices/pipes/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 b505ab8c19c2f9569f10c9f98fa965430cae0b97eaf31eb89dfa4409a0263cb7 -->

# per-pipe select and Z-buffer registers of the R3xx-class FireGL boards

Per-pipe destination select, occlusion counters and the hierarchical Z RAM of the R3xx-class boards. The chip has two pixel pipes; the registers below decide which of them a write reaches.

Unit `pipes`, macro prefix `VOYAGER`.
Default source: AMD Radeon R3xx 3D Register Reference, revision 1.0.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `dst_pipe_config` | 0x170c | rw | 32 |  |  | unknown | inferred | Linux radeon drm driver, r500_reg.h (R300_DST_PIPE_CONFIG), r300_gpu_init and r420_pipes_init |
| `gb_z_peq_config` | 0x4028 | rw | 32 |  |  | 0x0 (inferred) | established | AMD Radeon R5xx Acceleration, revision 1.5, p. 141 and 194; Mesa 26.2.4 r300 driver, r300_context_init |
| `gb_pipe_select` | 0x402c | rw | 32 |  |  | 0x0 (unknown) | inferred | AMD Radeon R5xx Acceleration, revision 1.5, p. 137 to 139 and 190 to 191; Linux radeon drm driver, r420_pipes_init |
| `su_reg_dest` | 0x42c8 | rw | 32 |  |  | 0xf (inferred) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 45 |
| `zb_bw_cntl` | 0x4f1c | rw | 32 |  |  | 0x0 (inferred) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 92 |
| `zb_hiz_offset` | 0x4f44 | rw | 32 |  |  | 0x0 (inferred) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 95 |
| `zb_hiz_wrindex` | 0x4f48 | rw | 32 |  |  | 0x0 (inferred) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 96 |
| `zb_hiz_dword` | 0x4f4c | rw | 32 |  |  | 0x0 (inferred) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 95 |
| `zb_hiz_rdindex` | 0x4f50 | rw | 32 |  |  | 0x0 (inferred) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 96 |
| `zb_hiz_pitch` | 0x4f54 | rw | 32 |  |  | 0x0 (inferred) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 96 |
| `zb_zpass_data` | 0x4f58 | rw | 32 |  |  | 0x0 (inferred) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 97-98 |
| `zb_zpass_addr` | 0x4f5c | rw | 32 |  |  | 0x0 (inferred) | established | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 97 |

### Register `dst_pipe_config`

Destination pipe configuration. Linux sets the auto-configure bit with a read-modify-write after it programs GB_TILE_CONFIG on the R300, R350 and R420, and the kernel ring start writes it as a CP packet.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `pipe_auto_config` | inferred |  | Linux radeon drm driver, r500_reg.h (R300_DST_PIPE_CONFIG), r300_gpu_init and r420_pipes_init |  |

### Register `gb_z_peq_config`

Z plane equation size. Chips from the RV350 on support 8x8 plane compression; with compression off the mode must stay 4x4 so the setup unit and the Z buffer agree. Mesa writes 0 in its hyper-Z state on every RV350-or-later chip, which includes the R420. The Linux command checker accepts it only from the RV350 on.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `z_peq_size` | established |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 141 and 194; Mesa 26.2.4 r300 driver, r300_context_init |  |

### Register `gb_pipe_select`

Pipe mapping and pipe count of the R420 and later. The guide is the R5xx generation's; Linux reads bits 13:12 plus one as the pipe count on the R420 and nowhere else, so the register is graded inferred for the R420. MAX_PIPE and BAD_PIPES are read-only and reflect fuses. Linux never writes it. The guide's default for PIPE_MASK (none) and for BAD_PIPES (0xf, with a contradicting description) leaves a fused four-pipe part's read-back value unknown beyond MAX_PIPE.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `config_pipes` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 137 to 139 and 190 to 191; Linux radeon drm driver, r420_pipes_init |  |
| 17:14 | `bad_pipes` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 137 to 139 and 190 to 191; Linux radeon drm driver, r420_pipes_init |  |
| 13:12 | `max_pipe` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 137 to 139 and 190 to 191; Linux radeon drm driver, r420_pipes_init |  |
| 11:8 | `pipe_mask` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 137 to 139 and 190 to 191; Linux radeon drm driver, r420_pipes_init |  |
| 7:6 | `pipe3_id` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 137 to 139 and 190 to 191; Linux radeon drm driver, r420_pipes_init |  |
| 5:4 | `pipe2_id` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 137 to 139 and 190 to 191; Linux radeon drm driver, r420_pipes_init |  |
| 3:2 | `pipe1_id` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 137 to 139 and 190 to 191; Linux radeon drm driver, r420_pipes_init |  |
| 1:0 | `pipe0_id` | inferred |  | AMD Radeon R5xx Acceleration, revision 1.5, p. 137 to 139 and 190 to 191; Linux radeon drm driver, r420_pipes_init |  |

### Register `su_reg_dest`

Selects the pixel pipes that receive register writes. On the R300 and R350 bit 0 is pipe 0 and bit 3 is pipe 1 (AMD R3xx p. 45; Mesa selects pipe 1 with 1 << 3 there). On the R420 each bit is the logical pipe of the same number, so 0xf reaches all four (AMD R5xx p. 212; Mesa selects pipe n with 1 << n; Linux writes (1 << pipes) - 1). The R4xx field names pipe1_r4xx and pipe2_r4xx are the R420 reading of bits 1 and 2; bit 3 is pipe 3 there.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `pipe1` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 45 |  |
| 2 | `pipe2_r4xx` | inferred |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 45 |  |
| 1 | `pipe1_r4xx` | inferred |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 45 |  |
| 0 | `pipe0` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 45 |  |

### Register `zb_bw_cntl`

Z buffer bandwidth control. Hierarchical Z, compressed Z and the fast fill are switched on and off here; the Linux command checker refuses a stream that sets bits 0 to 4 unless the process owns Hyper-Z. ZB_CB_CLEAR makes the Z buffer cache write whole 32-byte lines without reading them first, so the Z unit can clear part of a colour buffer.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `force_compressed_stencil_value` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 92 |  |
| 5 | `zb_cb_clear` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 92 |  |
| 4 | `wr_comp_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 92 |  |
| 3 | `rd_comp_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 92 |  |
| 2 | `fast_fill` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 92 |  |
| 1 | `hiz_min` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 92 |  |
| 0 | `hiz_enable` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 92 |  |

### Register `zb_hiz_offset`

Base of the hierarchical Z RAM in each pipe, in dwords. The Z RAM address of pixel (x, y) is the base in bits 16:3, plus the Y block index times the pitch, plus the X block index. One dword holds an 8-bit Z value for each of four 4x4 blocks.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16:2 | `hiz_offset` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 95 |  |

### Register `zb_hiz_wrindex`

Dword index for writes to the Z RAM data port. Each write to the data port advances it by two dwords, because the data goes to both pipes.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16:2 | `index` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 96 |  |

### Register `zb_hiz_dword`

Z RAM data port. One write carries four 8-bit values for a 2x2 group of 4x4 blocks; the byte for block (X, Y) sits at bit 16 times X bit 2 plus 8 times Y bit 2.

### Register `zb_hiz_rdindex`

Dword index for reads of the Z RAM data port. Each read advances it by two dwords.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16:2 | `index` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 96 |  |

### Register `zb_hiz_pitch`

Row pitch of the hierarchical Z RAM, used with the base to address a block.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:4 | `pitch` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 96 |  |

### Register `zb_zpass_data`

Count of samples that passed the Z test since this register was last written. A write sets the count to the value written. Each pipe keeps its own count.

### Register `zb_zpass_addr`

Writing a dword address makes each selected pipe write its occlusion count to memory at that address. A write that reaches both pipes makes both write to the same address in no guaranteed order, so a driver selects one pipe at a time.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:2 | `address` | established |  | AMD Radeon R3xx 3D Register Reference, revision 1.0, p. 97 |  |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `gb_pipe_select` | 0x3fe4 | vector | pipe0_id=0, pipe1_id=1, pipe2_id=2, pipe3_id=3, pipe_mask=15, max_pipe=3, bad_pipes=0 |
| `zb_bw_cntl` | 0x20 | vector | zb_cb_clear=1, hiz_enable=0, fast_fill=0, rd_comp_enable=0, wr_comp_enable=0 |
