# display: display, interrupt and engine registers

This unit holds the registers of the R3xx-class FireGL boards (the R300 on the FireGL X1, the R350 on the X2) that sit outside the 3D pipeline. Other names for it: the Onyx4 UltimateVision graphics board (`VOYAGER`, PCI 1002:4e47 and 1002:4e4b), its display, interrupt and engine-control block, the "Radeon" register file the public Linux driver calls `radeon_reg.h`, and, in the IRIX driver, `fglrx` (kernel object `fglrx.o`, X module `fglrx_drv.so`, whose routines carry the prefixes `R200`, `FGL`, `firegl` and `_r6x`). The 3D pipe-select and hierarchical Z registers are the separate [pipes](../pipes/README.md) unit.

Image hashes (SHA-256, first 16 digits): `fglrx_drv.so` 4f9aef0ff9030121. An address with no build named is in the 6.5.30 image of that file.

The register map is [registers.toml](registers.toml). It is the hand-edited source: every register and field carries a grade (established, inferred or unknown) and the document it comes from, which is the public Linux radeon and Mesa R300 register headers and AMD's R3xx and R5xx register and acceleration references. [registers.md](registers.md) is the generated reference table, and the C, Rust, Python, JSON and genxml forms are under [generated/](../../generated/).

## What it covers

- Clock and PLL access: an index and a data register.
- Scratch registers the video BIOS and the driver leave state in (`bios_4_scratch` to `bios_7_scratch`).
- Interrupt control and status.
- The two display controllers (CRTC and CRTC2), the DAC, the second flat-panel interface, the display base address and offset control, and the video overlay and sub-picture blocks.
- Memory controller locations (framebuffer and AGP apertures), memory size and status.
- General-purpose I/O pads.
- The video capture, TV and video input port control registers.
- The command processor: ring buffer base, size and pointers, the command queue control, status, and the access path to the microengine RAM.
- Engine status, soft reset and the 2D destination and brush registers.

Offsets are in the register aperture. Several registers are known only by their offset and carry an `unnamed_` name until a public or shipped source names them; [questions/open-questions.md](../../questions/open-questions.md) lists those.

## Also here

- [tiled-scanout.md](tiled-scanout.md): the macro-tiled and micro-tiled front buffer layout (address of a pixel at a given pitch and size) and how the first display controller scans it out, with the 0x228 and 0x350 values the X server writes.
- [interrupts-and-waits.md](interrupts-and-waits.md): which interrupt sources the drivers enable and acknowledge, how the card's interrupt reaches IRIX, and every wait the X server and DRM library make after the mode set (ring read-pointer write-back, status polls), with the hang points they can reach.
- [engine-2d.md](engine-2d.md): the 2D engine of the R300 to R420: reset state, tiling, the split offset and pitch registers, copy direction, scissors, status and the `BITBLT_MULTI` packet.
- [r350-r420-delta.md](r350-r420-delta.md): how R350 and R420 differ from the R300 in public Linux and Mesa code (pipe count, shader banks, memory-controller port, microcode), and what an R300-based model adds.
- [board-attachment.md](board-attachment.md): board identity and PCI IDs, bus attachment, BARs and byte order, reset values, the attach sequence and first register writes, interrupts and the error handler, engine reset and display control, DMA, wiring, the image-sync board and compositor probe.
- [amd-register-match.md](amd-register-match.md) and [amd-register-match.tsv](amd-register-match.tsv) compare the offsets the shipped drivers reach against AMD's published references.

## Colour output chain and the default gamma

Release IRIX 6.5.30m, `fglrx_drv.so` (X module). Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

- **established.** Unlike the other IRIX graphics drivers read so far, this module reads the system default gamma itself. `R200PreInitGamma` (0x415c00) sets three floats to 0.0 and calls `R200SGIVCSetDefGamma` (0x44aac0), which opens `/etc/config/system.glGammaVal`, reads one `%f` and, only when that returns 1, stores it into all three floats; `R200PreInitGamma` then passes them to `xf86SetGamma`. With the file missing or unreadable the floats stay 0.0, which XFree86 treats as "not set" (**inferred** from the XFree86 convention; the core routine is not in the module), so the screen falls back to the server default of 1.0. With the shipped file (1.7) the pre-init gamma is 1.7.
- **established.** `FGLSetGammaData` (0x42fe00, read in full, [x-driver-functions.md](../../software/xsgi/x-driver-functions.md)) builds the 10-bit palette from gamma values held as hundredths: entry i is the truncation of pow(i / 256, 1/g) x 1023 + 0.5, with x = i / 256 and not i / 255. At g = 1.0 the last entry is therefore 1019, not 1023: a "unity" ramp does not reach full DAC scale on this path. `Rage6SetGamma16Correction` (0x42e340) loads a caller's 16-bit table as value >> 6 into the same palette, so white there is 0x3ff. At 32 bits per pixel both write 256 entries of 3 x 10 bits through `PALETTE_30_DATA`: one index store of 0 to the byte at 0xb3, then 256 data words with the index auto-incrementing (`FGLSetGammaData` also waits 50 microseconds after each; `Rage6SetGamma16Correction` writes two words per pass and does not wait). The 16-bit form: `FGLSetGammaData` takes it when the overlay flag in the driver record (+0x23f8) is zero, `Rage6SetGamma16Correction` whenever the depth is 16. Each makes 64 passes, stores the index `i << 2` to 0xb3 before every data word (so no auto-increment) and writes only entries 0, 4, 8 and so on up to 252; `FGLSetGammaData` then sets bits 7:0 of the word at 0xb0 with a word read, OR with 0xff and write back (0x43044c to 0x430454), and clears bit 5 of `DAC_CNTL2` (0x7c). `Rage6SetGamma16Correction` takes green from the 6-bit index `(i << 2) | (i >> 4)` and red and blue from the 5-bit index `i >> 1` widened to 8 bits, matching a 5-6-5 pixel; whether the hardware reads the red and blue palette at entry `i * 8` or `i * 4` is **unknown** (settled by a ramp scanned out at 16 bits per pixel). Read in disassembly, **established**; `dac_cntl` bit 8 (8-bit DAC enable) is set.
- **established** (read in disassembly of `fglrx_drv.so`). The GL visual and FBConfig builders branch on the screen's bits per pixel (the depth, 15 or 16, when that is 16). At 32 bits per pixel every visual and FBConfig the X module registers has 8 bits each of red, green, blue and alpha: the visual builder at 0x425480 sets those sizes and the masks 0xff0000, 0xff00, 0xff and 0xff000000, and the FBConfig builder at 0x425c00 (32-bit branch 0x425ea0) stores 8 in all four sizes. At 16 the FBConfig builder (0x42660c) stores 5, 6, 5 and 0 and the visual builder registers none. At 8, 15 and 24 neither registers any (0x42559c, 0x425e70). The FBConfig builder also has templates with 16 and 32 bits a channel, on a path taken only for a value other than 8, 15, 16, 24 or 32. So no visual or FBConfig from this module is wider than 8 bits a channel; floating-point storage inside an application's own buffers is a separate matter. That the scanned-out framebuffer is never wider than 8 bits a channel is **inferred** from this and from the default depth of 8 given to `xf86SetDepthBpp` with the 32-bits-per-pixel flag only.
- **inferred.** Order of stages: framebuffer (8 bits) to the 256-entry 10-bit palette (gamma) to the DAC; the overlay and cursor merge points relative to the palette are **unknown**. Software cannot settle the order inside the chip: the video overlay routines (`FIREGL_ShowOverlay`, `FIREGL_HideOverlay`) program the overlay scaler (`OV0_*`, including its own gamma selection in `OV0_SCALE_CNTL` bits 7:5, which `FIREGL_ShowOverlay` sets to the second curve when a driver flag is non-zero; **established** as what the routine does, read in the [overlay chapter](../../software/xsgi/x-video-driver.md#overlay-scaler)) and never touch the palette registers, so the overlay has a gamma stage of its own and whether its merged output also passes the palette is not shown. An AMD display reference for the R3xx (not held) would settle it, as would a scan-out of a ramp with a non-identity palette, with the overlay and then the hardware cursor over it, read at the DAC or captured digitally.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [What it covers](#what-it-covers) |
| reset values | [Reset values](board-attachment.md#reset-values) |
| bring-up sequence | [Attach sequence](board-attachment.md#attach-sequence) |
| interrupts | [Interrupts](board-attachment.md#interrupts) |
| DMA and descriptor formats | [DMA](board-attachment.md#dma) |
| byte order | [Byte order](board-attachment.md#byte-order) |
| error behaviour | [Error behaviour](board-attachment.md#error-behaviour) |
| timing and ordering | [Polled waits](interrupts-and-waits.md#polled-waits) |
| revision differences | [R350 over R300](r350-r420-delta.md#r350-over-r300) |
| software expectations | [Software expectations](board-attachment.md#software-expectations) |
| pixel formats and arithmetic | [Address formula](tiled-scanout.md#address-formula) |
| algorithms | [Colour output chain and the default gamma](#colour-output-chain-and-the-default-gamma) |
| errata and driver workarounds | [Errata and driver workarounds](board-attachment.md#errata-and-driver-workarounds) |
| board wiring | [Board wiring](board-attachment.md#board-wiring) |

Checklist: complete

## Used by

- [devices/display/bit-layouts.md](bit-layouts.md): every register access the FireGL kernel object and X module make.
- [software/kernel/kernel-attach.md](../../software/kernel/kernel-attach.md): the first writes after a card is found and mapped.
- [software/kernel/kernel-ioctl-irq-functions.md](../../software/kernel/kernel-ioctl-irq-functions.md): the interrupt routines.
- [software/kernel/image-sync-functions.md](../../software/kernel/image-sync-functions.md): the image-sync driver.
- [software/xsgi/x-video-driver.md](../../software/xsgi/x-video-driver.md): overlay, timing and stereo.
- [software/xsgi/x-driver-functions.md](../../software/xsgi/x-driver-functions.md) and [software/xsgi/fglrx-drv-functions.md](../../software/xsgi/fglrx-drv-functions.md): the X server module's register use.
- [software/xsgi/libfglrxdrm-functions.md](../../software/xsgi/libfglrxdrm-functions.md): the DRM helper library.
- [software/xsgi/hw-explanations-voyager-w1.md](../../software/xsgi/hw-explanations-voyager-w1.md): hardware-facing routine explanations.
- [software/ucode/option-roms.md](../../software/ucode/option-roms.md): the option ROM images that program these blocks at power-on.

## Sources

The colour output chain section was checked against `fglrx_drv.so`. `FGLSetGammaData` (0x42fe00) was disassembled: its constants are 100.0 (hundredths), 1.0 (numerator of the exponent), 0.00390625 (1/256, the multiplier on the index), 1023.0 and 0.5, followed by truncation, so entry i is pow(i / 256, 1/g) x 1023 + 0.5 truncated, and at g = 1.0 the last entry is 1019. The string `/etc/config/system.glGammaVal` is in the module. A re-read of `R200SGIVCSetDefGamma` (0x44aac0) found it opens the file, scans one value and, only when the scan returns 1, stores it to three consecutive floats; `Rage6SetGamma16Correction` was read in the same check (table halfwords shifted right by 6, 32-bit and 16-bit forms). The GLX visual and FBConfig builders (0x425480, 0x425c00) were disassembled for their channel sizes; the `xf86SetDepthBpp` call was not re-read.

## Cold read

Last read at cdb1b6d60947 on 2026-12-24: 17 gaps fixed, 6 hardware-only, 11 model approximations listed below. Partial: whether a given Onyx4 carries an X1 or an X2; the subsystem ID and revision byte; BAR 0 and BAR 1 sizes and prefetch bits; what `StereoSyncEnable` values, 0x228 bit 20 and the 0x294 fields select in the chip; what the GL swap blit emits or polls to wait for vertical blank; the compositor's register meanings beyond the identity and tile-extent registers.

- PCI revision reads 0x00 and the subsystem pair QEMU's default 1af4:1100; this unit infers 1002:0152.
- BAR 0 is 128 MiB on the X1 and 256 MiB on the X2, BAR 1 256 bytes of I/O; the sizes are unknown here.
- `CONFIG_MEMSIZE` and `CONFIG_APER_SIZE` report 128 MB on the X1; this unit infers 256 MB per card.
- `CONFIG_CNTL` (0xe0) reads zero (revision A11).
- 0x150 reads 0x1f: memory always powered up and idle.
- `GEN_INT_STATUS` bits 2 and 6 never set, although `fglrx_intr` and `R200WaitForVerticalSync` wait on them ([interrupts-and-waits.md](interrupts-and-waits.md)).
- A vblank with its enable clear latches nothing, against the latch this unit says a model needs.
- Frames run at a fixed 60 Hz from device time; the pixel PLL is not decoded.
- `PALETTE_30_DATA` (0xb8) is taken only with the `monitor` property, which is off on an Onyx4, so a store has no effect there; with it, the top 8 bits of each 10-bit component go to the 8-bit palette.
- The cursor image is not composed into the picture (a viewer gets only the position of the image's top-left corner), overlay registers have no effect and stereo scan-out is refused.
- Offsets with no name in the model (0x194, 0x878 to 0x884, 0x26ac among them) read zero and are logged.
