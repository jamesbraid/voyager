# The R300 and R350 3D command stream under Linux radeon and Mesa: what the kernel lets through and what Mesa sends

What a Linux `radeon` DRM client may send to an AGP R350 (FireGL X2, PCI `1002:4e4b`) through the command-stream ioctl, and the
stream Mesa's `r300` Gallium driver builds for a clear, one Gouraud-shaded triangle and a pixel readback. Three parts: the kernel's
command checker (the safe-register set, the checked registers, the accepted packet opcodes, relocations and fences), the Mesa
stream in emit order with the values it writes for one small scene, and what R420 changes for the same stream.

**Grades.** *established*: read in full in the named public file at the revision below. *observed*: none here (no real-hardware capture). *software expectation*: what the public
driver writes or needs, including what the dumps of the command buffers Mesa 26.2.4 sent to a software model of the R350 show, never a statement about silicon. *inferred*: reasoned, reason given. *approximation*: none here. *unknown*: not settled. Nothing here is
a capture of a running system or of the closed fglrx module.

**Sources.** Linux `linux-sn2` commit `eb5ca12536d3551d919e5cb07a8b8eb0c2eafe03` (2026-11-01), `drivers/gpu/drm/radeon/`, the
kernel of the live SN2 image (its version string embeds `eb5ca12536d3`); line numbers are from it. Mesa `main` commit
`9ce7a2ef35ae1ab06e024860a0f247962ab11b95` (2026-10-07, `VERSION` 26.3.0-devel), `src/gallium/drivers/r300/` and
`src/gallium/winsys/radeon/drm/`, https://gitlab.freedesktop.org/mesa/mesa ; line numbers are from it. The stream's shape (atom
order, draw packets, how sync works) is old; the register values are this revision's.

**Related pages.** [Probe and mode set](radeon-r350-probe-and-modeset.md) and [driving the chip under Prism](prism-driving.md) for
the same driver's start-up; [tiled surfaces](r300-tiling.md) for the colour, depth and texture layouts the tile bits select, and the shader and vertex-stream rules the first draws depend on; [VAP registers](../../devices/vap/registers.md), [RS](../../devices/rs/registers.md),
[SC](../../devices/sc/registers.md), [RB3D](../../devices/rb3d/registers.md), [ZB and the pipe-select registers](../../devices/pipes/registers.md)
and [GA](../../devices/ga/registers.md) for the register layouts; [R350 against R420 (display)](../../devices/display/r350-r420-delta.md); [the R420 delta](r420-delta.md) for the full R420 stream, probe and Prism facts.
The IRIX driver's own stream is in [the model-contract pages](../model-contract/r300-stream-pm4-packets.md); it differs from this
one (for example it writes the viewport at `0x2098` and sends `SET_SCISSORS`, neither of which the Linux checker accepts).

## 1. The kernel side (`drivers/gpu/drm/radeon` at the commit above)

### 1.1 Submission path and the render node

| Fact | Where | Rating |
|---|---|---|
| The KMS driver sets `DRIVER_GEM \| DRIVER_RENDER \| DRIVER_MODESET`, so `/dev/dri/renderD128` exists | `radeon_drv.c:596-598` | established |
| `DRM_RADEON_CS` and the GEM calls carry `DRM_AUTH \| DRM_RENDER_ALLOW`: a render-node client needs no DRM master or auth | `radeon_drv.c:581-593` | established |
| The CS ioctl takes up to three chunks: `RADEON_CHUNK_ID_IB` (2), `RELOCS` (1), `FLAGS` (3, length 2: flags, ring; a third dword is a priority). Mesa sends IB, RELOCS, FLAGS in that order with flags `KEEP_TILING_FLAGS` and ring `GFX` | `radeon_cs.c:303-361` (parser); Mesa `winsys/radeon/drm/radeon_drm_cs.c:115-123, 688-695` | established |
| A relocation is four dwords `{handle, read_domains, write_domain, flags}`; the kernel assumes four ("FIXME") | `radeon_cs.c:94-108`; `radeon_drm.h` `struct drm_radeon_cs_reloc` | established |
| `RADEON_GEM_DOMAIN_CPU` in a reloc is refused; a VRAM-only buffer may be placed in GTT | `radeon_cs.c:146-158` | established |
| On a card with `RADEON_IS_AGP` the IB chunk is copied into kernel memory when the chunk is parsed; otherwise it is copied later with `copy_from_user` into the IB the kernel allocated | `radeon_cs.c:342-347`, `:661-664` | established |
| No VM path: R3xx has no `ib_parse`, so `RADEON_CS_USE_VM` is refused; `cs_parse` is `r300_cs_parse` | `radeon_cs.c:366-387`; `radeon_asic.c:333-345` | established |
| The IB is scheduled with a fixed prologue: `CP_IB_BASE` (`0x738`) plus length as one two-register packet0, then the fence packets, then the write-pointer update | `r100.c:3715-3728`; `radeon_ib.c:127-185` | established |
| `RADEON_GEM_MMAP` returns the fake mmap offset in `addr_ptr`; the client `mmap`s the DRM fd at that offset. `GEM_WAIT_IDLE` waits on the buffer's fences, 30 s, `-EBUSY` after | `radeon_gem.c:466-493`, `:522-553` | established |

### 1.2 The packet checker

`r300_cs_parse` (`r300.c:1289-1327`) walks the IB packet by packet. `radeon_cs_packet_parse` (`radeon_cs.c:741-790`) decodes
the header: type 0 (register write, with the one-register flag `1<<15`), type 2 (filler, one dword) and type 3 (opcode);
type 1 and anything else is refused. A packet that would end past the IB is refused.

**Type 0.** `r100_cs_parse_packet0` (`r100.c:1399-1442`) tests each register against a bitmap whose bit is **set for the
registers that need a check** and clear for the safe ones. `mkregtable` starts every bit set and toggles (XOR) the bit of each
register named in `reg_srcs/r300` (a clear, since the file has no duplicates), so *the safe registers are exactly the ones in that file* (`mkregtable.c:169-186`, verified by
reading it). A register whose bit is set goes to `r300_packet0_check` (`r300.c:635-1179`). It accepts only the ones its
`switch` names; anything else prints "Forbidden register" and the CS fails with `-EINVAL` (`:1171-1178`). A register beyond
the table's end (`reg_srcs/r300` line 1 gives the last offset, `0x4f60`; the range test is `r100.c:1416-1423`) fails. For a
one-register write the loop stops after the first dword if the register is safe (`r100.c:1433-1436`), which is how Mesa's
`PVS_UPLOAD_DATA` (`0x2208`) bursts pass.

**Safe registers** (`reg_srcs/r300`, 713 names after the header line, established). Listed by block; ranges are every dword offset in them:

| Block | Safe offsets (all `0x...`) |
|---|---|
| 2D remnants | `1434 1438 143c 146c 1474 1478 147c 1480 1484 1598 15c0-15cc 15d8 15dc 1600 1604 1608 16c0 16cc 16d0 16e8-16f4 1714 (DSTCACHE_CTLSTAT) 1720 (WAIT_UNTIL) 172c 342c` |
| Viewport (`SE_VPORT_*`) | `1d98 1d9c 1da0 1da4 1da8 1dac` (**not** `2098..20ac`) |
| VAP | `2080 2090 2094 20b0 2138 2140 2150-216c 2180-21c4 21dc 21e0-21fc 2200 2204 2208 221c-222c 2230-226c 2284 2288 2290-22cc 22d0 22d4 22d8 22dc` |
| GB, TX, GA, SU | `4000 4004 4008 4010 4014 401c 4020 4024 4100 4200-420c 4214 421c 4230 4234 4238 4260-4268 4278 427c 4280 4288 428c 4290 4294 4298 42a0-42b8 42c0-42c8` (`4018 GB_TILE_CONFIG`, `4274 GA_ENHANCE`, `402c GB_PIPE_SELECT` are **not** safe: kernel only) |
| RS, SC | `4300 4304 4310-432c 4330-436c 43a8 43b0-43cc 43d0 43e0 43e8` (`43e4 SC_SCISSOR1` and `43a4 SC_HYPERZ` go through the check function) |
| TX, US | `4440-447c (TX_FILTER1) 4580-45bc (CHROMA_KEY) 45c0-45fc (BORDER_COLOR) 4600-460c 4610-461c 4620-469c (US_TEX_INST) 46a4-46b4 46c0-4abc (US_ALU_RGB_ADDR, ALPHA_ADDR, RGB_INST, ALPHA_INST, 0..63 each) 4bc0-4bd8 (FG) 4c00-4dfc (US_ALU_CONST 0..31)` |
| RB3D, ZB | `4e08 4e10 4e14 4e18 4e1c 4e20 4e24 4e48 4e4c (DSTCACHE_CTLSTAT) 4e50 4e54-4e7c 4ea0 4ea4 4f04 4f08 4f14 4f18 (ZCACHE_CTLSTAT) 4f28 4f58` |

**Registers the check function handles** (everything else not above is forbidden): `2084 VAP_VF_CNTL`, `20b4 VAP_VTX_SIZE`
(masked `0x7f`), `2134 VF_MAX_VTX_INDX`, `2088` (R5xx only), `43e4 SC_SCISSOR1` (sets the checker's maximum Y: `((v>>13)&0x1fff)+1-1440`
on pre-RV515), `4e00 RB3D_CCTL` (CMASK enable needs `WANT_CMASK`; sets the colour-buffer count), `4e28..4e34 COLOROFFSETn`,
`4e38..4e44 COLORPITCHn` (format 3, 4, 13, 15 = 2 bytes; 6 = 4; 10 = 8; 7 = 16; 9, 11, 12 = 1; 5 only on RV515+), `4f00 ZB_CNTL`,
`4f10 ZB_FORMAT` (0, 1 = 2 bytes; 2 = 4), `4f20 ZB_DEPTHOFFSET`, `4f24 ZB_DEPTHPITCH`, `4104 TX_ENABLE`, `4400..443c`, `4480..44fc`,
`4500..453c` and `4540..457c` (texture filter, formats and offsets), `4f5c ZB_ZPASS_ADDR` (reloc), `4e0c RB3D_COLOR_CHANNEL_MASK`,
`43a4 SC_HYPERZ` (bit 0 stripped unless the process owns Hyper-Z), `4f1c ZB_BW_CNTL` (**`HIZ_ENABLE`, `RD_COMP`, `WR_COMP`, `FAST_FILL` bits
refuse the CS unless the process owns Hyper-Z**; bit 5 `ZB_CB_CLEAR` is allowed), `4e04 RB3D_BLENDCNTL` (bit 2 read enable),
`4e80..4e88` (AA resolve), `4f30 4f34 4f44 4f54` (zero only), `4028 GB_Z_PEQ_CONFIG` (RV350+ only), `4be8` (RV530 only), and
`AVIVO_D1MODE_VLINE_START_END` / `CRTC_GUI_TRIG_VLINE` (`r100_cs_packet_parse_vline`). Established (`r300.c:635-1179`).

**Relocations.** A register that carries a buffer address must be followed by a `PACKET3_NOP` (`0xc0001000`) whose one dword is
`4 * reloc index`; the checker adds the buffer's GPU offset to the register's value in place
(`radeon_cs.c:848-888`, `r300.c:668-697`). Required after `4e28..4e34`, `4f20`, `4540..457c`, `4f5c`, `4e80`, the two index/array
packets below. `COLORPITCHn` and `ZB_DEPTHPITCH` need one only without `RADEON_CS_KEEP_TILING_FLAGS`; with it (Mesa) the
kernel leaves the tile bits as sent and Mesa's trailing NOP is an ordinary NOP (`r300.c:787-806, 872-891`). *Without* the flag
the kernel overwrites bits 18:16 of those registers from the buffer's tiling flags.

**Type 3.** `r300_packet3_check` (`r300.c:1181-1287`) accepts only these twelve opcodes: `NOP 0x10`; `3D_LOAD_VBPNTR 0x2f` (array count
`value & 0x1f`, at most 16, each array followed by a reloc NOP, `r100.c:1335-1397`); `INDX_BUFFER 0x33`; `3D_DRAW_IMMD 0x29`,
`3D_DRAW_IMMD_2 0x35` (PRIM_WALK must be 3; embedded dwords must equal `VAP_VTX_SIZE * vertices`); `3D_DRAW_VBUF 0x28`/`_2 0x34`;
`3D_DRAW_INDX 0x2a`/`_2 0x36`; `3D_CLEAR_HIZ 0x37` and `3D_CLEAR_ZMASK 0x32` (Hyper-Z owner only); `3D_CLEAR_CMASK 0x38`
(CMASK owner only). Every other opcode is refused, including `0x1e` and `0x26` (the kernel has no names for them; they are what the Onyx4 driver
sends as scissor and wait-for-idle) and the four unnamed Onyx4 opcodes. Opcode values: `r100d.h:46-56`, `r300d.h:57`. Established.

**State tracking before a draw** (`r100_cs_track_check`, `r100.c:2272-2407`, with the defaults of `r100_cs_track_clear`,
`:2409-2470`): the checker starts with colour buffers 4, depth **enabled**, no buffer bound, maximum Y 4096. So a draw is refused
unless the stream first writes `RB3D_CCTL` (colour-buffer count), `ZB_CNTL` (depth off, or a depth buffer bound),
`COLOROFFSETn`/`COLORPITCHn` for every counted buffer that is written (channel mask non-zero, blend read, or `ZB_CB_CLEAR`),
and `SC_SCISSOR1` (the buffer must hold `pitch * bytes * maxy`). An IMMD draw needs `VTX_SIZE * count` dwords exactly; a vertex
array draw needs each array's buffer to hold `esize * (nverts-1)` dwords (PRIM_WALK 2) or `esize * max_index` (walk 1).

### 1.3 What userspace may and may not send

May: every register in the safe table; the tracked registers above with legal values; the twelve opcodes above; type-2 filler;
any number of relocations. May not: `GB_TILE_CONFIG`, `GA_ENHANCE`, `DST_PIPE_CONFIG`, `ISYNC_CNTL`, `GEN_INT_STATUS`, the scratch
registers, `CP_*`, `HOST_PATH_CNTL` (these belong to the kernel's own ring writes), Hyper-Z and fast fill without the ioctl, the
`2098..20ac` viewport offsets, `SET_SCISSORS`, `WAIT_FOR_IDLE`. A stream written the IRIX way (`2098`, `SET_SCISSORS`) is therefore
not a Linux stream even where the chip would take it.

### 1.4 Fences, with writeback off and no IRQ

- Writeback is off on AGP cards: `radeon_wb_init` sets `wb.enabled = false` when `RADEON_IS_AGP` (`radeon_device.c:502-504`).
  Then `radeon_fence_read` reads the CP scratch register by MMIO (`radeon_fence.c:93-101`).
- After the IB the kernel appends, for R3xx (`r300_fence_ring_emit`, `r300.c:212-244`): `SC_SCISSORS_TL/BR` = 0 (so SC and US
  go idle), `RB3D_DSTCACHE_CTLSTAT = DC_FLUSH (2)`, `ZB_ZCACHE_CTLSTAT = ZC_FLUSH (1)`, `WAIT_UNTIL = 3D_IDLECLEAN | 2D_IDLECLEAN |
  DMA_GUI_IDLE` (`0x30000 | 0x200`), two writes of `HOST_PATH_CNTL (0x130)` (read-buffer invalidate, then restore), the sequence
  number to the fence's scratch register, and `GEN_INT_STATUS = SW_INT_FIRE (1<<26)`.
- Every fence emit arms the lockup work at `HZ/2` (`radeon_fence_emit`, `radeon_fence.c:133-156`; `radeon.h:131`); arming is a no-op while
  the work is already pending (`radeon_fence_schedule_check`, `:112-121`). The work
  re-reads the sequence and wakes waiters (`radeon_fence_check_lockup`, `:267-308`). With no interrupt that work is the
  only wake-up, so a waiter learns of completion on the next half-second tick (`radeon_fence_default_wait`, `:1010-1050`:
  `schedule_timeout`).
- A lockup is declared only if `RBBM_STATUS.GUI_ACTIVE` is set **and** the ring read pointer has not moved for
  `lockup_timeout` (default 10 s) (`r100.c:2553-2563`, `radeon_ring.c:241-273`, `radeon_drv.c:135`). A chip that stays
  busy with a draw that never finishes looks like a lockup after 10 s and triggers a reset; one that reports idle never does.
- `GEM_WAIT_IDLE` returns when the buffer's reservation fences signal (`radeon_gem.c:539-544`), so one submit costs at least one
  watchdog tick of guest time.

### Fixed kernel writes at ring start (a chip sees these before any user IB)

`r300_ring_start` (`r300.c:246-334`) writes `ISYNC_CNTL`, `GB_TILE_CONFIG`, `WAIT_UNTIL`, `DST_PIPE_CONFIG (0x170c)`, `GB_SELECT`,
`GB_ENABLE`, cache flushes, `GB_AA_CONFIG`, `GB_MSPOS0/1` (every sample position field 6), `GA_ENHANCE`
(`DEADLOCK_CNTL | FASTSYNC_CNTL`), `GA_POLY_MODE` and `GA_ROUND_MODE`. `r300_gpu_init` (`:363-413`) sets 2 pipes for `4e4b`
(R350) and 1 pipe for `4148`, writes `GB_TILE_CONFIG = ENABLE_TILING | TILE_SIZE_16 | PIPE_COUNT_R300 (3<<1)` and does a
read-modify-write of `DST_PIPE_CONFIG` with `PIPE_AUTO_CONFIG (1<<31)`. Established.

---


## 2. The stream Mesa's r300 driver builds (clear, one Gouraud triangle, readback)

Mesa 9ce7a2ef35ae, `src/gallium/drivers/r300`, chip R350: `is_rv350` false (`family >= CHIP_RV350` and R350 sorts before
RV350, `r300_chipset.c:127`), `is_r500` false, `has_tcl` true, four vertex engines, Hyper-Z RAM present but unused, Z-compress 4x4.

### 2.0 The scene

Everything below is for this scene. The values are quoted from the code or computed by hand from it; none is a capture:

- one 64x64 `B8G8R8X8_UNORM` colour buffer (hardware `ARGB8888`), **linear** (`RADEON_DEBUG=notiling`, or `PIPE_BIND_LINEAR`;
  otherwise Mesa gives it micro tiling at once and macro tiling when large, `r300_texture_desc.c:475-533`), in VRAM; no depth,
  no blend, no texture, no MSAA;
- clear colour (0.2, 0.4, 0.6, 1.0), which is bytes 51, 102, 153, 255, so a pixel word `0xff336699`;
- a window-system viewport (y down): scale (32, -32, 0.5), translate (32, 32, 0.5);
- the triangle in NDC: (-0.75, 0.75) red, (0.75, 0.75) green, (0, -0.75) blue; so window pixels (8,8), (56,8), (32,56);
- a GLSL pass-through program (`gl_Position = gl_Vertex; gl_FrontColor = gl_Color`, fragment `gl_FragColor = gl_Color`).
  Fixed-function GL would add four `DP4` against a matrix in vertex constants.

### 2.1 Order of events

1. `glClear` -> `r300_clear` (`r300_blit.c:222-467`). On R350 Hyper-Z is off (`r300_blit.c:302-304`: needs `is_r500` or
   `RADEON_HYPERZ=1`) and CMASK needs an MSAA buffer. CBZB (a macro-tiled colour buffer) changes only the depth clear value and
   the size, not the method (`:373-384`). So every linear or macro-tiled non-MSAA buffer is cleared by `util_blitter_clear`
   (`:387-393`); the draw is skipped only for an MSAA buffer that was granted CMASK access (`:341-370`). The blitter binds a pass-through vertex
   shader and a fragment shader that outputs a constant (the colour sits in fragment constant 0), then calls
   `r300_blitter_draw_rectangle` (`r300_render.c:1241-1352`): **one `PRIM_POINTS` vertex at the rectangle centre with a point size of
   the whole rectangle**; a rectangle larger than `R300_POINTSIZE_MAX` (`0xffff / 6` pixels) falls back to a quad (`r300_render.c:1264-1272`; the `mesa-26.2.4` tag does not have that guard, see [points](r300-points.md)).
2. `glDrawArrays(GL_TRIANGLES, 0, 3)` -> `r300_draw_vbo` (`r300_render.c:865-939`). Three vertices of 7 dwords is 21 <= `IMMD_DWORDS`
   (32), so it takes the **immediate path**, `3D_DRAW_IMMD_2` with the vertices inside the packet
   (`r300_draw_arrays_immediate`, `:321-385`). More than 32 dwords takes `LOAD_VBPNTR` + `DRAW_VBUF_2` (`r300_draw_arrays`, `:707-747`).
3. `glReadPixels` -> `r300_texture_get_transfer`. A **linear** buffer is mapped directly after `r300_flush` and a buffer wait
   (`r300_transfer.c:170-231`, the "unpipelined transfer"). A tiled buffer first runs a texture-sampling blit into a linear
   staging texture and flushes (`:232-250`), which is a second draw through the point-sprite path.
4. `r300_flush` (`r300_flush.c`) appends the end-of-stream writes (2.5) and submits through `DRM_RADEON_CS`.

Mesa emits state as **atoms**, each dirty one in this fixed order (`r300_context.h:495-559`; the loop is `foreach_dirty_atom`,
`:678-679`; first emit has them all dirty). Stream words: `PKT0(reg, n)` is a type-0 header for `n` registers from `reg`;
`ONE_REG` is the same with bit 15.

### 2.2 State atoms in emit order, with the values for the scene

All offsets are bytes in the register window. "Triangle" and "clear" columns are given only where they differ.

| # | Atom (`r300_emit.c`) | Writes (offset NAME = value) | Source |
|---|---|---|---|
| 1 | `gpu_flush` (9 dw) | `43e0 SC_SCISSORS_TL = 0x00b405a0`; `43e4 SC_SCISSORS_BR = 0x00bbe5df` (1440 bias; BR = size + 1439 in both axes); `4e4c RB3D_DSTCACHE_CTLSTAT = 0xa` (flush dirty 3D, free tags); `4f18 ZB_ZCACHE_CTLSTAT = 3`; `1720 WAIT_UNTIL = 0x20000` (3D idle and clean) | `:383-421`, `r300_context.c:298-315` |
| 2 | `hiz_clear`, `zmask_clear`, `cmask_clear` | not emitted (see 2.1) | `r300_blit.c:286-371` |
| 3 | `aa_state` (4 dw) | `4020 GB_AA_CONFIG = 0`; `4e88 RB3D_AARESOLVE_CTL = 0` | `:424-443` |
| 4 | `fb_state` | `4e00 RB3D_CCTL = 0`; `4e28 RB3D_COLOROFFSET0 = 0` + NOP reloc; `4e38 RB3D_COLORPITCH0 = 0x00c00040` (pitch 64 px, format 6 = ARGB8888 `6<<21`, no tile/swap bits) + NOP reloc. With depth: `4f10 ZB_FORMAT`, `4f20 ZB_DEPTHOFFSET`+reloc, `4f24 ZB_DEPTHPITCH`+reloc | `:446-539`, `r300_texture.c:1066-1097` |
| 5 | `hyperz_state` (6 of 8 dw) | `4f1c ZB_BW_CNTL = 0`; `4f28 ZB_DEPTHCLEARVALUE = 0`; `43a4 SC_HYPERZ = 0x1c` (`ADJ_2`) | `:542-552`, `r300_context.c:365-380` |
| 6 | `ztop_state` | `4f14 ZB_ZTOP = 1` | `:1416-1425`, `r300_hyperz.c:216-258` |
| 7 | `dsa_state` (6 dw) | `4bd4 FG_ALPHA_FUNC = 0`; `4f00 ZB_CNTL = 0`, `4f04 ZB_ZSTENCILCNTL = 0`, `4f08 ZB_STENCILREFMASK = 0` | `:82-139`, `r300_state.c:957-963` |
| 8 | `blend_state` (8 dw) | `4e18 RB3D_ROPCNTL = 0`; `4e04 RB3D_CBLEND = 0`, `4e08 RB3D_ABLEND = 0`, `4e0c RB3D_COLOR_CHANNEL_MASK = 0xf`; `4e50 RB3D_DITHER_CTL = 0` | `:21-62`, `r300_state.c:591-598` |
| 9 | `blend_color_state` (2 dw) | `4e10 RB3D_BLEND_COLOR = 0` | `r300_state.c:687-` |
| 10 | `scissor_state` (3 dw) | `43b0 SC_CLIPRECT_TL_0 = 0x00b405a0`; `43b4 SC_CLIPRECT_BR_0 = 0x00bbe5df` (the viewport's box; during a blit the box is 0..16384, `r300_render.c:1254`) | `:980-1008` |
| 11 | `sample_mask` | `43e8 SC_SCREENDOOR = 0x00ffffff` | `:950-960` |
| 12 | `guardband_state` (5 dw) | `2220 VAP_GB_VERT_CLIP_ADJ`, `2224 VERT_DISC_ADJ`, `2228 HORZ_CLIP_ADJ`, `222c HORZ_DISC_ADJ` = 1.0 each (`0x3f800000`) for triangles; for the blit point they come from the viewport: 510.96875 (`0x43ff7c00`) and 1.015625 (`0x3f820000`) for the 64x64 viewport (hand arithmetic from `r300_state.c:59-134`) | `:962-978` |
| 13 | `invariant_state` (14 dw on R350) | `401c GB_SELECT = 0`; `4bc0 FG_FOG_BLEND = 0`; `4290 GA_OFFSET = 0`; `42a0 SU_TEX_WRAP = 0`; `42c0 SU_DEPTH_SCALE = 0x4b7fffff`; `42c4 SU_DEPTH_OFFSET = 0`; `43a8 SC_EDGERULE = 0x2da49525`. The two `4ea0/4ea4` discard thresholds and `4028 GB_Z_PEQ_CONFIG` are written only when `is_rv350` (not R350) | `r300_context.c:342-363` |
| 14 | `viewport_state` (9 dw) | `1d98 SE_VPORT_XSCALE = 0x42000000` (32.0), `1d9c XOFFSET = 0x42000000`, `1da0 YSCALE = 0xc2000000` (-32.0), `1da4 YOFFSET = 0x42000000`, `1da8 ZSCALE = 0x3f000000`, `1dac ZOFFSET = 0x3f000000`; `20b0 VAP_VTE_CNTL = 0x0000043f` (W0 format + the six scale/offset enables). Blit draw: `20b0 = 0x300` (XY and Z already in window space) | `:1330-1341`, `r300_state.c:2042-2099`, `r300_render.c:1322` |
| 15 | `pvs_flush` | `2284 VAP_PVS_STATE_FLUSH_REG = 0` | `:1207-1214` |
| 16 | `vap_invariant_state` (9 dw) | `2288 VAP_PVS_VTX_TIMEOUT_REG = 0xffff`; `2220.. GB_*_ADJ = 1.0 x4`; `21dc VAP_PSC_SGN_NORM_CNTL = 0xaaaaaaaa` | `r300_context.c:317-340` |
| 17 | `vertex_stream_state` (the PSC) | `2150 VAP_PROG_STREAM_CNTL_0 = 0x21030002` (element 0: float3 to vector 0, element 1: float4 to vector 1, last); `21e0 VAP_PROG_STREAM_CNTL_EXT_0 = 0xf688fa88` (position `X Y Z 1`, colour `X Y Z W`, all write-enabled). Clear point: two float4 elements, `2150 = 0x21030003`, `21e0 = 0xf688f688` | `:1177-1205`, `r300_state.c:2146-2187` |
| 18 | `vs_state` | `22d0 VAP_PVS_CODE_CNTL_0 = 0x00300000` (first 0, last position write 0, last instruction 3: Mesa pads a vertex program shorter than four instructions with NOPs on every chip that is not R400 or R500, so the stream carries the two MOVs and two NOPs; **software expectation** in the dumps of Mesa 26.2.4 sent to the model; the unpadded `0x00100000` is the R420 shape, [R420 delta](r420-delta.md)); `22d8 CODE_CNTL_1 = 1`; `2200 VAP_PVS_VECTOR_INDX_REG = 0`; `2208 VAP_PVS_UPLOAD_DATA` (ONE_REG, 16 dw: the two PVS instructions below and the two NOPs); `2080 VAP_CNTL = 0x0030045a` (10 slots, 5 controllers, 4 vertex engines, max 12 vertices); `22dc PVS_FLOW_CNTL_OPC = 0`; `2230 PVS_FLOW_CNTL_ADDRS_0` x16 = 0; `2290 PVS_FLOW_CNTL_LOOP_INDEX_0` x16 = 0 | `:1223-1277` |
| 19 | `clip_state` (27 dw) | `2200 VAP_PVS_VECTOR_INDX_REG = 1024` (user clip planes), `2208` ONE_REG 24 dw of plane data (zeros when none) | `r300_state.c:838-856` |
| 20 | `rs_block_state` | `2180 VAP_VTX_STATE_CNTL = 0x5555`, `2184 VAP_VSM_VTX_ASSM = 0x5` (position + colour); `2090 VAP_OUT_VTX_FMT_0 = 0x3` (position + colour 0), `2094 = 0`; `4008 GB_ENABLE = 0`; `4310 RS_IP_0 = 0` (colour pointer 0, RGBA); `4300 RS_COUNT = 0x00040080` (one colour, high-res enable), `4304 RS_INST_COUNT = 0`; `4330 RS_INST_0 = 0x00004000` (colour 0 to fragment register 0). The clear's pass-through shader exports a generic, so its block has `RS_COUNT = 0x00040004` and a texture-coordinate slot instead | `:896-948`, `r300_state_derived.c:293-639` |
| 21 | `rs_state` (27 dw) | `2140 VAP_CNTL_STATUS = 0`; `221c VAP_CLIP_CNTL = 0xc000` (user-plane clip as a triangle fan, no planes); `421c GA_POINT_SIZE = 0x00060006`; `4230 GA_POINT_MINMAX = 0x00060006`, `4234 GA_LINE_CNTL = 0x00020006`; `42b4 SU_POLY_OFFSET_ENABLE = 0`, `42b8 SU_CULL_MODE = 0` (front CCW, no culling); `4238 GA_LINE_STIPPLE_CONFIG = 0`; `4260 GA_LINE_STIPPLE_VALUE = 0`; `4288 GA_POLY_MODE = 0`; `428c GA_ROUND_MODE = 1`; `43d0 SC_CLIP_RULE = 0xaaaa`; `4200 GA_POINT_S0..T1` = 0, 0, 1.0, 0 | `:879-893`, `r300_state.c:1442-1632` |
| 22 | `fb_state_pipelined` (8 dw) | `46a4 US_OUT_FMT_0 = 0x00001b00` (C0 from B, C1 G, C2 R, C3 A, 8 bits), `46a8/46ac/46b0 US_OUT_FMT_1..3 = 0xf`; `4010 GB_MSPOS0 = 0x66666666`, `4014 GB_MSPOS1 = 0x06666666` | `:621-699`, `r300_texture.c:648-740` |
| 23 | `fs` | `4600 US_CONFIG = 0`; `4604 US_PIXSIZE = 0` (highest temporary); `4608 US_CODE_OFFSET = 0`; `4610 US_CODE_ADDR_0..3`: the single node is stored right-aligned in `US_CODE_ADDR_3 = 0x00400000` (hand-computed from the field macros: ALU 0..0, no texture, `RGBA_OUT`) and slots 0-2 are 0; `48c0 US_ALU_RGB_INST_0`, `46c0 US_ALU_RGB_ADDR_0`, `49c0 US_ALU_ALPHA_INST_0`, `47c0 US_ALU_ALPHA_ADDR_0` (below); `4bd8 FG_DEPTH_SRC = 0`; `46b4 US_W_FMT = 0` | `r300_fs.c:240-360`, `compiler/r300_fragprog_emit.c:466-495` |
| 24 | `fs_rc_constant_state`, `fs_constants` | none for the triangle. The clear's shader reads constant 0: `4c00 US_ALU_CONST_R_0 = 0x003c9999`, `4c04 G = 0x003d9999`, `4c08 B = 0x003e3333`, `4c0c A = 0x003f0000` (the colour as 24-bit floats, `pack_float24`, `:215-244`) | `:254-286` |
| 25 | `vs_constants` | `22d4 VAP_PVS_CONST_CNTL = 0` | `:1279-1328` |
| 26 | `texture_cache_inval` | `4100 TX_INVALTAGS = 0` | `:1427-1434` |
| 27 | `textures_state` | `4104 TX_ENABLE = 0`; nothing more with no texture | `:1010-1047` |
| 28 | `query_start` | not emitted (no occlusion query) | `:701-756` |

**PVS code** (`r3xx_vertprog.c:447-448`: `MOV` is `VE_ADD` with a zero second source): word 0 = opcode 3, destination class `OUT` (2),
register index, write mask `xyzw`; words 1 to 3 = source 0 (input class 1, index, swizzle `xyzw`), then a zero-swizzle copy of
it twice. Outputs are numbered in order: position 0, colour 1 (`r300_vs.c`); inputs follow the stream order. The two instructions
for the scene (`PVS_OP_DST_OPERAND`/`PVS_SRC_OPERAND`, `r300_reg.h:2927-2944`):
`MOV o0, v0 = 00f00203 00d10001 01248001 01248001`, `MOV o1, v1 = 00f02203 00d10021 01248021 01248021`, then on R350 the pad `NOP = 00000000 01248000 01248000 01248000` twice (all three **software expectation**, same dumps).

**US code** for `MOV out, colour` (the compiler turns `MOV` into `MAX(src, src)`, `radeon_pair_translate.c:35-38`; the third
argument's encoding is the compiler's default and I have not seen it): RGB half `MAX` (`5<<23`) of source 0 xyz twice, alpha half
`MAX` (`3<<23`) of source 0 alpha twice, destination = output 0, RGB output mask `xyz` (`7<<26`), alpha output (`1<<24`).
Hand-assembled: `ALU_RGB_INST = 0x02850000`, `ALU_ALPHA_INST = 0x01840489`. The dumps of Mesa 26.2.4 sent to the model show the compiler's own words:
`ALU_RGB_INST_0 = 0x02804000`, `ALU_RGB_ADDR_0 = 0x1c000000`, `ALU_ALPHA_INST_0 = 0x01800489`, `ALU_ALPHA_ADDR_0 = 0x01000000` (**software expectation**; the
hand-assembled third-argument select differs, so use the dumped words for a program that must match Mesa). The R420 compiles the same shader to the same words (**inferred**:
`is_r400` only changes limits in the fragment compiler).

### 2.3 The draws

Clear (blit rectangle, `r300_render.c:1306-1342`): `421c GA_POINT_SIZE = (64*6) | (64*6)<<16 = 0x01800180` (1/6-pixel units);
`43d0 SC_CLIP_RULE = 0xffff` (0xaaaa when scissoring); `221c VAP_CLIP_CNTL = 0x10000` (clip disabled); `20b0 VAP_VTE_CNTL = 0x300`;
`20b4 VAP_VTX_SIZE = 8`; `2134 VAP_VF_MAX_VTX_INDX = 1`, `2138 VAP_VF_MIN_VTX_INDX = 0`; then
`PKT3(3D_DRAW_IMMD_2, 9)` (count field 8): `VF_CNTL = PRIM_WALK_VERTEX_EMBEDDED (3<<4) | 1<<16 | PRIM_POINTS (1)` = `0x00010031`, followed by the
vertex `32.0, 32.0, depth, 1.0` and four zeros. (`VF_MAX_VTX_INDX` is 1 here for one vertex; ordinary draws write `count - 1`, `r300_render.c:1324-1326`.) Afterwards `rs_state`, `viewport_state` and
`scissor_state` are marked dirty so the next draw restores them.

Triangle (`r300_draw_arrays_immediate`, `:321-385`; `r300_emit_draw_init`, `:112-126`): `4278 GA_COLOR_CONTROL = 0xaaaa | 3<<16`
(smooth; provoking vertex last), `2134 VAP_VF_MAX_VTX_INDX = 2`, `2138 = 0`, `20b4 VAP_VTX_SIZE = 7`, then
`PKT3(3D_DRAW_IMMD_2, 22)`: `VF_CNTL = 3<<4 | 3<<16 | PRIM_TRIANGLES (4)` = `0x00030034`, then 21 dwords of vertex data
(`x y z r g b a` per vertex, floats).

Indexed draw, for reference (`:413-483`): `PKT3(3D_DRAW_INDX_2, 0)` with `VF_CNTL = PRIM_WALK_INDICES (1<<4) | count<<16 | prim` then
`PKT3(INDX_BUFFER, 2)` with `ONE_REG_WR | (0x2200 >> 2)`, byte offset, dword count and a reloc NOP. Vertex-buffer draw (`:1049-1147`):
`PKT3(3D_LOAD_VBPNTR, n*3+1)` first dword `array_count | R300_VC_FORCE_PREFETCH (1<<5)` for a non-indexed draw, then per pair
`size0 | stride0<<8 | size1<<16 | stride1<<24`, two addresses, and a reloc NOP per array; `PKT3(3D_DRAW_VBUF_2, 0)` with
`PRIM_WALK_VERTEX_LIST (2<<4) | count<<16 | prim`.

### 2.4 The CP sync

- Submission: `DRM_RADEON_CS` with `IB`, `RELOCS`, `FLAGS` chunks (section 1.1); the IB is padded to a multiple of 8 dwords with type-2
  fillers `0x80000000` (`radeon_drm_cs.c:592-601`; `gfx_ib_pad_with_type2` is true up to GFX6, `radeon_drm_winsys.c:643`).
- Mesa never writes a scratch register or `WAIT_UNTIL` itself for sync. The wait is on the buffer: `buffer_map` waits on
  `DRM_RADEON_GEM_WAIT_IDLE` (`radeon_drm_bo.c:128-135`, retried while it returns `-EBUSY`) unless the map is unsynchronized. The kernel's own fence packets (section 1.4)
  are the sync.
- In-stream waits: `WAIT_UNTIL = 3D_IDLECLEAN (1<<17)` in `gpu_flush` (2.2 row 1), and the kernel's `0x30200` in its fence.

### 2.5 End of stream (`r300_flush_and_cleanup`, `r300_flush.c:20-70`)

In order: `hyperz_end` (the four writes: `4f18 ZB_ZCACHE_CTLSTAT = 1`, `4f1c = 0`, `4f28 = 0`, `43a4 = 0x1c`), `query_end` (none), then
`4010 GB_MSPOS0 = 0x66666666`, `4014 GB_MSPOS1 = 0x06666666`, then type-2 padding. Cache flush and idle appear as: `RB3D_DSTCACHE_CTLSTAT`
`0xa` and `ZB_ZCACHE_CTLSTAT 3` in `gpu_flush`, and the kernel's fence tail. Mesa itself writes none of `GA_ENHANCE`,
`GB_TILE_CONFIG`, `DST_PIPE_CONFIG`.

---


## 3. R420 against R350, for the same stream

This table is the first reading. [The R420 delta](r420-delta.md) supersedes it where the two differ: the vertex program is not padded on R420, the fragment unit writes `US_CODE_EXT` and `US_CODE_BANK` for every program, and the Mesa side gains `GB_Z_PEQ_CONFIG` and the discard thresholds.

| Item | R350 (`4e4b`) | R420 (`4a4d`) | Source | Rating |
|---|---|---|---|---|
| Pipe count | `r300_gpu_init`: 2, or 1 for device `4148` | `r420_pipes_init` reads `GB_PIPE_SELECT` (`402c`) `((v >> 12) & 3) + 1`, forced to 1 only for `5e4c`/`5e4f` | `r300.c:367-374`; `r420.c:90-131` | established |
| Pipe register effect | `GB_TILE_CONFIG = ENABLE_TILING \| TILE_SIZE_16 \| (3<<1)`; no `SU_REG_DEST` | `GB_TILE_CONFIG` `(0, 3, 6, 7)<<1` by count, `SU_REG_DEST (42c8) = (1<<pipes)-1`, `GA_ENHANCE` gets bits 2 and 3 | `r300.c:376-392`; `r420.c:97-135` | established |
| Microcode | `radeon/R300_cp.bin` | `radeon/R420_cp.bin` ("Loading R400 Microcode") | `r100.c:57-58`, `:1052-1056` | established |
| CS checker | `r300_cs_parse` with the R300 table | the **same** `r300_cs_parse` and `r300_packet0_check`, with a different bitmap installed by `r420_set_reg_safe` | `r420.c:84-88`; `radeon_asic.c:497` | established |
| Safe-table difference | | `reg_srcs/r420` adds exactly 66 registers and removes none: `46b8 US_CODE_BANK`, `46bc US_CODE_EXT`, `4ac0..4bbc US_ALU_EXT_ADDR_0..63` | diff of `reg_srcs/r300` and `r420` | established |
| Checker branches on family | RV515+ only: `2088`, `4be8`, colour format 5, `SC_SCISSOR1` bias; `ATI2N` texture format needs `>= R420` (`r300.c:971-976`) | same | `r300.c:756, 763, 822, 972, 1161, 1167` | established |
| Mesa class | `is_r400` false: 64 ALU, 32 tex, 32 temps; max colour buffer 2560 | `is_r400`: 512 ALU, 512 tex, 64 temps; 4021; `US_CODE_BANK`/`US_CODE_EXT` written; `US_ALU_EXT_ADDR` in the 390 mode (`r390_mode`: more than 64 ALU, 32 tex or 32 temps); ATI2N; DXTC swizzle; R400 vertex-shader compiler options | `r300_fs.c:392-403`; `r300_screen.c:267, 448-464, 582, 723`; `r300_state.c:1144`; `r300_chipset.c:125-129` | established |
| Vertex engines | 4 | 6; also `R300_PVS_NUM_FPUS` in `VAP_CNTL` changes (`0x0030045a` -> FPU field 6: `0x0030065a`) | `r300_chipset.c:49, 87`; `r300_emit.c:1258` | established |
| `is_rv350` effects (Mesa) | off | on: `4ea0/4ea4` discard thresholds, `4028 = 0`, larger hyper-Z atom, four more invariant dwords | `r300_context.c:186, 198, 353-356, 376-378` | established |
| Query second pipe | `1<<3` (`high_second_pipe`) | `1<<1` | `r300_emit.c:793` | established |
| CP errata | none | `CP_RESYNC` pair at ring start (`R300_CP_RESYNC_ADDR`), `RB3D_DC_FINISH (1<<4)` at fini | `r420.c:207-241` | established |

Mesa's R420 branches that do not touch the stream's shape: texture format `ATI2N` with its `R400_TX_FORMAT_ATI2N` flag, and the DXTC
channel swizzle. R5xx-only branches (`is_r500`: new RS/FS encodings, 128 temps, `GA_US_VECTOR_*`) are not part of R350 or R420.

---


## 4. Unknown

| Unknown | Route |
|---|---|
| The exact words Mesa's compiler emits for the blit's pass-through programs on an R420 | Answered for the R350 model's dumps (section 2.2); an R420 capture would only confirm the same-words inference |
| Which Mesa version the live image carries | the image's package list; the values above are for the revision named |
| Whether R420's safe table matters to a client that never uses more than 64 ALU instructions | no; the 66 added registers are only the fragment bank and extended-address registers |
