# R300, R350 and R420 colour, depth and texture formats: encodings, lane order, write rules, and the set a Mesa desktop needs

Which pixel formats the colour buffer, the Z buffer and the texture sampler of the R3xx and R420 accept, how each is laid out in memory, how a write or a fetch converts to and from the shader's values, and the smallest set Linux `radeon`, Mesa's `r300` Gallium driver and the X server need. It sits beside [the tiled surface page](r300-tiling.md), which owns the address of a pixel; this page owns what the bytes at that address mean. It is written so a model can add a format without guessing.

Inferred rules that touch the formats (the Z-unit clear of a partly covered micro block, the macro switch per mip level) have second sources and tests in [inferred rules](r300-inferred-rules.md).

Multisample buffers, Hyper-Z and the CMASK and Z-mask tables are out of scope for the default Mesa path: see [out of scope](r300-out-of-scope.md).

**Grades.** *established*: stated by AMD's published register references, or read in full in the named public file at the revision below. *software expectation*: what a public driver writes or relies on, never a statement about silicon. *inferred*: reasoned, reason given. *unknown*: no public source states it; a model picks a value and documents it. Mesa and Linux describe what the chips accept; AMD's text is the only statement of what they do, and it is terse. Nothing here is a capture of silicon or of the closed fglrx driver, and no IRIX file was read.

**Sources.**

- AMD *Radeon R3xx 3D Register Reference*, revision 1.0, 25 February 2008 ("R3xx p. N", printed page numbers): `RB3D_BLENDCNTL` p. 9 to 11, `RB3D_CCTL` p. 12, `RB3D_COLORPITCH` p. 13 to 14, `RB3D_COLOR_CHANNEL_MASK` p. 14 to 15, `RB3D_DITHER_CTL` p. 15, `RB3D_ROPCNTL` p. 16, `FG_ALPHA_FUNC` p. 17, `TX_FORMAT0` to `TX_FORMAT2` p. 52 to 56, `US_OUT_FMT` p. 67 to 68, `ZB_FORMAT` p. 95.
- AMD *Radeon R5xx Acceleration*, revision 1.5, 8 June 2010 ("R5xx p. N"): `RB3D_COLORPITCH` p. 166 to 167, `TX_FORMAT0` and `TX_FORMAT1` p. 223 to 225, `TX_FORMAT2` p. 227, colour buffer notes p. 143 to 145. A later generation; a row says when a statement is carried over.
- Mesa tag `mesa-26.2.4` (commit `96cb43121031`), `src/gallium/drivers/r300/` (`r300_texture.c`, `r300_texture_desc.c`, `r300_state.c`, `r300_state_derived.c`, `r300_screen.c`, `r300_blit.c`, `r300_transfer.c`, `r300_emit.c`, `r300_chipset.c`, `r300_reg.h`), `src/gallium/frontends/dri/dri_screen.c` and `src/mesa/state_tracker/st_format.c`. Line numbers refer to that tag. Mesa tag `mesa-7.11.2`, `src/mesa/drivers/dri/radeon/radeon_tile.c`. https://gitlab.freedesktop.org/mesa/mesa
- Linux commit `d89e1d186ec9` (the pin in `references/code/linux`), `drivers/gpu/drm/radeon/` (`r300.c`, `r100.c`, `radeon_legacy_crtc.c`, `radeon_fbdev.c`, `radeon_drv.c`, `radeon_display.c`) and `drivers/gpu/drm/drm_fourcc.c`.
- xf86-video-ati commit `008eb209d506`: `src/radeon_exa_render.c`, `src/drmmode_display.c`. libdrm's `radeon_surface.c` handles R600 and later only and says nothing here.

## 1. Summary

- **Colour buffer.** `RB3D_COLORPITCH.COLORFORMAT` (bits 24:21) picks a stored word of four lanes C0 to C3, C0 in the least significant bits. The shader output register `US_OUT_FMT` says how many bits each lane carries into the buffer and which shader channel feeds each lane; the buffer converts it down to the stored width. The R3xx guide defines ten values and the R300, R350 and R420 have no more. ARGB2101010 is R5xx only (section 2.1).
- **Z buffer.** `ZB_FORMAT.DEPTHFORMAT` has three values: 16-bit integer, 16-bit compressed 13E3 (needs Hyper-Z), and 24-bit integer depth over 8-bit stencil. Depth sits in bits 31:8 and stencil in 7:0 (section 3).
- **Texture.** `TX_FORMAT1.TXFORMAT` (bits 4:0) names the layout of up to four components, component 0 in the least significant bits. Four select fields and a sign mask, a gamma bit and a YUV mode turn those components into the shader's RGBA. The R3xx guide lists 0 to 14 and 18 to 30; Mesa and Linux also use 15 to 17 for DXT1, DXT3 and DXT5 and, on the R420, 31 for ATI2N (section 4).
- **What a Mesa desktop needs.** Colour: 32-bit BGRA and BGRX (value 6), 16-bit RGB565 (4), 32-bit RGBA (6 with other lane selects), and for blits 8-bit (9), 16-bit (15) and 64-bit (10). Depth: Z16 (0) and Z24S8 (2). Textures: the codes 0, 3, 6, 10, 11, 12 and 13, depth through 1 and 4, and DXT1, DXT3 and DXT5 (section 7).
- **Dither.** Mesa never turns it on (`RB3D_DITHER_CTL` is 0, truncate), and the AMD text names three modes and gives no table (section 6.2).
- **Order inside a macro tile.** The block order inside a 2 KiB macro tile is still carried from one source, as the tiling page says; section 5 extends the model it uses to 8 and 64 bits per pixel and checks 16, and does not make the order more certain.

## 2. Colour buffer

### 2.1 `RB3D_COLORPITCH.COLORFORMAT`

Register `RB3D_COLORPITCH0` to `RB3D_COLORPITCH3` (0x4e38 to 0x4e44), bits 24:21. The format and tile fields of `RB3D_COLORPITCH0` hold "for all the multibuffers" (R3xx p. 13), so with several colour buffers they share one format on the R300, R350 and R420. Linux's checker sets a per-buffer size from each register (`r300.c:801-833`).

| Value | Name | Bytes | Stored lanes, least significant first | R300 and R350 | R420 | Source | Rating |
|---|---|---|---|---|---|---|---|
| 0, 1, 2 | R5xx: ARGB10101010, UV1010, CI8 (2D only) | | | reserved | reserved | R3xx p. 14; R5xx p. 166; Linux refuses (`r300.c:829-832`) | established |
| 3 | ARGB1555 | 2 | C0 5 bits, C1 5, C2 5, C3 1 (bit 15) | yes | yes | R3xx p. 14 (name); widths from Mesa pairing B5G5R5A1 and the sampler's W1Z5Y5X5 (`r300_texture.c:534-540, 388`) | established (name); software expectation (widths) |
| 4 | RGB565 | 2 | C0 5, C1 6, C2 5 (bits 4:0, 10:5, 15:11); no alpha lane | yes | yes | R3xx p. 14; Mesa B5G6R5 (`r300_texture.c:531-532`); xf86-video-ati `R300GetDestFormat` (`radeon_exa_render.c:178-180`) | established (name); software expectation (widths) |
| 5 | R5xx: ARGB2101010 | 4 | C0 10, C1 10, C2 10, C3 2 | refused | refused | R5xx p. 166; Linux refuses it for a family before the RV515 (`r300.c:813-818`); Mesa renders to 2101010 on R5xx only (`r300_screen.c:352-353`) | established |
| 6 | ARGB8888 (the reset value, 0x6) | 4 | C0, C1, C2, C3 at bits 7:0, 15:8, 23:16, 31:24 | yes | yes | R3xx p. 14 (value); lane placement from the drivers | established (value); software expectation (lanes) |
| 7 | ARGB32323232 | 16 | four 32-bit lanes, C0 first | yes | yes | R3xx p. 14 (value); Linux 16 bytes (`r300.c:826-828`) | established (value); software expectation (size and lane order) |
| 9 | I8 | 1 | one 8-bit lane, C2 (see 2.3) | yes | yes | R3xx p. 14; Mesa `r300_texture.c:722-728` ("COLORFORMAT_I8 stores the Z component (C2)") | established (name); software expectation (lane) |
| 10 | ARGB16161616 | 8 | four 16-bit lanes, C0 first; with `US_OUT_FMT` C2_32_FP two 32-bit values in lanes C0 and C2 | yes | yes | R3xx p. 14; Linux 8 bytes; Mesa R32G32_FLOAT selects C0 and C2 (`r300_texture.c:742-744`) | name established; the lane use is software expectation |
| 11, 12 | YUV422 packed VYUY, YVYU | 2 (a pair of pixels in 4 bytes) | | yes | yes | R3xx p. 14; Linux counts 1 byte per pixel for these (`r300.c:802-806`), which under-sizes them | established (name) |
| 13 | UV88 | 2 | byte 0 from C2, byte 1 from C0 (see 2.3); also a 16-bit lane C0 with C_16 | yes | yes | R3xx p. 14; Mesa maps R8G8, L8A8, R8A8 and the 16-bit single-channel formats to it (`r300_texture.c:512-529, 734-739`) | established (name); software expectation (lane use) |
| 14 | R5xx: I10 | | | reserved | reserved | R5xx p. 167; Linux refuses (`r300.c:829-832`) | established |
| 15 | ARGB4444 | 2 | C0 4, C1 4, C2 4, C3 4 (alpha in bits 15:12) | yes | yes | R3xx p. 14; Mesa B4G4R4A4 (`r300_texture.c:542-544`) | established (name); software expectation (widths) |
| 8 | reserved | | | refused | refused | R3xx p. 14; Linux refuses | established |

The AMD guide states a name for each value and gives no bit widths or lane positions; those come from how Mesa pairs the value with a Gallium format and from the shader-output register of 2.2. The R5xx guide's different list (value 0, 1, 2, 5, 14) does not apply: a R300, R350 or R420 board has none of them.

With a little-endian CPU view, Mesa's default stored lanes for the common Gallium formats give these memory bytes:

| Gallium format | `COLORFORMAT` | Bytes in memory, lowest address first | Word as a CPU reads it | Rating |
|---|---|---|---|---|
| B8G8R8A8_UNORM, B8G8R8X8_UNORM | 6 | B, G, R, A (X) | 0xAARRGGBB | software expectation |
| R8G8B8A8_UNORM, R8G8B8X8_UNORM | 6 | R, G, B, A (X) | 0xAABBGGRR | software expectation |
| B5G6R5_UNORM | 4 | little-endian 16-bit word | RRRRRGGGGGGBBBBB | software expectation |
| B5G5R5A1_UNORM, B5G5R5X1_UNORM | 3 | little-endian 16-bit word | ARRRRRGGGGGBBBBB | software expectation |
| B4G4R4A4_UNORM, B4G4R4X4_UNORM | 15 | little-endian 16-bit word | AAAARRRRGGGGBBBB | software expectation |

### 2.2 `US_OUT_FMT_0` to `US_OUT_FMT_3` (0x46a4 to 0x46b0)

The shader writes up to four render targets; this register says what each target receives. Mesa writes it with the colour format from the surface (`r300_emit.c:630-642`, `r300_texture.c:628-757`).

| Bits | Field | Meaning | Source | Rating |
|---|---|---|---|---|
| 4:0 | `OUT_FMT` | number and size of components: 0 C4_8, 1 C4_10, 2 C4_10_GAMMA, 3 C_16, 4 C2_16, 5 C4_16, 6 C_16_MPEG, 7 C2_16_MPEG, 8 C2_4, 9 C_3_3_2, 10 C_6_5_6, 11 C_11_11_10, 12 C_10_11_11, 13 C_2_10_10_10, 15 UNUSED (render target not used), 16 C_16_FP, 17 C2_16_FP, 18 C4_16_FP (S10E5), 19 C_32_FP, 20 C2_32_FP, 21 C4_32_FP (S23E8); 14 reserved | R3xx p. 67 to 68 | established |
| 9:8, 11:10, 13:12, 15:14 | `C0_SEL` to `C3_SEL` | the shader channel for lane C0 to C3: 0 alpha, 1 red, 2 green, 3 blue | R3xx p. 68 | established |
| 19:16 | `OUT_SIGN` | a mask saying C3 to C0 are signed (C4_8, C_16, C2_16, C4_16 only) | R3xx p. 68 | established |

Mesa's choices for the formats of 2.1 (`r300_texture.c:628-757`; software expectation):

| Gallium format | `OUT_FMT` | `C0_SEL`, `C1_SEL`, `C2_SEL`, `C3_SEL` |
|---|---|---|
| B8G8R8A8, B8G8R8X8, B5G6R5, B5G5R5A1, B5G5R5X1, B4G4R4A4, B4G4R4X4 | 0 (C4_8): every format of 32 bits or less takes C4_8 (`r300_texture.c:697-699`) | blue, green, red, alpha |
| R8G8B8A8, R8G8B8X8 | 0 | red, green, blue, alpha |
| R8, I8, L8 (one byte) | 0 | C2 is red (`:722-728`); the others are unused by the buffer |
| A8 | 0 | C2 is alpha |
| L8A8, R8A8 | 0 | C0 alpha, C2 red |
| R8G8 | 0 | C0 green, C2 red |
| B10G10R10A2, R10G10B10A2 | 1 (C4_10) | R5xx only; named for completeness |
| R16G16B16A16 (unorm, snorm) | 5 (C4_16) | red, green, blue, alpha |
| R16G16B16A16_FLOAT | 18 (C4_16_FP) | red, green, blue, alpha |
| R32G32B32A32_FLOAT | 21 (C4_32_FP) | red, green, blue, alpha |

A render target that is not in use has `OUT_FMT` 15; with no colour buffer bound Mesa writes 0 (C4_8) with blue, green, red, alpha for target 0 and 15 for the rest (`r300_emit.c:634-642`).

### 2.3 Lane order and the colour mask

`RB3D_COLOR_CHANNEL_MASK` (0x4e0c) bits 0 to 3 are named blue, green, red, alpha by the AMD guide, reset value 1 each, and "if all the channels used in the current color format are disabled, then the cb will discard all the incoming quads" (R3xx p. 14 to 15, established). Mesa's comment says the mapping from a Gallium mask to this register was "figured out by trial-and-error" (`r300_state.c:329-330`). The eight functions it builds, from a Gallium mask with R = 1, G = 2, B = 4, A = 8 (`r300_state.c:331-373`, `r300_texture.c:836-925`):

| Mask function | Used for | Gallium bit to register bit |
|---|---|---|
| `bgra_cmask` | B8G8R8A8, B8G8R8X8, B5G6R5, 1555, 4444 | R to 2, G to 1, B to 0, A to 3 |
| `rgba_cmask` | R8G8B8A8, R8G8B8X8, 16-bit and 32-bit float RGBA | identity |
| `rrrr_cmask` | R8, I8, L8, R32F | R to all four bits |
| `aaaa_cmask` | A8, A16, A32F | A to all four bits |
| `grrg_cmask` | R8G8, R16G16, R32G32F | R to bits 1 and 2, G to bits 0 and 3 |
| `arra_cmask` | L8A8, R8A8, L16A16, R16A16, L32A32F | R to bits 1 and 2, A to bits 0 and 3 |

Every row is consistent with one rule: **register bit k gates stored lane Ck**, whatever channel `C(k)_SEL` feeds into it. For a BGRA buffer C0 is blue, so bit 0 is blue, as the guide names it; for an RGBA buffer C0 is red and bit 0 gates red. A single-lane format duplicates its channel's bit across the bits the unused lanes might read, so a model needs only the bit of the stored lane (C2 for I8 and UV88's first byte, C0 for UV88's second). Software expectation (eight consistent cases; no AMD statement).

## 3. Z buffer

### 3.1 `ZB_FORMAT.DEPTHFORMAT`

Register `ZB_FORMAT` (0x4f10) bits 3:0, with `INVERT` (bit 4) and `PEQ8` (bit 5) beside it (R3xx p. 95).

| Value | Name | Bytes | Layout | Mesa pipe formats | Linux | Rating |
|---|---|---|---|---|---|---|
| 0 | 16-bit integer Z | 2 | unsigned 16-bit depth | Z16_UNORM (`r300_texture.c:611-613`) | 2 bytes (`r300.c:845-860`) | established |
| 1 | 16-bit compressed 13E3 | 2 | 13-bit mantissa, 3-bit exponent; `INVERT` picks counting leading zeros or ones | never selected | 2 bytes | established for the value; the format is a Hyper-Z feature, and Mesa uses it on no chip by default (the tiling page, section 5.2) |
| 2 | 24-bit integer Z, 8-bit stencil in the least significant bits | 4 | depth bits 31:8, stencil bits 7:0 | X8Z24_UNORM (stencil ignored), S8_UINT_Z24_UNORM (`r300_texture.c:614-618`) | 4 bytes | established |
| 3 to 15 | reserved | | | | refused (`r300.c:856-859`) | established |

Mesa and Linux support no other depth format: Z24X8 (depth in the low bits), Z32, a float depth and a stencil-only buffer are all refused (`r300_texture.c:619-621`; `dri_screen.c:364-386` asks for each name and keeps the supported ones). A depth buffer has no format conversion on a write: the Z unit stores the depth the rasteriser produced, rounded to 16 or 24 bits (unknown: the rounding; the model's nearest rounding is a stand-in). The Z unit does not dither (R5xx p. 144: "The ZB does not have dither support"; established for the R5xx, carried over as inferred).

Z16 and Z24S8 take micro tile values 2 (square 4x4) and 1 (4x2) respectively; see [the tiling page](r300-tiling.md) section 5.

### 3.2 Depth read back through the sampler

A depth texture is sampled through the texture formats of section 4, and the choice depends on the chip:

| Depth format | `TXFORMAT` | Selects | Border colour packing | Source | Rating |
|---|---|---|---|---|---|
| Z16 | 1 (`X16`) | every channel from component 0 | `Z16` packed | `r300_texture.c:217-224`, `r300_state_derived.c:858-886, 661-662` | software expectation |
| Z24S8 and X8Z24 on R300, R350, R420 | 4 (`Y16X16`) | every channel from component 1 | `Z16 << 16` | same, `:663-668` | software expectation |
| Z24S8 on R5xx | 6 with `TX_FORMAT2.TXFORMAT_MSB` (`Y8X24`) | component 0 | the full 24 bits | same | software expectation, R5xx only |

So on the R300, R350 and R420 a Z24S8 texture reads **16 bits of depth**: component 1 of a 16 by 16 split of the 32-bit word is bits 31:16, the top 16 bits of the 24-bit depth. Inferred from the format's name and Mesa's border packing.

## 4. Textures

### 4.1 `TX_FORMAT1_n.TXFORMAT` (0x44c0 to 0x44fc, bits 4:0)

"Components are numbered right to left" (R3xx p. 52): component 0 is in the least significant bits, and the name lists the widths from component 3 down to component 0. Bytes follow the Linux checker's per-format size (`r300.c:917-975`), which also lists the codes it refuses.

| Value | Name | Bytes | Component bits, 0 first | Mesa use (Gallium formats) | Linux | Rating |
|---|---|---|---|---|---|---|
| 0 | `TX_FMT_8` | 1 | 8 | A8, L8, I8, R8 | yes | established (guide); the use is software expectation |
| 1 | `TX_FMT_16` | 2 | 16 | Z16, R16, L16, A16 | yes | same |
| 2 | `TX_FMT_4_4` | 1 | 4, 4 | 2-channel 4-bit | yes | same |
| 3 | `TX_FMT_8_8` | 2 | 8, 8 | L8A8, R8G8 | yes | same |
| 4 | `TX_FMT_16_16` | 4 | 16, 16 | R16G16, Z24S8 on R3xx and R4xx | yes | same |
| 5 | `TX_FMT_3_3_2` | 1 | 2, 3, 3 | R3G3B2 | yes | same |
| 6 | `TX_FMT_5_6_5` | 2 | 5, 6, 5 | B5G6R5 | yes | same |
| 7 | `TX_FMT_6_5_5` | 2 | 5, 5, 6 | | yes | same |
| 8 | `TX_FMT_11_11_10` | 4 | 10, 11, 11 | | yes | same |
| 9 | `TX_FMT_10_11_11` | 4 | 11, 11, 10 | | yes | same |
| 10 | `TX_FMT_4_4_4_4` | 2 | 4, 4, 4, 4 | B4G4R4A4 | yes | same |
| 11 | `TX_FMT_1_5_5_5` | 2 | 5, 5, 5, 1 | B5G5R5A1, B5G5R5X1 | yes | same |
| 12 | `TX_FMT_8_8_8_8` | 4 | 8, 8, 8, 8 | B8G8R8A8, B8G8R8X8, R8G8B8A8, R8G8B8X8, A8R8G8B8, A8B8G8R8 | yes | same |
| 13 | `TX_FMT_2_10_10_10` | 4 | 10, 10, 10, 2 | B10G10R10A2, R10G10B10A2 | yes | same |
| 14 | `TX_FMT_16_16_16_16` | 8 | 16, 16, 16, 16 | R16G16B16A16 | yes | same |
| 15, 16, 17 | reserved in the guide; DXT1, DXT3, DXT5 in Mesa and Linux | 8, 16, 16 per 4 by 4 block | see 4.4 | S3TC | yes | the use is software expectation |
| 18 | `TX_FMT_Y8` (Mesa and Linux: CxV8U8) | 2 | 8, 8; the third channel is computed by the sampler as sqrt(1 - c0^2 - c1^2) (R8G8Bx_SNORM, `r300_texture.c:320-324`) | R8G8Bx_SNORM | yes | established (name); software expectation (use) |
| 19 | `TX_FMT_AVYU444` | | | | refused | established (Linux) |
| 20, 21 | `TX_FMT_VYUY422`, `TX_FMT_YVYU422` | 2 | pair of pixels in 4 bytes | UYVY, YUYV | yes | established (name) |
| 22 | `TX_FMT_16_MPEG` | | | | refused | established (Linux) |
| 23 | `TX_FMT_16_16_MPEG` | 4 | | | yes | established (Linux) |
| 24, 25, 26 | `TX_FMT_16f`, `_16f_16f`, `_16f_16f_16f_16f` | 2, 4, 8 | 16, 32, 64 bits of S10E5 | R16F, R16G16F, R16G16B16A16F | yes | established (name) |
| 27, 28, 29 | `TX_FMT_32f`, `_32f_32f`, `_32f_32f_32f_32f` | 4, 8, 16 | S23E8 | R32F, R32G32F, R32G32B32A32F | yes | established (name) |
| 30 | `TX_FMT_W24_FP` | 4 | | | yes | established (name) |
| 31 | `TX_FMT_ATI2N` | 16 per 4 by 4 block | two 8-byte alpha-style blocks | RGTC2, LATC2 | refused before the R420 (`r300.c:963-970`) | established (Linux); R5xx p. 224 for the name |

The R3xx guide has no entry for 15 to 17 and 31. Mesa defines `R300_TX_FORMAT_DXT1` 0xf, `DXT3` 0x10, `DXT5` 0x11, `ATI2N` 0x1f and Linux accepts the same (`r300_reg.h:1537-1553`, `r300.c:959-973`), so the codes are **software expectation**, and the block layout and sampler decode of an S3TC texture is the public S3TC format, not an AMD statement.

### 4.2 Component selects, sign, gamma, YUV (`TX_FORMAT1` bits 5 to 24)

| Bits | Field | Meaning | Source | Rating |
|---|---|---|---|---|
| 5, 6, 7, 8 | `SIGNED_COMP0` to `SIGNED_COMP3` | component interpreted as signed (ignored for Y and YUV formats). Mesa's macros call these `SIGNED_W` (bit 5), `SIGNED_Z`, `SIGNED_Y`, `SIGNED_X` (bit 8): bit 5 is **component 0**, the lowest bits | R3xx p. 53 to 54; `r300_reg.h:1575-1579`, `r300_texture.c:200-205, 353` | established; the signed range is unknown |
| 11:9, 14:12, 17:15, 20:18 | `SEL_ALPHA`, `SEL_RED`, `SEL_GREEN`, `SEL_BLUE` | 0 to 3 take component 0 to 3, 4 gives 0, 5 gives 1 (6 and 7 are Mesa's cut-off selects, not in the guide) | R3xx p. 54 to 55 | established for 0 to 5 |
| 21 | `GAMMA` | remove gamma before the shader; "only apply to 8 bit or less components" | R3xx p. 55 | established; the curve is unknown (Mesa uses it for the sRGB formats, so a standard sRGB-to-linear curve is inferred) |
| 23:22 | `YUV_TO_RGB` | 0 off, 1 convert with clamp, 2 convert without clamp | R3xx p. 55 | established |
| 24 | `SWAP_YUV` | invert the upper bit of U and V | R3xx p. 55 | established |
| 26:25 | `TEX_COORD_TYPE` | 0 2D, 1 3D, 2 cube | R3xx p. 55 | established |
| 31:27 | `CACHE` | cache region, 0 whole | R3xx p. 55 to 56 | established |

The select fields choose, for each channel the shader sees, one component of the fetched texel or a constant. They are how every one-, two- and three-channel format gets its alpha and its unused channels, so the format table of 4.1 does not say where alpha comes from; Mesa's table does:

| Gallium format | `TXFORMAT` | Alpha | Red | Green | Blue |
|---|---|---|---|---|---|
| A8 | 0 | component 0 | 0 | 0 | 0 |
| L8 | 0 | 1 | component 0 | component 0 | component 0 |
| I8 | 0 | component 0 | component 0 | component 0 | component 0 |
| R8 | 0 | 1 | component 0 | 0 | 0 |
| L8A8 | 3 | component 1 | component 0 | component 0 | component 0 |
| R8G8 | 3 | 1 | component 0 | component 1 | 0 |
| B5G6R5 | 6 | 1 | component 2 | component 1 | component 0 |
| B5G5R5A1 | 11 | component 3 | component 2 | component 1 | component 0 |
| B5G5R5X1, B4G4R4X4 | 11, 10 | 1 | component 2 | component 1 | component 0 |
| B4G4R4A4 | 10 | component 3 | component 2 | component 1 | component 0 |
| B8G8R8A8 | 12 | component 3 | component 2 | component 1 | component 0 |
| B8G8R8X8 | 12 | 1 | component 2 | component 1 | component 0 |
| R8G8B8A8 | 12 | component 3 | component 0 | component 1 | component 2 |
| R8G8B8X8 | 12 | 1 | component 0 | component 1 | component 2 |

Software expectation: `r300_texture.c:128-176` builds the selects from the Gallium format's own swizzle, and xf86-video-ati's `R300TexFormats` has the same entries for A8R8G8B8 (`X, Y, Z, W`: blue, green, red, alpha from components 0 to 3), X8R8G8B8 (alpha 1), R5G6B5 (alpha 1), A1R5G5B5, X1R5G5B5 and A8 (`ZERO, ZERO, ZERO, X`) (`radeon_exa_render.c:123-136`). A texture format without an alpha component never selects component 3; what a select of an absent component returns is unknown, so a model should return 0 and not rely on it.

### 4.3 How a texel becomes the shader's value

| Format class | Rule | Source | Rating |
|---|---|---|---|
| unsigned integer components, 1 to 16 bits | component value divided by 2^n - 1, as a float in 0 to 1 | R5xx p. 227: `POW2FIX2FLT` 0 "divide by pow2-1 for fix2float (default)", for 8-bit components; carried over to every width and to the R3xx | established for 8-bit on the R5xx; inferred for the rest |
| signed integer components | signed by the `SIGNED_COMPn` bit; two's complement is the natural reading, the scale to -1 to 1 is not stated | R3xx p. 53 | unknown |
| 16f and 32f | S10E5 and S23E8 floats, returned as they are | R3xx p. 67 (the shader output formats name the same widths) | inferred |
| a component the format lacks | not read; the select constants 0 and 1 fill the gap | 4.2 | software expectation |
| Y, YUV | selects, sign and gamma are ignored; `YUV_TO_RGB` converts | R3xx p. 53 to 55 | established |

Mesa's YUV paths: UYVY uses `YVYU422` and YUYV uses `VYUY422` with `YUV_TO_RGB` (bit 22) set, alpha 1; R8G8_B8G8 and G8R8_G8B8 use the same two without the conversion (`r300_texture.c:228-255`). Software expectation.

### 4.4 Block-compressed formats

| `TXFORMAT` | Format | Block | Alpha | Linux size rule | Rating |
|---|---|---|---|---|---|
| 15 | DXT1 | 4 by 4 texels in 8 bytes | one value of 15 serves both DXT1_RGB and DXT1_RGBA; the alpha channel comes from the select fields built from the Gallium format's own swizzle (not read for DXT1_RGB) | 8-byte blocks, at least 4 blocks per row (`r100.c:2139-2143`) | block size from Linux, established (code); alpha handling software expectation |
| 16 | DXT3 | 4 by 4 in 16 bytes | explicit 4-bit alpha | 16-byte blocks, at least 2 blocks per row (`r100.c:2144-2147`) | same |
| 17 | DXT5 | 4 by 4 in 16 bytes | interpolated alpha | same | same |
| 31 (R420) | ATI2N | 4 by 4 in 16 bytes | two channels | same as DXT3 and DXT5 | same |

Rows are 32-byte aligned like every texture row (R5xx p. 13). Mesa never tiles a compressed texture: `r300_setup_tiling` returns before setting any tile bit for a format that is not plain (`r300_texture_desc.c:498-500`), so a compressed texture is macro-linear and micro-linear. Software expectation.

Mesa passes the DXT channel order differently on the two chips: on the R420 and the R5xx it sets `TX_FILTER1` bit 21 (`R400_DXTC_SWIZZLE_ENABLE`) on every compressed format and builds its selects with components 0 and 2 exchanged; on the R300 and R350 it builds the plain selects and leaves the bit clear (`r300_state_derived.c:888-892`, `r300_texture.c:128-176`, `r300_chipset.c:129`). The reason is not stated anywhere read: unknown. It matters only to a model that decodes DXT, since a model that never sees the bit can decode in one order.

### 4.5 `TX_FORMAT0` and `TX_FORMAT2` bits that go with a format

| Register | Bits | Field | Meaning | Source | Rating |
|---|---|---|---|---|---|
| `TX_FORMAT0` | 10:0, 21:11 | `TXWIDTH`, `TXHEIGHT` | size minus one; 2048 largest on the R3xx, 4096 on the R5xx with the `TX_FORMAT2` extension bits | R3xx p. 52; R5xx p. 223 | established |
| `TX_FORMAT0` | 31 | `TXPITCH_EN` | use `TX_FORMAT2.TXPITCH` (minus one, in texels) for addressing | R3xx p. 52, 56 | established |
| `TX_FORMAT2` | 13:0 | `TXPITCH` | pitch in texels, minus one. For a compressed format Mesa gives the width in texels (`r300_stride_to_width`) | R3xx p. 56; `r300_texture_desc.c:213-216` | established; compressed use software expectation |
| `TX_FORMAT2` | 14 | `TXFORMAT_MSB` | selects the second bank of 32 formats (R5xx only) | R5xx p. 227 | established for the R5xx; not defined for the R300, R350 or R420 |
| `TX_FORMAT2` | 15, 16 | `TXWIDTH_11`, `TXHEIGHT_11` | bit 11 of the size, for 4096-texel images (R5xx only) | R5xx p. 227 | established for the R5xx |
| `TX_FORMAT2` | 17 | `POW2FIX2FLT` | divide by 2^n instead of 2^n - 1 in the integer-to-float step, for 8-bit components (R5xx only) | R5xx p. 227 | established for the R5xx |

`TX_OFFSET` bits 1:0 are the endian swap: 0 none, 1 16-bit, 2 32-bit, 3 half-dword. Mesa writes none on a little-endian host and, on a big-endian host, picks swap 1 for 16-bit formats and 2 for 32-bit formats, with no swap for 8-bit, compressed and "array" formats (`r300_texture.c:56-120`). Software expectation. The surface swap fields `RB3D_COLORPITCH` 20:19 and `ZB_DEPTHPITCH` 20:19 use the same four values.

## 5. Address layout at 8, 16 and 64 bits per pixel

The geometry of a micro block is established by AMD's R5xx guide and Mesa's alignment table, and the order of 32-byte blocks inside a 2 KiB macro tile is the software expectation the tiling page carries ([section 4.4](r300-tiling.md)). This page adds nothing to the evidence for that order; it only extends the worked tables.

| Bytes per pixel | Micro linear | Micro tiled | Micro square | Macro tile, linear micro | Macro tile, tiled micro | Macro tile, square micro |
|---|---|---|---|---|---|---|
| 1 | 32 by 1 | 8 by 4 | none | 256 by 8 | 64 by 32 | |
| 2 | 16 by 1 | 8 by 2 | 4 by 4 | 128 by 8 | 64 by 16 | 32 by 32 |
| 4 | 8 by 1 | 4 by 2 | none | 64 by 8 | 32 by 16 | |
| 8 | 4 by 1 | 2 by 2 | none | 32 by 8 | 16 by 16 | |
| 16 | 2 by 1 | none | none | 16 by 8 | | |

Inside a block pixels run in raster order from the top left, x fastest, for every tiled case (the micro tiler of Mesa 7.11.2, `radeon_tile.c:38-190`, which covers 8, 16, 32, 64 and 128 bits). Software expectation.

Offset bits `a10..a0` inside a 2 KiB macro tile for each case, as XORs of pixel-coordinate bits (`x0` is the least significant bit of x; `x6`, `y3` and the like can lie outside the tile and carry the parity of its column and row). The 8-bit and 16-bit rows were reproduced from the block function and equal the rows of the tiling page; the 64-bit and 128-bit rows are new:

| Case | a0 | a1 | a2 | a3 | a4 | a5 | a6 | a7 | a8 | a9 | a10 | Tile index |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 8 bit, micro linear (256x8) | x0 | x1 | x2 | x3 | x4 | x5 | y0 | x6^y2 | x7^y1 | x7^y3 | x8^y2 | `(y>>3)*(P/256) + (x>>8)` |
| 8 bit, micro 8x4 (64x32) | x0 | x1 | x2 | y0 | y1 | x3 | y2 | x4^y4 | x5^y3 | x5^y5 | x6^y4 | `(y>>5)*(P/64) + (x>>6)` |
| 16 bit, micro linear (128x8) | 0 | x0 | x1 | x2 | x3 | x4 | y0 | x5^y2 | x6^y1 | x6^y3 | x7^y2 | `(y>>3)*(P/128) + (x>>7)` |
| 16 bit, micro 8x2 (64x16) | 0 | x0 | x1 | x2 | y0 | x3 | y1 | x4^y3 | x5^y2 | x5^y4 | x6^y3 | `(y>>4)*(P/64) + (x>>6)` |
| 16 bit, square 4x4 (32x32) | 0 | x0 | x1 | y0 | y1 | x2 | y2 | x3^y4 | x4^y3 | x4^y5 | x5^y4 | `(y>>5)*(P/32) + (x>>5)` |
| 64 bit, micro linear (32x8) | 0 | 0 | 0 | x0 | x1 | x2 | y0 | x3^y2 | x4^y1 | x4^y3 | x5^y2 | `(y>>3)*(P/32) + (x>>5)` |
| 64 bit, micro 2x2 (16x16) | 0 | 0 | 0 | x0 | y0 | x1 | y1 | x2^y3 | x3^y2 | x3^y4 | x4^y3 | `(y>>4)*(P/16) + (x>>4)` |
| 128 bit, micro linear (16x8) | 0 | 0 | 0 | 0 | x0 | x1 | y0 | x2^y2 | x3^y1 | x3^y3 | x4^y2 | `(y>>3)*(P/16) + (x>>4)` |

Rating: software expectation for every row (same single source for the block order as the tiling page), established for the sizes. `P` is the pitch in pixels, a multiple of the macro tile width. Without macro tiling the address is `(mby * (P / mw) + mbx) * 32 + in-block offset` with `mbx = x / mw`, `mby = y / mh`.

Test vectors (byte offset of pixel (x, y) from the surface base), pitch given in pixels; every case has an odd number of macro tiles per row where macro tiled:

| Case | P | (0,0) | (5,3) | (31,31) | (33,17) | (100 mod P,37) | (130 mod P,70) |
|---|---|---|---|---|---|---|---|
| 8 bit, micro 8x4, no macro | 96 | 0x0 | 0x1d | 0xaff | 0x689 | 0xd8c (x 4) | 0x1a12 (x 34) |
| 8 bit, macro 256x8 | 768 | 0x0 | 0x145 | 0x4fdf | 0x3061 | 0x6464 | 0xc682 |
| 8 bit, macro 64x32 and micro 8x4 | 192 | 0x0 | 0x1d | 0x57f | 0x789 | 0x254c | 0x4052 |
| 16 bit, macro 32x32 and square 4x4 | 96 | 0x0 | 0x3a | 0x67e | 0x88a | 0x1a68 (x 4) | 0x3c54 (x 34) |
| 16 bit, macro 64x16 and micro 8x2 | 192 | 0x0 | 0x5a | 0x1f7e | 0x1912 | 0x3e18 | 0x7144 |
| 64 bit, micro 2x2, no macro | 96 | 0x0 | 0x658 | 0x5bf8 | 0x3218 | 0x6c50 (x 4) | 0xd420 (x 34) |
| 64 bit, macro 32x8 | 96 | 0x0 | 0x168 | 0x4c78 | 0x3c48 | 0x64e0 (x 4) | 0xc990 (x 34) |
| 64 bit, macro 16x16 and micro 2x2 | 48 | 0x0 | 0xd8 | 0x2078 | 0x2a18 | 0x3190 (x 4) | 0x7160 (x 34) |

For the cases with P below 130, `130 mod P` is 34 and `100 mod P` is 4. The 32-bit ARGB8888 vectors are in the tiling page. Every row of this table follows from the block function above.

**Confirming 16 bits.** The block function reproduces all three 16-bit rows of the tiling page, the micro blocks equal Mesa 26.2.4's alignment table entry for entry (`r300_texture_desc.c:20-60`), and every 16-bit layout maps a surface densely and injectively with odd and even tile counts. That confirms the table's internal consistency, not the block order. Mesa 26.2.4 picks the square micro block for every 2-byte format (`r300_texture_desc.c:508-515`); the old Mesa tiler used it for depth only and the 8 by 2 block for colour, which is the block the display accepts (the tiling page, section 4.1).

## 6. Rules per format

### 6.1 What the write path does

The shader result reaches the colour buffer as four 8-bit lanes (C4_8) for every 8-, 16- and 32-bit format, so the conversion to a narrower stored width happens in the buffer after blending. Mesa's own 1:1 copies rely on that conversion being exact for truncation (6.2), and on the blender reading a destination pixel back and widening it.

| Step | Rule | Source | Rating |
|---|---|---|---|
| Shader to 8-bit | the guide names C4_8 and says nothing of rounding; a model rounds to nearest | R3xx p. 67 | unknown |
| Alpha test | compare the 8-bit shader alpha with `AF_VAL` before the colour buffer, using the 8 bits and not the stored width | R3xx p. 17 | established for the compare; the stage is inferred |
| Blend | factors and combines per R3xx p. 9 to 11; blends the 8-bit lanes against the stored pixel widened to 8 bits (the widening is unknown; replicating the top bits is the natural stand-in) | R3xx p. 9 to 11 | established (functions); unknown (the arithmetic) |
| Narrow to the stored width | `RB3D_DITHER_CTL.DITHER_MODE` for the colour lanes, `ALPHA_DITHER_MODE` for the alpha lane; see 6.2 | R3xx p. 15 | established for the register; the arithmetic unknown |
| Colour mask | a masked lane keeps the stored bits; a mask of 0 for every used lane discards the quad | R3xx p. 14 | established |
| Logic op | `RB3D_ROPCNTL` replaces the blender when enabled (the guide says the ROP is a 2D-style code replicated into a ROP3) | R3xx p. 16 | established |

### 6.2 Dither, truncate, round

| Item | Register, bit, value | Meaning | Source | Rating |
|---|---|---|---|---|
| Colour dither | `RB3D_DITHER_CTL` bits 1:0 (0x4e50) = 0, 1, 2 | truncate, round, LUT dither; 3 reserved | R3xx p. 15 | established |
| Alpha dither | `RB3D_DITHER_CTL` bits 3:2 = 0, 1, 2 | same codes for the alpha lane | R3xx p. 15 | established |
| A second enable | `FG_ALPHA_FUNC` bit 20 (0x4bd4), `DITH_EN` | "Enables/Disables RGB Dithering" | R3xx p. 17 | established for the name; how it combines with the mode field is unknown |
| What Mesa writes | `RB3D_DITHER_CTL` = 0 in every blend state; `DITH_EN` clear | no dither; the code that would set LUT mode on both is commented out with the remark that neither fglrx nor the classic Mesa driver set it (`r300_state.c:555-565`) | Mesa | software expectation |
| What truncate does | mode 0 | keep the most significant bits of the 8-bit lane: a 5-bit field is the value shifted right by 3 | name only (R3xx p. 15) | inferred |
| What round does | mode 1 | add half of what is dropped and clamp to the field maximum | name only (R3xx p. 15) | inferred |
| LUT dither | mode 2 | an ordered-dither table; entries, size and indexing are in no source read | R3xx p. 15 | unknown |
| Z dither | none | the Z unit "does not have dither support", so the split colour clear (the tiling page, section 5.3) cannot be used when a dithered result is needed | R5xx p. 144 | established for the R5xx |

A 1:1 nearest copy of an n-bit component through the 8-bit shader and a truncating write returns the same component for every n from 1 to 8 (the 8-bit value is round(v * 255 / (2^n - 1)); dropping its low bits recovers v). Mesa's copy path depends on that (7.2). **A 565 or 4444 write with dither mode 0 is therefore the top 5, 6, 5 or 4 bits of each 8-bit lane**, which is the rule a model should use until a source says otherwise.

### 6.3 Alpha for a format with no alpha lane, and with a short one

| Format | Rule | Source | Rating |
|---|---|---|---|
| X8R8G8B8 and other "X" formats | the alpha lane is stored by a write unless masked, and its value is not meaningful. Mesa never reads a stored destination alpha for these formats: it rewrites the blend factors `DST_ALPHA` to `ONE` and `INV_DST_ALPHA` to `ZERO` in software, (`r300_state.c:466-474`) and uses those factors when the mask type is one of the two with an X lane (`:496-499, 541-545, 581`) | `r300_state.c` | software expectation |
| RGB565 | no alpha lane, so nothing is stored. On a little-endian host Mesa's mask type for 565 is the *with alpha* one, so it passes `DST_ALPHA` factors to the hardware unchanged; on a big-endian host it uses the *without alpha* one (`r300_texture.c:882-888, 901-909`). What the buffer returns as destination alpha for a 565 pixel is unknown | `r300_texture.c` | unknown |
| ARGB1555 | one alpha bit: alpha 8 bits narrowed by the alpha dither mode, so with truncate the stored bit is bit 7 of the 8-bit alpha (a value of 128 or more stores 1); on read the bit widens to 0 or 255 (inferred) | R3xx p. 15 | inferred |
| ARGB4444 | four alpha bits, narrowed by the alpha dither mode, widened by replication on read | R3xx p. 15 | inferred |
| I8, A8, L8, UV88 | the one or two lanes are stored; the other lanes are not stored, so blending reads zero for them. A8 stores C2 as alpha, and L8A8 stores R in C2 and A in C0 | `r300_texture.c:716-735` | software expectation |

Alpha test and alpha-to-mask act on the shader's alpha before the buffer, so they are independent of the stored format (R3xx p. 17).

### 6.4 Blending and the formats that can do it

`r300_is_blending_supported` allows a render target to be blended only if it is plain, unsigned, normalised, 4 to 10 bits per channel and has three or more channels, or is R8G8, or has one channel (`r300_screen.c:220-255`). FP16 blending is R5xx only (`r300_screen.c:233-237`), so the R300, R350 and R420 cannot blend a 16-bit float target, and Mesa builds a "no clamp" variant of the blend state for float targets that writes the colour mask as RGBA (`r300_state.c:595-613`). The blend factors and combine functions are established (R3xx p. 9 to 11), including D3D codes 1 to 10 and GL codes 32 to 41 and 43 to 46 for both `SRCBLEND` and `DESTBLEND`, with D3D 11 to 13 and GL 42 (alpha saturate) legal only on the source side (R3xx p. 9 to 11).

## 7. The set Mesa 26.2.4 needs

All values below assume a little-endian host, which is the Prism's Linux. A big-endian host adds the swap fields of section 4.5 and a different lane choice for 565 and 1555 (`r300_texture.c:56-120, 249-255, 784-796`); not needed here.

### 7.1 Default GL or GLES visual

On an R300, R350 or R420, which are not R5xx, `r300_is_format_supported` rejects 2101010 as a render target (`r300_screen.c:352-353`), and the Gallium DRI frontend builds its configs from the formats that pass (`dri_screen.c:321-343, 433-438`), crossed with the depth formats the driver supports (`dri_screen.c:364-386`). The result:

| Item | Formats | `COLORFORMAT` or `DEPTHFORMAT` | Rating |
|---|---|---|---|
| Colour, GLX and EGL | B8G8R8A8, B8G8R8X8, B5G6R5, B5G5R5A1, B4G4R4A4 | 6, 6, 4, 3, 15 | software expectation |
| Colour, EGL and GBM with RGBA ordering | R8G8B8A8, R8G8B8X8 | 6 | software expectation |
| Colour, never on these chips | 2101010 (refused), sRGB render targets (the translator has no sRGB case, `r300_texture.c:493-603`) | | software expectation |
| Colour, only on request | R16G16B16A16 and R16G16B16X16 float (`COLORFORMAT` 10 with C4_16_FP): accepted as a render target, offered as a config only when the loader asks for FP16, not blendable on these chips | 10 | software expectation |
| Depth and stencil | Z16 (Z16_UNORM), X8Z24 (depth 24, no stencil), S8_UINT_Z24 (depth 24, stencil 8) | 0, 2, 2 | software expectation |
| The default GLX visual | 32-bit B8G8R8A8 or B8G8R8X8, double buffered, S8_UINT_Z24 | 6 and 2 | inferred (the first config of the list that passes) |

### 7.2 `glTexImage`, `glReadPixels`, and blits

Uploads and read-backs of a tiled surface go through `resource_copy_region`, which is a **textured draw**, not a CPU swizzle: Mesa makes a linear staging texture for the transfer and draws a quad that samples one surface and renders into the other (`r300_transfer.c:99-160, 176-200`, `r300_blit.c:566-712`). It changes the format so that the hardware can do it:

| Surface | Sampled as | Rendered as | Rating |
|---|---|---|---|
| any plain format that is not both a sampler and a render format (in practice the depth and stencil formats) | the destination's format, replaced by 1 byte: I8 (`TXFORMAT` 0); 2 bytes: B4G4R4A4 (10); 4 bytes: B8G8R8A8 (12); 8 bytes: R16G16B16A16_UNORM (14) | 1 byte: I8 (`COLORFORMAT` 9); 2 bytes: B4G4R4A4 (15); 4 bytes: B8G8R8A8 (6); 8 bytes: R16G16B16A16_UNORM (10) | software expectation (`r300_blit.c:609-637`) |
| DXT1 | RGBA8 with one texel per two pixels of width, height divided by 4 | RGBA8 | software expectation (`r300_blit.c:638-669`) |
| DXT3, DXT5 | RGBA8 with one texel per block of 4 pixels of width, height divided by 4 | RGBA8 | software expectation |
| any other format | itself | itself | software expectation |

So a model needs the sampler codes 0, 10, 12 and 14 with the render targets 9, 15, 6 and 10 for the substitutions (a Z24S8 copy is a BGRA8 copy, a Z16 copy a 4444 copy), besides the formats of 7.1. A plain format that is both sampler and render format, such as 565, copies as itself. A 565 pixel copied as 4444 and an 8-bit pixel copied as I8 are exact only with dither mode 0, as 6.2 shows.

Format choice for a texture image (`st_format.c:264-445`): GL_RGBA8 goes to R8G8B8A8 first, then B8G8R8A8; GL_BGRA to B8G8R8A8; GL_RGB to R8G8B8X8, then B8G8R8X8, then B5G6R5; GL_RGB565 to B5G6R5; GL_RGBA4 to B4G4R4A4; GL_RGB5_A1 to B5G5R5A1; GL_ALPHA8, GL_LUMINANCE8, GL_LUMINANCE8_ALPHA8 and GL_INTENSITY8 to A8, L8, L8A8 and I8; the S3TC enums to DXT1, DXT3 and DXT5; depth to Z16 or X8Z24 and depth-stencil to S8_UINT_Z24. Each choice is the first of its list that the driver supports as a sampler. Software expectation.

### 7.3 Linux and the X server

| Consumer | Format | Source | Rating |
|---|---|---|---|
| fbdev console, 8 MiB of VRAM or less | 8-bit palette (`CRTC_GEN_CNTL` pixel width 2) | `radeon_drv.c:354-355` | software expectation |
| fbdev console, a 32 MiB or smaller board, or an RN50 | RGB565 (pixel width 4) | `radeon_drv.c:356-357` | software expectation |
| fbdev console, anything larger (a FireGL X1, X2 or X3 has 128 or 256 MiB) | the driver passes no format, so the DRM client picks its default, XRGB8888 (pixel width 6), and the mode config's preferred depth is 24 | `radeon_drv.c:358-361`, `radeon_display.c:1613`; the client's own default is not read here | software expectation (the 32-bit choice inferred) |
| Xorg with xf86-video-ati | depth 16 gives RGB565 (`DRM_FORMAT_RGB565`), depth 15 XRGB1555, depth 24 XRGB8888, depth 30 XRGB2101010 (refused by Linux on the R300 to R420), depth 32 ARGB8888; the driver hands the depth and bits per pixel to `drmModeAddFB` (`drmmode_display.c:351-353, 534, 1374`) and the DRM core maps them (`drm_fourcc.c:60-106`) | | software expectation |
| Scan-out | the legacy CRTC picks its pixel width from the framebuffer's bytes per pixel: 1 gives 2, 2 gives 4, 3 gives 5, 4 gives 6; the value 3 (ARGB1555) is never written, because the switch tests `cpp * 8` and its 15-bit case cannot match, so an XRGB1555 framebuffer is displayed as RGB565 (`radeon_legacy_crtc.c:394-410, 593-610`) | | established (code); the consequence is inferred |
| Xorg 2D acceleration | destination formats A8R8G8B8, X8R8G8B8 and the byte-order variants (`COLORFORMAT` 6), R5G6B5 (4), A1R5G5B5 and X1R5G5B5 (3), A8 (9); source formats those plus A8 as `TX_FMT_8` with alpha from component 0 | `radeon_exa_render.c:123-136, 165-190` | software expectation |

Scan-out reads the 16-bit and 32-bit pixel widths 4 and 6 in the CRTC and not the `COLORFORMAT` field of the colour buffer, so a model that scans out a 16-bit buffer does it by CRTC pixel width: 2 palette 8-bit, 3 ARGB1555, 4 RGB565, 5 RGB888, 6 ARGB8888 (inferred from the Linux values, `radeon_legacy_crtc.c:394-410`).

## 8. What a model that today accepts one colour format must add

Written for a model that runs ARGB8888 colour, Z16 and Z24S8 depth and the six texture codes 0, 3, 6, 10, 11 and 12 (the model's own list), and refuses everything else with a note. In the order Mesa needs them.

| Item | Need | What to add | Evidence |
|---|---|---|---|
| Colour lanes: RGBA order, with `C(k)_SEL` | default GL on EGL and GBM; the model already reads the four selects | nothing for RGBA8888 if the selects are honoured as 2.2 says | 2.2 |
| Colour 565 and 4444 | the 16-bit visual, and every 16-bit blit | store narrowing with dither mode 0 (6.2); read-back widening for blends and the mask; the tiled 16-bit layouts already exist | 2.1, 6.2 |
| Colour 1555 | 15-bit depth, GL_RGB5_A1 | same, with one alpha bit | 2.1, 6.3 |
| Colour I8 and UV88 | blits of 1-byte and 2-byte data, A8 and L8 renders, R8G8 | one lane (C2) or two (C2, C0); mask by stored lane | 2.3 |
| Colour 64-bit (10) | the 8-byte blit substitute | 16-bit lanes; four 16-bit unorm lanes (C4_16) | 7.2 |
| Colour FP16, FP32 | HDR, GL_ARB_texture_float | C4_16_FP and C4_32_FP | 2.2; blending on R5xx only |
| ARGB2101010, I10, ARGB10101010, UV1010 | none on these chips | refuse with a note | 2.1 |
| Depth | Z16 and Z24S8 already; formats 1 and 3 to 15 | refuse format 1 unless Hyper-Z is modelled | 3.1 |
| Textures 1, 4, 14 | Z16, Z24S8 and R16G16 as a depth texture; 64-bit blit source | 16-bit and 32-bit unsigned components, `Y16X16` depth with component 1 | 3.2, 4.1 |
| Textures 2, 5, 7, 8, 9, 13 | GL_RGB10_A2, 3_3_2 | packed components with the stated widths | 4.1 |
| Signed components and gamma | SNORM textures, sRGB textures | the sign bits and the 8-bit gamma removal; the curve is unknown | 4.2 |
| DXT1, DXT3, DXT5 (15, 16, 17) | compressed GL textures; the blit path reads them as 4-byte texels | the S3TC block decode and the linear layout; R420 sets `TX_FILTER1` bit 21 | 4.4 |
| Float textures 24 to 30, YUV 19 to 21, ATI2N 31 | HDR, video | after the above | 4.1 |
| Byte swap | none on a little-endian host | keep refusing | 4.5 |
| Dither, `FG_ALPHA_FUNC.DITH_EN`, ROP | none for Mesa | keep refusing; the LUT is in no source | 6.2 |

## 9. Unknowns

| Unknown | Why it matters | Routes tried |
|---|---|---|
| The arithmetic of truncate, round and LUT dither and of the 8-bit to n-bit narrowing | exact pixel values of 565, 1555 and 4444 writes | R3xx and R5xx guides (name only), Mesa, Linux, xf86-video-ati |
| Whether `FG_ALPHA_FUNC.DITH_EN` is a second control, a gate for the mode field or a legacy alias | whether dither can be on | same |
| The destination alpha the buffer returns for formats with no alpha lane | blending with `DST_ALPHA` on a 565 or X8 target | same; Mesa avoids it for X8 and relies on it for 565 on a little-endian host |
| Signed component scaling, and the gamma curve | SNORM and sRGB textures | AMD text names the bits only |
| What a texel select of an absent component returns | formats with fewer than four components | AMD text, Mesa never selects it |
| Why the R420 needs the DXTC swizzle bit | DXT decode order | Mesa and Linux, no explanation read |
| The in-tile block order | every tiled address | see the tiling page |
| ARGB1555 and 4444 stored-bit positions on silicon | 16-bit layouts | inferred from Mesa's pairing of the value and the Gallium format, as in 2.1 |

## 10. What a model needs from this page

1. Colour: decode `COLORFORMAT` per 2.1, take lane order and `C(k)_SEL` per 2.2, apply the colour mask by stored lane (2.3), narrow with truncate (6.2). Add 565 and 4444 first (the 16-bit visual and every blit).
2. Depth: the two formats already accepted; refuse the rest by name. Z24S8 textures read a 16-bit depth on these chips (3.2).
3. Textures: formats 0, 3, 6, 10, 11, 12 are the common set; add 1 and 4 for depth, then 13, then DXT (7.2). Honour the select fields exactly as 4.2 lists them.
4. The 8, 16 and 64-bit tiled layouts of section 5 follow the same address function as the 32-bit ones.
5. Keep dither, byte swaps, FP and 10-bit formats refused with a note until an application needs them.
