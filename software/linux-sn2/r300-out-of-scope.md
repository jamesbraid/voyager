# R300, R350 and R420 features the Linux, X.Org and Mesa stack does not need: scan-out from system memory, MSAA, Hyper-Z, CMASK and Z-mask tables

Whether a model of the R300, R350 or R420 (Onyx4 FireGL X1, X2, X3; CRTC scan-out from the GTT, the AGP aperture or system memory) has to implement display fetch from the AGP-mapped system memory window (the GTT), multisample anti-aliasing, Hyper-Z (hierarchical Z, compressed Z, fast fill), the CMASK colour-compression RAM and the Z-mask table, for the guest software this project targets: the Linux `radeon` kernel driver, the X.Org `radeon` driver, Mesa's `r300` Gallium driver, `glxgears` and an OpenGL ES 2 client such as `es2gears`. Each section gives a verdict, the file and line that settle it, what would break if a client did ask, and the exact condition under which the verdict changes.

It sits beside [the tiled surface page](r300-tiling.md) (section 5.2 on Hyper-Z, section 7 on scan-out), [the 3D stream page](r300-3d-stream.md) (which packets the kernel lets through) and [the format page](r300-formats.md).

**Grades.** *established*: read in full in the named public file at the revision below. *established*: what a public driver writes or relies on, never a statement about silicon. *inferred*: reasoned, reason given. *unknown*: no public source states it; a model picks a behaviour and documents it. Nothing here is a capture of silicon, and no IRIX file or shipped binary was read: every verdict is about the Linux, X.Org and Mesa stack. What the IRIX driver does on an Onyx4 is not covered.

**Sources** (line numbers refer to these revisions).

- Linux commit `d89e1d186ec9`, `drivers/gpu/drm/radeon/`.
- Mesa tag `mesa-26.2.4` (commit `96cb43121031`), `src/gallium/drivers/r300/`, `src/gallium/winsys/radeon/drm/`, `src/gallium/frontends/dri/`, `src/gbm/backends/dri/`, `src/glx/`, `src/egl/main/`.
- xf86-video-ati 6.14.6 (commit `008eb209d506`), `src/`.
- Mesa demos commit `0f757c7b016a` (`src/xdemos/glxgears.c`, `src/egl/opengles2/es2gears.c`, `src/egl/eglut/eglut.c`, `src/egl/opengl/eglkms.c`).
- AMD *Radeon R3xx 3D Register Reference*, revision 1.0 ("R3xx p. N") and the register match table [amd-register-match.tsv](../../devices/display/amd-register-match.tsv).

## 1. Verdicts

| Feature | Verdict | Needed when | Rating |
|---|---|---|---|
| Scan-out from the GTT (system memory through the AGP window) | **not needed** | a client or driver places a frame buffer outside the board's own memory | established for the Linux, X.Org and Mesa code; whether the silicon can do it is unknown |
| Hyper-Z: HiZ, Z compression, fast fill, and the Z-mask and HiZ RAM tables | **out of scope** | a Mesa client runs with `RADEON_HYPERZ` set | established |
| CMASK (colour compression for a multisample buffer) | **out of scope** | a client renders to a multisample visual and the kernel grants CMASK ownership | established |
| MSAA (2, 4 or 6 samples) | **out of scope for the default path**; advertised as visuals, never chosen without a request | a client asks for a visual or config with samples above 0 | established |

A guest that boots Linux, starts X.Org and runs `glxgears` or `es2gears` reaches none of them.

## 2. Scan-out from system memory

### 2.1 What the kernel does: every display buffer is pinned in video memory

Every path that gives the CRTC an address pins the buffer in the VRAM domain. The GTT domain is never named for a display buffer.

| Path | Pin | Where | Rating |
|---|---|---|---|
| Legacy CRTC mode set (R300, R350, R420) | `radeon_bo_pin_restricted(rbo, RADEON_GEM_DOMAIN_VRAM, 1 << 27, ...)`, "Only 27 bit offset for legacy CRTC" | `radeon_legacy_crtc.c:420-422` | established |
| Page flip | `radeon_bo_pin_restricted(new_rbo, RADEON_GEM_DOMAIN_VRAM, ASIC_IS_AVIVO ? 0 : 1 << 27, ...)` | `radeon_display.c:528-530` | established |
| fbdev (console) buffer | allocated in `RADEON_GEM_DOMAIN_VRAM`, then pinned there, untiled | `radeon_fbdev.c:80-82, 117-119` | established |
| Dumb buffer (the generic allocation for a plain frame buffer) | `radeon_gem_object_create(..., RADEON_GEM_DOMAIN_VRAM, ...)`, a create in VRAM (the pin comes later, at scan-out) | `radeon_gem.c:857-858` | established |
| Cursor | pinned in VRAM | `radeon_cursor.c:316` | established |
| AtomBIOS CRTC (AVIVO only; R300 to R420 take the legacy path) | pinned in VRAM | `atombios_crtc.c:1169, 1479` | established |

Every other `radeon_bo_pin` call in `drivers/gpu/drm/radeon/` is for a ring, write-back page, GART table, benchmark or dma-buf export, none for display (checked by listing all calls).

The R300 to R420 family takes the legacy CRTC path: `ASIC_IS_AVIVO` is `family >= CHIP_RS600` (`radeon.h:2622`), the R420 sits before it in the family list (`radeon_family.h:52, 57`), and the AtomBIOS CRTC code is used only for AVIVO or when the module parameter `r4xx_atom` is set (`radeon_display.c:712`), which defaults to 0 (`radeon_drv.c:122`).

### 2.2 Whether the CRTC address can name the GTT is unknown

The legacy CRTC address is the sum of two registers: `DISPLAY_BASE_ADDR`, which the driver sets to the start of video memory in the card's address space (`radeon_legacy_crtc.c:461, 536`; `r100.c:3840-3842`), and `CRTC_OFFSET`, an offset from it (`radeon_legacy_crtc.c:463, 545`; the pin limit of `1 << 27` above implies a 128 MB window, inferred). The driver comment on the first says "if scanout was in GTT this really wouldn't work" (`radeon_legacy_crtc.c:459`). The GTT is a separate window of the card's address space, placed by `MC_AGP_LOCATION` (see [the GTT address decode](r300-inferred-rules.md)).

**The hardware adds the two** (*established* from software). The kernel subtracts `DISPLAY_BASE_ADDR`'s value from the buffer's card address before writing `CRTC_OFFSET`, with the comment that the offset counts from the display base and not from the frame-buffer location (`radeon_legacy_crtc.c:459-463`). `radeonfb` writes the start of the frame-buffer aperture to it on PowerPC (`radeonfb` `radeon_base.c:2068`, a build option; the other branch writes 0 and parks the frame buffer), and the X.Org `radeon` driver writes the frame buffer's card address (`radeon_driver.c:1408, 4201`). No public AMD text states the sum.

**IRIX does the same** (*established* from software; 6.5.30 `fglrx_drv.so`, SHA-256 `4f9aef0ff9030121`):

| Step | Site |
|---|---|
| The adapter record's frame-buffer address is BAR 0 ANDed with 0xfc000000, or a configured override | `R200PreInitConfig`: store to record +0x80 at 0x415138 or 0x415168, copied to +0xb0 at 0x4151a0 |
| The driver keeps that address (plus the second head's offset on a second screen) | `R200ScreenInit`: +0x2450 built at 0x41aacc to 0x41aae4, stored to driver +0x20 at 0x41ab2c |
| `DISPLAY_BASE_ADDR` (0x23c) and `CRTC2_DISPLAY_BASE_ADDR` (0x33c) get the low word of driver +0x20, first screen only | `R200EngineInit`: stores at 0x40ab98 and 0x40aba8 |
| `MC_FB_LOCATION` then starts at the same address (record +0x80) | `R200EngineInit`: store at 0x40abec |
| The first mode set writes `CRTC_OFFSET` = 0 | `R200InitCrtcRegisters`: zero at 0x41e544; `R200RestoreCrtcRegisters`: store at 0x41bd5c |
| Panning writes an offset counted from the frame-buffer start | `R200AdjustFrame`, store at 0x42299c |

So the value is the card address where video memory starts, and `CRTC_OFFSET` is an offset into video memory. These two sites are the module's only stores to 0x23c and 0x33c with a constant offset, and `fglrx.o` has none. The numeric value depends on the bus address IRIX assigns to BAR 0, which is not fixed by the driver. Writes by the option ROM, if the X server runs it, were not traced. The Prism runs Linux, and no Prism X module was traced here; its open-source path is the kernel above.

A model should scan out from `DISPLAY_BASE_ADDR + CRTC_OFFSET`, decoded through `MC_FB_LOCATION`. Using `CRTC_OFFSET` alone as a video-memory offset gives the same pixels for these drivers only because they put both bases at the same address.

**Short answer on the GTT.** The Linux kernel never scans out from the GTT: every display buffer is pinned in video memory (2.1), and a buffer created in the GTT domain is moved to video memory first (2.3). Unknown: whether the display controller on these chips can fetch through the GTT window. It would be settled by an AMD register reference that lists `DISPLAY_BASE_ADDR` and says what an address outside the video memory window does, or by a shipped driver that programs the CRTC base into the AGP window. The IRIX X module does not: its base is the frame buffer's own address. Reasons it is open: the two AMD references matched in [amd-register-match.tsv](../../devices/display/amd-register-match.tsv) (the R3xx 3D guide and the M56 register reference) do not list `DISPLAY_BASE_ADDR` (row 0x23c, "neither document lists this offset"), so no public source states the display fetch path. No public software depends on it either, which is why the answer is "not needed" and not "no".

### 2.3 What the kernel does with a buffer that is not in video memory

| Case | Result | Where | Rating |
|---|---|---|---|
| A GEM buffer created in the GTT domain is set as a frame buffer | the pin asks TTM to validate it into the VRAM placement, which moves it; the client sees a normal mode set and the CRTC still reads video memory | `radeon_object.c:304-316` | established for the request; the move itself is TTM behaviour, inferred |
| The buffer is a dma-buf imported from another device | frame buffer creation fails with `-EINVAL` ("Cannot create framebuffer from imported dma_buf") | `radeon_display.c:1343-1348` | established |
| The buffer was exported to a dma-buf by this driver | the VRAM pin fails with `-EINVAL` | `radeon_object.c:299-302` | established |

So the model never sees a `CRTC_OFFSET` that is outside the board's memory, unless the guest writes the register itself.

### 2.4 What X.Org and Mesa do

- **X.Org `radeon` 6.14.6.** The front buffer is `radeon_bo_open(..., RADEON_GEM_DOMAIN_VRAM, 0)` (`drmmode_display.c:1357`, `radeon_kms.c:1346-1348`); the rotation shadow too (`drmmode_display.c:528`). Every EXA pixmap, which includes the DRI2 back buffers, is allocated in VRAM (`radeon_exa.c:406-407, 576-577`), and a flip needs front and back to have the same size, depth and pitch (`radeon_dri2.c:704-750`), so a flipped back buffer is a VRAM buffer. GTT is used only for scratch and upload buffers (`radeon_exa_funcs.c:516, 625`).
- **Mesa `r300`.** A texture gets the domain `VRAM | GTT` and is allocated in VRAM first; only a staging or transfer resource is GTT-only, and a resource larger than VRAM falls back to GTT (`r300_texture.c:1124-1127, 1133-1137, 1150-1152`). The `PIPE_BIND_SCANOUT` flag changes the layout and not the placement: it forces micro-linear and records the stride (`r300_texture_desc.c:269-272, 520-522`). A GBM or DRI image with the scan-out use gets that bind and nothing else (`gbm_dri.c:801-802`; `dri2.c:936-937, 1256-1257`). Mesa never asks for GTT for a buffer the display will read.
- **Multisample buffers.** They are VRAM-only (`r300_texture.c:1126`) and cannot be scan-out or display targets (`r300_screen.c:299-303`).

### 2.5 What would break, and when it becomes needed

If a client put a frame buffer in the GTT (it cannot through the code above, but a guest that writes `DISPLAY_BASE_ADDR` and `CRTC_OFFSET` directly could), a model that fetches only from its own video memory would show whatever it holds at that offset, or nothing, and no error would reach the guest. A model should treat a `DISPLAY_BASE_ADDR` or `CRTC_OFFSET` that points outside the board's memory as unsupported and make the access observable, not fabricate a fetch (the hardware behaviour is unknown, 2.2).

**Becomes needed when** a guest driver programs the CRTC base into the AGP window. None of Linux `radeon`, the X.Org `radeon` driver, Mesa or the IRIX X module does.

## 3. MSAA, Hyper-Z, CMASK and the Z-mask tables

### 3.1 What the chips offer, per Mesa

| Chip | HiZ RAM (dwords per pipe) | Z-mask RAM (dwords per pipe) | CMASK | Z compression | Where |
|---|---|---|---|---|---|
| R300, R350 | 10240 | 4096 | yes ("guessed because there is also HiZ") | 4x4 for R300 and R350 (8x8 from the RV350) | `r300_chipset.c:46-53, 127-128`; `r300_chipset.h:12, 16` |
| R420 (and R423, R430, R480, R481, RV410) | 10240 | 4096 | yes (same guess) | 8x8 | `r300_chipset.c:81-91, 128` |

`is_r500` is true only from the RV515, so for all three chips it is false (`r300_chipset.c:125-126`). The sizes are sizes of RAM on the chip: Mesa writes offset 0 for both the HiZ and Z-mask RAM and the CMASK RAM (`r300_emit.c:460, 501, 504`) and checks the size of each surface against the RAM, not against memory (`r300_texture_desc.c:389-417, 456-468`), so they take no video memory (inferred from those two facts; no AMD text read).

### 3.2 Hyper-Z and the Z-mask: off unless the environment turns it on

- **Mesa asks only for an R500 or with `RADEON_HYPERZ`.** A depth clear that could use Hyper-Z requests ownership only if `is_r500 || debug_get_option_hyperz()`, where the option is the environment variable `RADEON_HYPERZ`, default false (`r300_blit.c:214, 297-301`). On the R300, R350 and R420 the first is false, so by default `r300->hyperz_enabled` stays false.
- **Everything else follows that flag.** The HiZ and Z-mask offset and pitch registers are written only when it is set (`r300_emit.c:499-506`; the atom is 8 dwords larger only then, `r300_state.c:1048`); the clear atoms (`3D_CLEAR_HIZ`, `3D_CLEAR_ZMASK`) are marked dirty only inside the branch it guards (`r300_blit.c:310-324`); `ZB_BW_CNTL` carries no Hyper-Z bit and `SC_HYPERZ` takes the constant 0x1c with the enable bit clear (`r300_hyperz.c:126-137`, `r300_context.c:374`). The Z-mask and HiZ sizes are still computed for a micro-tiled 32-bit depth buffer (`r300_texture_desc.c:364-418`), which moves no register.
- **Compositors are excluded in Mesa's own configuration.** The X server, Compiz, GNOME Shell and KWin get `r300_nohiz` and `r300_nozmask` ("Only one app can use Hyperz at a time", `00-r300-defaults.conf`, with the options defined in `r300_debug_options.h:1-2` and applied at `r300_screen.c:680-685`).
- **The kernel refuses the control bits unless the process owns Hyper-Z.** `ZB_BW_CNTL` bits `HIZ_ENABLE`, `RD_COMP_ENABLE`, `WR_COMP_ENABLE` and `FAST_FILL_ENABLE` fail the stream for a non-owner (`r300.c:1103-1115`); `SC_HYPERZ` bit 0 is silently cleared (`r300.c:1094-1102`); a non-zero `ZB_MASK_OFFSET`, `ZB_ZMASK_PITCH`, `ZB_HIZ_OFFSET`, `ZB_HIZ_PITCH` fails it, and any write of `GB_Z_PEQ_CONFIG` fails on R300 and R350, which sort before RV350 in the family list, while newer families allow zero (`r300.c:1142-1156`); `3D_CLEAR_HIZ` and `3D_CLEAR_ZMASK` return `-EINVAL` (`r300.c:1263-1267`, `r100.c:2051-2055`). Ownership is first come, first served: `RADEON_INFO_WANT_HYPERZ` sets `hyperz_filp` to the caller if it is free (`radeon_kms.c:194-213, 313-329`), and it is released when the file closes (`radeon_kms.c:709-710`).

### 3.3 CMASK: needs a multisample colour buffer and its own ownership

- A CMASK size is set only for a colour buffer with more than one sample, one mip level and no depth format (`r300_texture_desc.c:429-438, 468-472`). A buffer without samples has none.
- A clear asks for `RADEON_FID_R300_CMASK_ACCESS` only when the single colour buffer has a CMASK size (`r300_blit.c:333-341`); if the request fails, the clear is ordinary (`:344-366`).
- `RB3D_CCTL` bits 9 (`AA_COMPRESSION_ENABLE`) and 10 (`CMASK_ENABLE`), the CMASK offset and pitch and the colour clear value are written only with `cmask_in_use` (`r300_emit.c:435-438, 459-462`; `r300_state.c:1192-1193`).
- The kernel fails `RB3D_CCTL` with bit 10 set for a process that does not own CMASK (`r300.c:761-767`) and `3D_CLEAR_CMASK` likewise (`r300.c:1268-1271`); ownership is `RADEON_INFO_WANT_CMASK` (`radeon_kms.c:330-341`), released on close (`radeon_kms.c:711-712`).

### 3.4 MSAA: offered as visuals, never selected by the default clients

- **The visuals exist.** For each colour format Mesa asks the screen for 2 to 32 samples and adds a multisample config list after the single-sample list (`dri_screen.c:439-466`, the single-sample list at `:451-456`). The `r300` screen accepts 2, 4 and 6 samples for depth, stencil and (before the RV515) RGBA8 formats, and refuses multisample texturing and scan-out (`r300_screen.c:288-322`).
- **A request is needed to get one.** `glxgears` leaves `samples` at 0 and adds `GLX_SAMPLES` only with `-samples N` (`glxgears.c:86, 524-529`); `glXChooseVisual` matches a minimum and sorts toward fewer sample buffers and samples (`glxcmds.c:844-848, 976-977`). The EGL config chooser defaults `EGL_SAMPLES` and `EGL_SAMPLE_BUFFERS` to a minimum of 0 and sorts ascending (`eglconfig.c:212-217, 585-588, 646-651`); `es2gears` goes through `eglut`, whose config attribute list names neither (`eglut.c:78-101`, `es2gears.c:538-542`), and `eglkms` lists its attributes without them (`eglkms.c:149-155`).
- **The kernel does not gate it.** `GB_AA_CONFIG`, `GB_MSPOS0` and `GB_MSPOS1` are in the register list the kernel passes without a check (`reg_srcs/r300:128-132`); the kernel writes the first as 0 and the sample positions itself at start-up (`r300.c:299-323`); the resolve registers are checked only for buffer size (`r300.c:1121-1141`, `r100.c:2322-2340`), with no ownership. Only the CMASK part of MSAA needs ownership (3.3).
- **A single-sample frame buffer writes nothing for it.** `GB_AA_CONFIG` is 0 and `RB3D_AARESOLVE_CTL` is 0 (`r300_state.c:1244-1246`, `r300_emit.c:400-411`).

### 3.5 Why this is out of scope, and what turns it on

The default path (`glxgears`, `es2gears`, `eglkms`, an X server with a compositor) takes single-sample, uncompressed depth and colour with the ordinary blitter clear: `r300_clear` falls through to `util_blitter_clear` when neither Hyper-Z nor CMASK is granted ([the `glClear` entry of the 3D stream page](r300-3d-stream.md)). The tables and the multisample configuration are therefore not read and a model can refuse them.

| What the client does | What follows | Where |
|---|---|---|
| Sets `RADEON_HYPERZ=1`, then clears a micro-tiled 32-bit depth buffer | one `RADEON_INFO_WANT_HYPERZ` ioctl; `ZB_BW_CNTL` HiZ, compression and fast-fill bits; `ZB_HIZ_*` and `ZB_MASK_*` registers; `3D_CLEAR_HIZ` and `3D_CLEAR_ZMASK` packets; a decompress pass at the end | `r300_blit.c:297-324`, `r300_emit.c:499-506`, `r300_hyperz.c:136-196` |
| Asks for a multisample visual (`glxgears -samples 4`, `EGL_SAMPLES` above 0) | `GB_AA_CONFIG` set to 2, 4 or 6 subsamples, sample positions per count, an AA resolve buffer and `RB3D_AARESOLVE_*` registers, an extra VRAM-only buffer, and a resolve before display | `r300_state.c:1226-1246`, `r300_emit.c:394-411, 640-665`, `r300_blit.c:719-856` |
| Does the above and a clear of that buffer is granted CMASK | one `RADEON_INFO_WANT_CMASK` ioctl; `RB3D_CCTL` bits 9 and 10; CMASK offset and pitch; `3D_CLEAR_CMASK` | `r300_blit.c:333-366`, `r300_emit.c:435-462, 1365-1384` |

**Becomes needed when** a test or application sets `RADEON_HYPERZ`, or requests a multisample visual or config. The 4x4 and 8x8 Z-mask block orders, the HiZ block interleave and the CMASK layout are listed in `r300_texture_desc.c:326-473` and are not verified against silicon; they are the first thing to write if one of these is added. An existing note on [the R420 delta](r420-delta.md) records that a 4x sample count was seen in a Prism's fglrx visual list, so a guest with that driver may ask.

A model cannot make Mesa fall back: the ownership requests are answered by the guest's kernel, which grants them to the first caller with no check of the chip (`radeon_kms.c:313-341`). With `RADEON_HYPERZ` set or a multisample visual requested, the registers and packets above reach the model. A model that omits the features should keep them explicit and observable: report a `GB_AA_CONFIG` with `AA_ENABLE`, the CMASK, HiZ and Z-mask packets and the `ZB_BW_CNTL` Hyper-Z bits as unsupported, and not pretend a success the guest cannot detect. How silicon behaves is not covered here.

## 4. Unknown

| Question | Why it stays open |
|---|---|
| Can the display controller fetch through the AGP window? (Unknown: the kernel never asks; an AMD register reference that lists `DISPLAY_BASE_ADDR` and its out-of-window behaviour would settle it) | `DISPLAY_BASE_ADDR` is in no public AMD document read; no public software uses it |
| Does Hyper-Z or CMASK RAM take any video memory? | Mesa writes offset 0 and checks RAM sizes only; no AMD text read |
| The Z-mask, HiZ and CMASK block orders | `r300_texture_desc.c` gives sizes and alignments, not an address function |
| What the IRIX driver does for any of the four | not read for this page |
