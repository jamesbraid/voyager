# us: fragment shader (unified shader) registers

The fragment shader (US) of the R3xx-class FireGL chips (R300 in the FireGL X1, R350 in the X2) runs the per-pixel programme: texture instructions and ALU instructions over a pixel stack frame of registers, in up to four indirection levels, then writes up to four render-target colours and an optional depth (W). Other names: "US_*" in the public headers, the pixel shader or fragment program unit, the ALU and texture instruction memories, "R300_US_*" in Mesa, in the IRIX GL module `__R300ProgramPixelShader`, `__R300LoadPixelShaderProgram` and `__R300LoadCachedPSProgToHwRegs`.

The register map is [registers.toml](registers.toml); [registers.md](registers.md) is the generated table. Instruction word layouts and the fragment arithmetic have their own pages: [shader formats](../../software/opengl/r300-shader-formats.md#fragment-shader-us-words) and [fp24](../../software/linux-sn2/r300-fp24.md). Shared facts (widths, bring-up through the ring, interrupts, byte order, stall rules) are in [cp](../cp/README.md). The units on either side are [rs](../rs/README.md) (inputs) and [tx](../tx/README.md) (texture reads).

Grades follow [AGENTS.md](../../AGENTS.md) section 5. **Established** means AMD's *Radeon R3xx 3D Register Reference* rev 1.0 (2008-02-25, "R3xx") or *Radeon R5xx Acceleration* rev 1.5 (2010-06-08, "R5xx") states it. A whole IRIX routine read establishes what the routine does; for what the chip does it is only **inferred**. **Established** is public Linux or Mesa code.

## What the unit does

- **`US_CONFIG`** (0x4600): `NLEVEL` (2:0) valid indirection levels (0: level 3 only, ordinary texturing; 1: levels 2 and 3, bump mapping; 2: levels 1 to 3; 3: levels 0 to 3) and `FIRST_TEX` (3) enables the first valid level's texture code. `US_PIXSIZE` (0x4604, `PIX_SIZE` 4:0) is the size and partitioning of the pixel stack frame; AMD gives the range as 1 to 32, which 5 bits cannot hold, and Mesa writes the highest temporary index it uses (0 in its minimal-scene dump), so the field is the size minus one (**inferred**). `US_CODE_OFFSET` (0x4608) holds the offset and size of the ALU (`ALU_OFFSET` 5:0, `ALU_SIZE` 12:6) and texture (`TEX_OFFSET` 17:13, `TEX_SIZE` 23:18) code for relocatable programmes. Established.
- **`US_CODE_ADDR_0` to `_3`** (0x4610): per indirection level, `ALU_START` (5:0), `ALU_SIZE` (11:6), `TEX_START` (16:12), `TEX_SIZE` (21:17), `RGBA_OUT` (22) and `W_OUT` (23) mark where the level writes its result. Established. AMD's size ranges (`ALU_SIZE` 1 to 64, `TEX_SIZE` 1 to 32) do not fit the 6 and 5 bit fields, so each stores the count minus one (**inferred** from the widths and from Mesa's single-node dump, `US_CODE_ADDR_3` = 0x00400000: field 0, one ALU instruction, [R350 dump](../../software/linux-sn2/r300-3d-stream.md)). The `US_CODE_OFFSET` sizes (0 to 64 and 0 to 32, 7 and 6 bits) are plain counts. Level 3 is always the last level and fewer levels occupy the highest `US_CODE_ADDR` slots (`NLEVEL` below). Bits 27:24 and 31:28 of `US_CODE_ADDR` and `US_CODE_OFFSET` (high texture start, size, offset and end bits for the R420) and `US_TEX_INST` bits 19 and 20 are Linux and Mesa names only, **inferred**; the R300 and R350 are inferred to ignore them.
- **`US_TEX_INST_0` to `_31`** (0x4620): `SRC_ADDR` (4:0) and `DST_ADDR` (10:6) in the stack frame, `TEX_ID` (14:11), `INST` (17:15): 0 NOP, 1 LD (lookup s, t, r), 2 TEXKILL (kill if any component < 0), 3 PROJ (lookup s/q, t/q, r/q), 4 LODBIAS, and bit 18 `OMOD`, which AMD lists as unused. Established as AMD text. Bits 19 and 20 (`SRC_ADDR_MSB`, `DST_ADDR_MSB`, the high address bits for the R420's 512-slot programs) are in the register map from the public Linux and Mesa names only, **inferred**. Only `INST` values 0 to 4 are defined.
- **ALU instruction memory.** 64 entries each of `US_ALU_RGB_ADDR` (0x46c0: three source addresses of 6 bits, a destination of 5 bits, write mask, output mask, target), `US_ALU_ALPHA_ADDR` (0x47c0), `US_ALU_RGB_INST` (0x48c0: `SEL_A/B/C`, `MOD_A/B/C`, `SRCP_OP`, `OP`, `OMOD`, `CLAMP`, `NOP`) and `US_ALU_ALPHA_INST` (0x49c0). The ALU takes six operands: three colour and three alpha. Constants: 32 four-component entries at 0x4c00 (`US_ALU_CONST_R`, `_G`, `_B`, `_A`, each a 24-bit value in bits 23:0). Established; opcodes and word layouts are on the [shader formats page](../../software/opengl/r300-shader-formats.md#fragment-shader-us-words).
- **`US_OUT_FMT_0` to `_3`** (0x46a4): per render target, `OUT_FMT` (4:0), `C0_SEL` to `C3_SEL` (9:8, 11:10, 13:12, 15:14: alpha, red, green or blue) and `OUT_SIGN` (19:16: signed mask of components C3 to C0, only for the `C4_8`, `C_16`, `C2_16` and `C4_16` formats). `US_W_FMT` (0x46b4): `W_FMT` (1:0: 0 always zero, 1 24-bit fixed, 2 24-bit float, 3 reserved) and `W_SRC` (2: shader or rasterizer). Established.
- **Beyond AMD:** `US_CODE_BANK` (0x46b8) and `US_CODE_EXT` (0x46bc) are in Linux and Mesa only (R420's 512-instruction banks; grade inferred in the register map). `US_ALU_EXT_ADDR` (0x4ac0) too. Mesa stores a program's nodes backwards in the `US_CODE_ADDR` slots and writes the `US_CODE_EXT` group `START(3-n)` and `SIZE(3-n)` for node n; which group the R420 pairs with which slot for programs of two or three nodes is **unknown** (R420 only, settled by an AMD R420 register description), and the R300 and R350 are inferred to have no such registers.

## Register map

The 18 register groups in [registers.toml](registers.toml) come from the R3xx reference (grade established), except `code_bank`, `code_ext` and `alu_ext_addr`, which carry Linux and Mesa names and grade inferred. Linux and Mesa agree on every offset.

## Reset values

AMD's default column (**established** as AMD text, **inferred** for these boards): every field is 0x0, including the code memory fields, and the register map carries that as the reset of each register except the three Linux and Mesa registers. The instruction memories and constants have no stated power-on contents beyond that default column; the value an unwritten entry reads back is **unknown**, settled by an AMD document stating the power-on contents; the drivers write every entry they use.

## What IRIX does

- **State initialiser.** `__R300InitRegs` zero-fills `US_TEX_INST` (32 words at 0x4620), the ALU banks (256 words from 0x46c0) and the constants (128 words from 0x4c00), and shadows the colour output formats; `US_OUT_FMT` shadow is 0x1b0f ([initialiser](../../software/model-contract/r300-stream-state-loaders.md#__r300initregs-0x7d81b0)). **Established.**
- **Programmes.** The pixel shader routines write `US_CONFIG` (3 registers), `US_CODE_ADDR_0..3`, the ALU and texture instruction memories and the constants through type-0 packets ([3D state](../../software/model-contract/r300-stream-3d-state.md#4-per-draw-__r300updatehwstate-and-the-unit-states), [fragment programs](../../software/opengl/r300-command-stream.md#fragment-programs-how-they-reach-the-us-block)). **Established** for the writers read; writes at 0x46b4 (`US_W_FMT`) and 0x46b8 (`US_CODE_BANK` in the public names) are in the stream too; the values for `US_CODE_BANK` are in the next bullet.
- **512-instruction banks.** `US_CODE_BANK`, `US_CODE_EXT` and `US_ALU_EXT_ADDR` are R420 registers in Linux and Mesa ([R420 delta](../../software/linux-sn2/r420-delta.md#32-fragment-code-and-the-512-instruction-banks), a page about the public stack only). IRIX does program them, in two ways (**established**, constant-offset stores in the 64-bit GL module; the other GL modules carry the same routines). The ordinary cached-programme loader writes `US_CODE_BANK` from a state word that its only store sets to 0, so bank 0 and bit 4 clear. The compiler for programmes that do not fit in one bank, used when the large-programme flag of the context is set, starts at 0x10 (bit 4 set, bank 0) and advances the low four bits once per chunk (0x10, 0x11, 0x12 and so on), writes `US_CODE_EXT` (0x46bc) with 0 and fills `US_ALU_EXT_ADDR` (0x4ac0) with zero words. Mesa names bit 4 of `US_CODE_BANK` the R390 mode enable (512 ALU instructions and 64 temporaries) and sets it with the bank number for a programme that needs the mode (**inferred**, in the register map); what the IRIX use of that bit means for an R300 or R350 is **unknown**, because IRIX sets it for its chunked compiler on a part that has no such mode in any AMD text, so an AMD R420 register description or a measurement settles it.

## Bring-up sequence and ordering

Programmed through the ring after the CP starts ([bring-up](../cp/README.md#bring-up-through-the-command-processor)). `US_W_FMT` should select the shader as the source and format 0 when W is not used (a discrete W from the rasterizer stalls the shader) (R5xx 10.3.3.1). Writing code memory is possible without a pipeline flush because `US_CODE_OFFSET` relocates the code ([unit description](#what-the-unit-does)). Every 3D operation must end with a write to the SC, US or a later block ([stalls](../cp/README.md#timing-and-ordering-of-3d-register-writes)). Established as AMD text, **inferred** for the R300 and R350.

## Interrupts, DMA and byte order

The US raises no interrupt and masters no bus. Registers are 32-bit little-endian words with 8, 16 or 32-bit access; no swap control ([byte order](../cp/README.md#byte-order)). Texture data and render targets are swapped in their own units ([tx](../tx/README.md#interrupts-dma-and-byte-order), [rb3d](../rb3d/README.md#interrupts-dma-and-byte-order)).

## Error behaviour

No register reports an error. `OUT_FMT` 14 is reserved and 15 marks an unused target; `INST` 5 to 7 and `NLEVEL` 4 to 7 are not defined; the result is **unknown**, settled by an AMD document defining them. A `TEXKILL` removes the pixel before the Z write, which matters for Z placement ([zb](../zb/README.md#algorithms)).

## Timing and ordering

See [stalls](../cp/README.md#timing-and-ordering-of-3d-register-writes): texture-stage writes wait for the stage; global texture writes flush the texture unit. The US registers themselves are not on AMD's stall lists.

## Revision differences

R300 and R350: 64 ALU instructions and 32 texture instructions in the AMD tables. R420: `US_CODE_BANK`, `US_CODE_EXT` and 64 `US_ALU_EXT_ADDR` words enable 512 instructions (Linux `reg_srcs/r420`; **established**). R5xx adds shader model 3 flow control and a different programme model (outside this unit). See [R420 delta](../../software/linux-sn2/r420-delta.md#32-fragment-code-and-the-512-instruction-banks).

## Pixel formats and arithmetic

- **Output formats** `OUT_FMT`: 0 four 8-bit components, 1 four 10-bit, 2 10-bit gamma, 3 to 5 one, two or four 16-bit integers, 6 and 7 16-bit MPEG, 8 two 4-bit, 9 3-3-2, 10 6-5-6, 11 and 12 11-11-10 and 10-11-11, 13 2-10-10-10, 16 to 18 one, two and four 16-bit floats (S10E5), 19 to 21 one, two and four 32-bit floats (S23E8). Established as AMD text; how they pair with the colour buffer formats is in [formats](../../software/linux-sn2/r300-formats.md#22-us_out_fmt_0-to-us_out_fmt_3-0x46a4-to-0x46b0).
- **ALU precision.** Constants are 24 bits (`KR`, `KG`, `KB`, `KA` bits 23:0, an S16E7 float, **inferred** from Mesa's `pack_float24`: sign bit 23, exponent 22:16 bias 63, 16-bit mantissa truncated); the ALU computes in this "fp24" format. No AMD document gives the rounding or special-value rules: the measured behaviour of an R300 (add truncates, subtract has no guard bit, multiply error in about [-0.989, +0.125] ulp) is on the [fp24 page](../../software/linux-sn2/r300-fp24.md#3-rounding-and-arithmetic), rated established from published measurements. An exact bit match is **unknown**; settled by an AMD document defining the ALU's rounding and special values; no shipped software depends on the exact bits.

## Algorithms

- **Programme execution:** per pixel quad, indirection levels run in order; each level's texture instructions then ALU instructions operate on the stack frame set by `US_PIXSIZE`; results go to the targets selected by `US_OUT_FMT` and `US_CODE_ADDR_n.RGBA_OUT` ([shader formats](../../software/opengl/r300-shader-formats.md#fragment-shader-us-words)).
- **Texkill, projected and bias lookups** are texture-instruction opcodes above; the lookup arithmetic is the texture unit's ([tx](../tx/README.md#algorithms)).

## Errata and driver workarounds

- **Z placement.** Texkill, an alpha function, chroma-key cull and W buffering force Z to the bottom of the pipe (R5xx 10.4.5; [zb](../zb/README.md#algorithms)).
- **`US_W_FMT` performance:** a discrete W from the rasterizer stalls the US (above).
- No US erratum is recorded for the R300 or R350 in public Linux or Mesa code. Mesa's 0x15 texture-mask handling on the R420 is an R420 matter ([R420 delta](../../software/linux-sn2/r420-delta.md#92-mesas-0x15-texture-mask-which-bits-survive)).

## Board wiring

Not applicable: the unit is inside the chip and has no pins.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence and ordering](#bring-up-sequence-and-ordering) |
| interrupts | [Interrupts, DMA and byte order](#interrupts-dma-and-byte-order) (the unit has no interrupt source of its own; the chip-wide sources are in [cp interrupts](../cp/README.md#interrupts)) |
| DMA and descriptor formats | [Interrupts, DMA and byte order](#interrupts-dma-and-byte-order) (the unit masters no bus; the chip-wide DMA is in [cp DMA](../cp/README.md#cp-dma-descriptors)) |
| byte order | [Interrupts, DMA and byte order](#interrupts-dma-and-byte-order) |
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

Last read at af708b447d60 on 2026-12-24: 0 gaps fixed, 0 hardware-only, 12 model approximations listed below.

- Reserved values: the model refuses the draw for colour opcodes 6 and 11 to 15, alpha opcodes 4 and 12 to 15, output modifier 7, alpha selects 19 to 31, NLEVEL 4 to 7 and INST 5 to 7. R3xx (pp. 59 to 69) marks colour opcode 6, alpha opcode 4 and modifier 7 reserved and defines none of the others.
- NOP: the model ignores bit 31 of `US_ALU_RGB_INST` and runs the slot. R3xx (p. 66) says it inserts a NOP instruction after this one for pre-subtract dependencies. Partial: what a programme that needs the NOP and omits it computes.
- W output: the model never reads `US_W_FMT`, and discards a shader depth output in favour of the interpolated depth (it logs a note). The page gives the formats and the shader or rasterizer source.
- `PIX_SIZE`: the model keeps 32 temporaries (64 in the R420's large mode) and never reads `US_PIXSIZE`. Partial: what a temporary above `PIX_SIZE` does.
- Code sizes: the model takes ALU and texture segment sizes from `US_CODE_ADDR` and ignores `ALU_SIZE` and `TEX_SIZE` in `US_CODE_OFFSET`, which R3xx (p. 66) calls the totals for all levels without saying what the chip does with them. Partial: their effect.
- R300 and R350 bank registers: the model has `US_CODE_BANK`, `US_CODE_EXT` and `US_ALU_EXT_ADDR` only on the R420. On these boards it drops and logs writes to them, so each of IRIX's chunks overwrites the same 64 ALU and 32 texture slots. Partial: what bit 4 means on an R300 or R350.
- Unwritten instruction and constant entries read as zero. Partial: the power-on contents (R3xx gives only a default column of 0x0).
- Alpha selects 0 to 8 read the colour half's source addresses. R3xx (pp. 59 to 61) names them `src0.r` to `src2.b` and gives the RGB operands to `US_ALU_RGB_ADDR`, without stating the link outright.
- Cross-half values: the model takes `srcp` RGB from the colour `SRCP_OP` and `srcp` alpha from the alpha `SRCP_OP`, and passes `DP` and `SOP` results across before the producing half's output modifier and clamp. Partial: whether the chip does the same.
- Dot products: the model sums left to right, truncating each product. Partial: the chip's order and rounding.
- Render targets: the model stores only target A's output; writes to targets B to D have no effect.
- R420 `US_CODE_EXT` pairing (not these boards): the model uses Mesa's pairing for programmes of two or three nodes; the page calls the chip's pairing unknown.
