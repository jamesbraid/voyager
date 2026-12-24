# vap: vertex assembler and processor registers

The vertex assembler and processor (VAP) is the front end of the R3xx-class FireGL chips' 3D pipeline (R300 in the FireGL X1, R350 in the X2). It fetches vertices from memory or the command stream, runs the programmable vertex shader (the PVS, also "TCL", transform, clip and light), applies the viewport transform and hands primitives to the geometry assembly unit. Other names: "VAP_*" in the public headers, vertex fetcher (VF), programmable stream control (PSC), vertex store, "TCL engine". In the IRIX GL module `__R300TCLVSLoadProgram`, `__R300TCLWriteVertexShaderData`, `__R300TCLWritePointSpriteData` and the state loaders write these registers.

The register map is [registers.toml](registers.toml); [registers.md](registers.md) is the generated table. `VAP_CNTL_STATUS` (0x2140) is carried by the display unit's tables ([layout](../display/bit-layouts.md#vertex-assembly-and-processing-vap)). The programme words and the vertex shader instruction set are on the [shader formats page](../../software/opengl/r300-shader-formats.md#vertex-shader-pvs-instruction-word). Shared facts (bring-up through the ring, interrupts, stall rules) are in [cp](../cp/README.md).

Grades follow [AGENTS.md](../../AGENTS.md) section 5. **Established** means AMD's *Radeon R3xx 3D Register Reference* rev 1.0 (2008-02-25, "R3xx") or *Radeon R5xx Acceleration* rev 1.5 (2010-06-08, "R5xx") states it. A whole IRIX routine read establishes what the routine does; for what the chip does it is only **inferred**. **Established** is public Linux or Mesa code.

## What the unit does

- **Primitive and vertex fetch.** `VAP_VF_CNTL` (0x2084): `PRIM_TYPE` (3:0: 0 none, 1 point list, 2 line list, 3 line strip, 4 triangle list, 5 fan, 6 strip, 7 triangle with wFlags, 12 line loop, 13 quad list, 14 quad strip, 15 polygon), `PRIM_WALK` (5:4: 0 state-based data in the stream, 1 indices with data fetched from memory, 2 vertex list fetched from memory, 3 vertex data in the stream), `INDEX_SIZE` (11: 32-bit indices when set), `VTX_REUSE_DIS` (12, only with indices), `DUAL_INDEX_MODE` (13), `NUM_VERTICES` (31:16). Writing it starts the primitive. `VAP_VF_MIN_VTX_INDX` and `VAP_VF_MAX_VTX_INDX` clamp fetched indices. Established.
- **Arrays of structures.** `VAP_VTX_NUM_ARRAYS` (0x20c0), `VAP_VTX_AOS_ATTR` (count and stride per array, two per register, 0x20c4) and `VAP_VTX_AOS_ADDR` (address bits 31:2, 0x20c8) describe the vertex arrays; the `_even`/`_odd` names in the map are the two addresses interleaved with the attributes. Established as AMD text.
- **Programmable stream control.** `VAP_PROG_STREAM_CNTL_0..7` and `_EXT_0..7` say how each element of the vertex is read: `DATA_TYPE` (0 to 3 one to four floats, 4 bytes, 5 D3D colour with X and Z swapped, 6 two shorts, 7 four shorts, 8 and 9 packed 10-bit and 11-bit vectors), `SKIP_DWORDS`, `DST_VEC_LOC` (the vector slot), `LAST_VEC`, `SIGNED` and `NORMALIZE` (fixed to float: unsigned unnormalised 0 to 2^n-1, unsigned normalised 0 to 1, signed -2^(n-1) to 2^(n-1)-1, signed normalised -1 to 1), and in the extension the swizzle and write enable. The extension swizzle selects are 0 to 3 (X, Y, Z, W), 4 (0.0) and 5 (1.0), with 6 and 7 reserved, and the write enable is one bit per component. `VAP_PSC_SGN_NORM_CNTL` picks the signed-normalise method per slot (sixteen 2-bit fields filling bits 31:0, R3xx page 77; the R5xx guide has the same sixteen): 0 divides by 2^(n-1)-1 (so -128 of 8 bits gives a little below -1.0), 1 is the same clamped at -1.0, 2 is "no-zero", where 0 yields 1/255 for 8 bits, not 0. AMD's page 77 prints the method 2 formula as (2 value + 1) / 2^n, but its own examples (-128 gives -255/255, 127 gives 255/255, 0 gives 1/255) need the divisor 2^n - 1, which is **inferred** to be the right one. AMD does not say which slot a field belongs to: the element's `DST_VEC_LOC` is the natural reading, **unknown**, settled by an AMD document on the stream control. Established for the fields.
- **Vertex state control.** `VAP_VTX_STATE_CNTL` (0x2180): `COLOR_0_ASSEMBLY_CNTL` to `COLOR_7_ASSEMBLY_CNTL` (2 bits each, bits 15:0: 0 the vertex's own colour n, 1 user colour 0, 2 user colour 1, 3 reserved), `UPDATE_USER_COLOR_0_ENA` (16: set, the user colour 1 state is also updated when user colour 0 is written; AMD's wording, which names user colour 1 for the set case) and `USE_ADDR_IND_TBL` (18: use the address indirection table for the lower 64 dword vertex-state addresses). Established as AMD text (R3xx page 85).
- **Vertex shader.** Programme words go through `VAP_PVS_VECTOR_INDX_REG` (an 11-bit octword offset) and `VAP_PVS_VECTOR_DATA_REG` (and the 128-bit write-only alias at 0x2208); `VAP_PVS_CODE_CNTL_0` and `_1` give the first, last and last-vertex-source instructions; `VAP_PVS_CONST_CNTL` gives the constant base and maximum address (a constant address outside 0 to the maximum returns (0, 0, 0, 0)); code starts at octword 0 of the index space and the constant bank at octword 512 (R5xx page 69, which gives 1024 for R5xx itself); `PVS_XYZW_VALID_INST` and `PVS_LAST_VTX_SRC_INST` must name valid instructions and only affect scheduling; `VAP_PVS_FLOW_CNTL_*` set up to 16 control-flow entries (opcode 0 none, 1 jump, 2 loop, 3 subroutine call; the address word gives the last instruction before the redirection, the target or loop count, the last instruction of the loop or subroutine and the return point; a loop count of 0 must be a jump; the loop index register has an 8-bit unsigned start and an 8-bit signed step); `VAP_PVS_STATE_FLUSH_REG` flushes; `VAP_PVS_VTX_TIMEOUT_REG` is the number of core clocks to wait for a vertex before forcing accumulated vertices through. Established.
- **State ports.** Write-only data ports 0x2000 to 0x203c and index ports 0x2040 to 0x207c let software write vertex data into the "state" path; `VAP_VTX_ST_*` (0x2300 to 0x24ac) are the same data as registers: position, normal, colours (eight pairs), texture coordinates, fog, shininess, point size and the end-of-packet word. Established as AMD text.
- **Viewport.** `VAP_VPORT_XSCALE`, `_XOFFSET`, `_YSCALE`, `_YOFFSET`, `_ZSCALE`, `_ZOFFSET` (floats, 0x2098 to 0x20ac, and a second copy at 0x1d98 to 0x1dac) and `VAP_VTE_CNTL` (scale and offset enables per component in bits 5:0, `VTX_XY_FMT` 8, `VTX_Z_FMT` 9, `VTX_W0_FMT` 10: incoming w is not 1/w, `SERIAL_PROC_ENA` 11). Established.
- **Clip and output.** `VAP_CLIP_CNTL` (user clip planes 0 to 5 in bits 5:0, `PS_UCP_MODE` 15:14: 0 cull by the distance from the point's centre, 1 by a radius-based distance, 2 radius-based and expand and clip on intersection, 3 always expand and clip as a fan, `CLIP_DISABLE` bit 16, `UCP_CULL_ONLY_ENA` 17, `BOUNDARY_EDGE_FLAG_ENA` 18), the four guard band adjusts (`VAP_GB_VERT/HORZ_CLIP/DISC_ADJ`: floats, 1.0 for no guard band, reset 0; what a 0 discard adjust does is **unknown** ([Algorithms](#algorithms))), `VAP_OUT_VTX_FMT_0` (which of position, four colours and point size are present) and `_1` (component count of each of eight textures, 0 to 4; AMD does not give the order of the present vectors inside the output vertex or which of them reach the rasterizer's input packet: **unknown**, settled by an AMD document on the vertex format or by the IRIX validator's `RS_IP` pointers, see [rs](../rs/README.md#what-the-unit-does)), `VAP_VTX_SIZE` (dwords per vertex, used only with `PRIM_WALK` 3, vertex data in the stream), `VAP_CNTL` (PVS slots, controllers and FPUs; `VF_MAX_VTX_NUM` 21:18; `DX_CLIP_SPACE_DEF` 22). Established.
- **Limits** in public code: 256 vertex programme instructions, 256 constants and 32 temporaries; four vertex engines on the R350, six on the R420 (`VAP_CNTL` bits 11:8) (**established**, Mesa `r300_screen.c`).

## Register map

[registers.toml](registers.toml) lists the VAP registers from the R3xx reference (grade established); AMD gives one name for the array address pair and the map splits it into `vtx_aos_addr_even` and `vtx_aos_addr_odd` (the odd-numbered array's address 0x20cc). The reference counts 70 read/write registers and 13 write-only ports; the map has 76 read/write rows: 70, which is AMD's 70 less `VAP_CNTL_STATUS` (0x2140, in the display unit) plus the odd array address split above, and six `_alias` rows because each viewport scale and offset register has two addresses in AMD's table (0x2098 to 0x20ac and 0x1d98 to 0x1dac); the alias rows are the same registers, not new ones. Access is **32-bit only** for every VAP register; the other 3D blocks accept 8, 16 or 32 bits (R3xx). Established.

`VAP_VF_MAX_VTX_INDX` (0x2134) and `VAP_VF_MIN_VTX_INDX` (0x2138) take the clamp in bits 23:0 (R3xx page 82); `registers.toml` carries that field for the minimum only. `VAP_VSM_VTX_ASSM` (0x2184) is written by Mesa with every vertex layout, and by IRIX; it is not in AMD's table, and its layout is **unknown**, settled by an AMD document that names it. The QEMU model stores it only on a card with a monitor; without one, as on the Onyx4, the write is noted as to an undefined register (QEMU's manual page `docs/system/mips/sgi/hardware/ati-r300.rst`, "The stream Linux and Mesa send", at sgi-origami 632d1149b12c).

## Reset values

From AMD's default column (**established** as AMD text, **inferred** for these boards): `VAP_CNTL.VF_MAX_VTX_NUM` 9 (so `VAP_CNTL` is 0x240000), `VAP_PVS_VTX_TIMEOUT_REG` 0xFFFFFFFF, `VAP_VF_MAX_VTX_INDX` 0xFFFFFF; every other field 0x0, the vertex state registers (`VAP_VTX_ST_*`) included. The TOML carries these as register resets, except for the write-only ports and write-only state registers, whose 0x0 default cannot be read back and is not recorded. The programme and constant memory have no stated default. A value read after the IRIX 3D stack has run is not a reset value.

## What IRIX does

- **Per draw.** `__R300UpdateHWState` writes `VAP_OUT_VTX_FMT_0` and `_1`, `VAP_VTX_SIZE`, `VAP_VTX_STATE_CNTL`, `VAP_CLIP_CNTL` and the status word at 0x2140; the state initialiser shadows `VAP_VTE_CNTL` as 0x43f (x, y, z scale and offset enables and the pre-multiplied formats) ([loaders](../../software/model-contract/r300-stream-state-loaders.md#__r300updatehwstate-0x7cf5a0), [initialiser](../../software/model-contract/r300-stream-state-loaders.md#__r300initregs-0x7d81b0)). **Established.**
- **Draws.** The draw packets build `VAP_VF_CNTL` words (a clear is one point: 0x10031 with an immediate vertex packet) and the vertex pointer packet 0x2f loads the array descriptions ([packets](../../software/model-contract/r300-stream-pm4-packets.md#3d_load_vbpntr-0x2f), [VF_CNTL word](../../software/model-contract/r300-stream-pm4-packets.md#3d_draw_vbuf-0x28-and-3d_draw_indx_2-0x36-the-vf_cntl-word)). **Established** for the routines read.
- **Vertex programmes** reach the PVS through the index and data registers by type-0 packets ([how they reach the PVS](../../software/opengl/r300-command-stream.md#vertex-programs-how-they-reach-the-pvs)); `VAP_PVS_CODE_CNTL_0` (first instruction, XYZW-valid instruction, last instruction), `VAP_PVS_CODE_CNTL_1` (last vertex-source instruction) and `VAP_PVS_CONST_CNTL` (constant base offset and maximum constant address) hold the programme limits. `VAP_PVS_VTX_TIMEOUT_REG` is written in the second state block. **Established** for the registers named; the programme words are on the shader page.
- **Point sprites** use the vertex state index 0x406 (1030) with four floats on the data port ([points](../../software/linux-sn2/r300-points.md#7-what-the-irix-driver-does-where-it-settles-a-rule)). The writer (`__R300TCLWritePointSpriteData`) emits four words: two reciprocal terms `1 / (2 x s)` for the two viewport scale floats `s` of the context (0 when a scale is 0), the GL point size, and the square root of the sum of squares of the two reciprocal terms. That the two scales are the viewport half-width and half-height (the second negated, so its term is negative) is **inferred** from where the context's viewport update stores them. **Established**, constant-offset stores in the 64-bit GL module; the 32-bit modules were not decoded.
- **Status word.** The per-draw loader writes `VAP_CNTL_STATUS` (0x2140), which holds `VC_SWAP`; the state initialiser stores 0 to its shadow and no other store to it exists, so the context loader writes 0 (no vertex swap, no PVS bypass). The direct-draw paths (pixel draws, the pixel-shader draw, the fast read-back, texture-rectangle drawing and the override-rendering helper) write 0x100 instead, which sets the PVS bypass bit and leaves `VC_SWAP` 0, and the multisample resolve writes 0. IRIX therefore never sets `VC_SWAP` ([Byte order](#byte-order)). **Established**, constant-offset stores in both GL modules.

## Bring-up sequence and ordering

Programmed through the ring after the CP starts; the IRIX start-up zeroes 0x2140 with a plain register store through the aperture in `FGLInitCP`, not as a ring write ([layout](../display/bit-layouts.md#vertex-assembly-and-processing-vap); [bring-up](../cp/README.md#bring-up-through-the-command-processor)). The vertex formats here and `RS_COUNT` must describe the same rasterizer packet ([rs](../rs/README.md#bring-up-sequence-and-ordering)). A primitive begins when `VAP_VF_CNTL` is written, so the array descriptions, `VAP_VTX_SIZE` and the output format come first. For non-textured, non-coloured primitives set the output format to none and `RS_COUNT` to 0 (R5xx 10.2.2). On R5xx, `PS3_VTX_FMT` writes need two register writes before a `VAP_VF_CNTL` write (R5xx 10.9.5).

## Interrupts and DMA

The VAP raises no interrupt. It fetches vertex and index data from memory by bus-master reads on its own (the vertex fetcher, with `VC_FORCE_PREFETCH` and per-array fetch-size bits in `VAP_VTX_NUM_ARRAYS`); there are no descriptors beyond the array registers above. Established as AMD text for the registers; the bus address space (physical or through the GART) is **unknown** for the fetcher, settled by an AMD document naming the fetcher's address translation. IRIX uses card-reachable bus addresses made with `pciio_dma_addr` ([GART layout](../../software/model-contract/r300-engine-facts.md#3-gart-layout)).

## Byte order

`VAP_CNTL_STATUS.VC_SWAP` (bits 1:0, register 0x2140) swaps fetched vertex data: 0 none, 1 16-bit (0xAABBCCDD becomes 0xBBAADDCC), 2 32-bit (0xDDCCBBAA), 3 half-dword (0xCCDDAABB). Established as AMD text. Programme and register writes are plain 32-bit words ([byte order](../cp/README.md#byte-order)). IRIX never sets `VC_SWAP` for the big-endian host (**established**, [what IRIX does](#what-irix-does)); how vertex data reaches the chip in the right byte order is not traced.

## Error behaviour

No register reports an error. Index values outside `[MIN_INDX, MAX_INDX]` are clamped to the nearest bound (AMD, "the fetch index is set to MAX_INDX"). A vertex that never arrives is flushed after `VAP_PVS_VTX_TIMEOUT_REG` clocks. `VAP_CNTL_STATUS` has busy bits (PVS 11, vertex store 24, reciprocal 25, viewport engine 26, memory interface 27, vertex cache 28, fetcher 29, register pipeline 30, VAP 31) for the idle waits. Behaviour for invalid `PRIM_TYPE` values 8 to 11 is **unknown** (AMD calls them unused).

## Timing and ordering

See [stalls](../cp/README.md#timing-and-ordering-of-3d-register-writes). VAP registers are not on AMD's stall lists. Index ports and data ports are write-only and take one dword per write, so order matters; the 128-bit data and programme aliases write four dwords at a time.

## Revision differences

R300 and R350: the VAP registers in the table. R350: four vertex engines. R420: six vertex engines and no programme padding ([R420 delta](../../software/linux-sn2/r420-delta.md#31-vertex-program-pvs)). R5xx: shader model 3 (`PS3_VTX_FMT`, flow control changes) and the `GA_IDLE` note (R5xx 10.1.9). **Established** except where AMD's text is cited.

## Pixel formats and arithmetic

- **Input formats:** the `DATA_TYPE` and normalise table above; packed 10-bit values are 3 x 10 bits (bits 9:0, 19:10, 29:20, w = 1.0) and the 11/11/10 type is x 10:0, y 21:11, z 31:22. Established as AMD text.
- **Vertex arithmetic:** the registers hold IEEE single-precision floats (R3xx table), and the PVS computes in single precision (**inferred**); the reciprocal engine and the viewport transform are separate units in the busy list. The PVS instruction word and its operations are on the [shader formats page](../../software/opengl/r300-shader-formats.md#vertex-shader-pvs-instruction-word); the exact rounding of the vector and scalar operations is **unknown**, settled by an AMD document defining the vertex ALU's rounding; no shipped software depends on it.

## Algorithms

- **Viewport transform:** x, y and z are multiplied by 1/w (unless the format bits say they already are), scaled and offset per the enables in `VAP_VTE_CNTL`.
- **Guard band:** the four `VAP_GB_*_ADJ` floats set the clip and discard distances beyond the viewport; the discard form Mesa assumes is **inferred** ([rule 7](../../software/linux-sn2/r300-inferred-rules.md#8-rule-7-the-guard-band-discard-form)). The IRIX GL module always sets both discard adjusts to 1.0: at state setup, buffer revalidation and viewport update, where only the clip adjusts take computed ratios (**established**, `fglrx_dri.so` `__R300InitRegs` 0x78a0cc to 0x78a0e8, `__R300ValidateBufferRegs` 0x7880e0 and 0x7880e8, `__R300UpdateViewportState` 0x780d30 and 0x780d38). So neither it nor Mesa sends 0. **Unknown:** what a 0 discard adjust does on the chip (cull every off-centre point, or no test); settled by an AMD document on the vertex clip stage, or by drawing on a real card a point off the viewport centre with `VAP_GB_*_DISC_ADJ` 0.
- **Clip planes:** six user planes enabled in `VAP_CLIP_CNTL`; `CLIP_DISABLE` turns clipping off (Mesa's clears and blits use it).

## Errata and driver workarounds

- **`PS3_VTX_FMT` and `PS3_TEX_SOURCE`** (R5xx 10.9.5): two register writes before a draw avoid hangs. R5xx only.
- **`VAP_PVS_VTX_TIMEOUT_REG`** has a default of 0xFFFFFFFF (R3xx guide); IRIX writes it from the context loader: the state initialiser stores 0 and then 0xffff to the shadow, so the value written is 0xffff (**established**).
- **Short vertex programmes.** Mesa pads a programme to at least four instructions with NOPs on the R3xx because a shorter one "can hard-lock r3xx GPUs" (Mesa comment; **established**, `r3xx_vertprog.c`, [R420 delta](../../software/linux-sn2/r420-delta.md#31-vertex-program-pvs)). The R420 needs no padding.
- No other VAP erratum is recorded for the R300 or R350 in public Linux or Mesa code.

## Board wiring

Not applicable: the unit is inside the chip and has no pins.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence and ordering](#bring-up-sequence-and-ordering) |
| interrupts | [Interrupts and DMA](#interrupts-and-dma) (the unit has no interrupt source of its own; the chip-wide sources are in [cp interrupts](../cp/README.md#interrupts)) |
| DMA and descriptor formats | [Interrupts and DMA](#interrupts-and-dma) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [What IRIX does](#what-irix-does) |
| pixel formats and arithmetic | [Pixel formats and arithmetic](#pixel-formats-and-arithmetic) |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](../cp/README.md#board-wiring) (the unit is inside the chip and has no pins of its own) |

Checklist: complete

## Cold read

Last read at cdb1b6d60947 on 2026-12-24: 6 gaps fixed, 3 hardware-only, 11 model approximations listed below. Partial: what a zero guard band discard adjust does on the chip.

- Output vertex order: the model reads the output vertex as position, point size, colours, then textures by index. The page calls the order unknown.
- Vertex arithmetic: the model runs the vertex unit on truncating FP32, with no denormals or NaNs. The page calls the rounding unknown.
- Guard band zero: the model tests only a point's centre against the discard adjusts and applies no test where one is zero; the page calls that value unknown.
- Constant bank: the model reads from octword 0x200 plus the base and ignores the maximum in bits 23:16, so it does not return zero past the maximum as the page says.
- Index clamp: VAP_VF_MIN/MAX_VTX_INDX are stored only. The model does not clamp indices, against the page's established clamp.
- Vertex timeout: VAP_PVS_VTX_TIMEOUT_REG is stored only. The model has no clock to time out against.
- Flow control: jump, loop, subroutine and the loop index are refused as a decode error.
- Stream types 6 to 9 and signed elements are refused, and PSC_SGN_NORM_CNTL is not read.
- Reset: the model leaves every VAP register at 0, so VAP_CNTL reads 0 where the page gives 0x240000.
- User clip planes and culling against them are refused, as is clipping with pre-divided coordinates.
- VAP_VSM_VTX_ASSM (0x2184) is stored and read back only on a card with a monitor. Its layout is unknown.
