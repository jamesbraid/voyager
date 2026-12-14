# Board identity and host attachment: how IRIX finds, maps and starts the card

What the shipped IRIX 6.5.30 driver set (kernel object `fglrx.o`, early console archive `vga.a`, X module `fglrx_drv.so`) expects of the Onyx4 FireGL cards before and while it uses the display unit: identity, bus, windows, byte order, the attach sequence, the first register writes, interrupts, errors, resets and the options that hang off the card. Names the card goes by: Onyx4 UltimateVision graphics, graphics-board tag `VOYAGER`, library sets `IP35VOYAGER`, `IP35VOYAGER32` and `IP35VOYAGER64`, FireGL X1 (R300), FireGL X2 (R350), "SG2" family (`sg2flash`, `sg2.bin`), driver `fglrx`, attach routine `fglrx_attach`, and, in hinv output, `PCI VGA Graphics` on a `CGBRICK` module.

Image hashes (SHA-256, first 16 digits): `fglrx.o` 072451083d188a26, `fglrx_drv.so` 4f9aef0ff9030121. An address with no build named is in the 6.5.30 image of that file.

Grades follow [AGENTS.md](../../AGENTS.md) section 5: **established** (a whole routine, table or passage read), **inferred** (reasoning stated), **unknown** (the route that would settle it is named). **Software expectation** marks a name or layout taken from public Linux, Mesa or AMD code; it is what software expects, not proof of what the silicon or the IRIX driver does. Register names are public names by offset ([amd-register-match.md](amd-register-match.md)).

## Board identity

| Item | Value | Grade |
|---|---|---|
| Graphics-board tag | `GFXBOARD=VOYAGER`; library sets `IP35VOYAGER`, `IP35VOYAGER32`, `IP35VOYAGER64` | established |
| Cards | FireGL X1 (R300) and FireGL X2 (R350) | established for the PCI IDs below; the board-to-chip pairing rests on the public ID list |
| PCI vendor | 0x1002 (ATI) | established |
| X1 device ID | 0x4e47 (R300 GL, FireGL X1); secondary display function 0x4e67 | established (public ID database; the 0x4e67 pair also appears in a published hinv capture) |
| X2 device ID | 0x4e4b (R350 GL, FireGL X2) | established |
| Memory per card | 256 MB | inferred from the "256p" board strings and two ROM tables that agree ([option-roms.md](../../software/ucode/option-roms.md#memory-size-slots-0x5e-and-0x48)) |
| Outputs | two DVI-I connectors per card | inferred from the ROM connector table ([images-and-tables.md](../rom/images-and-tables.md)) |
| Option ROM files | `sg2.bin` (X1), `sg3.bin` and `sg3a.bin` (X2) | established ([rom](../rom/README.md)) |

SGI's porting guide (007-4297-001, p. 8) calls every pipe a FireGL X2-256 with an R350, eight pixel pipelines and 256 MB. A published G2N capture shows `1002:4e47`. Both cards exist and the driver and ROM images support both, so which card a given Onyx4 carries cannot be told from the product name (established as a conflict; unknown per system).

### Device IDs the drivers accept

**Established.** The kernel driver's ID table (data offset 0xe0 of `fglrx.o`) has six 8-byte entries and a zero entry. The first word is vendor (upper half) and device (lower half): 1002:4e44, 4e47, 4e46, 4148, 4e4b, 4e44. The registration code registers each distinct pair once, so five IDs are claimed: 4e44 (Radeon 9700), 4e47 (FireGL X1), 4e46 (Radeon 9600 TX), 4148 (Radeon 9800) and 4e4b (FireGL X2). Linux classes 4e44, 4e46 and 4e47 as R300 and 4148 and 4e4b as R350. The early console archive has its own table: 4e44, 4e47, 4e4b, 4e46, 4e44 and 1002:5245 (an R200-generation part); it lacks 4148. No shipped option ROM names an ID other than 4e47 and 4e4b.

**Established.** The second word of each entry: 0x10020002 (4e44 first entry, 4148), 0x10020152 (4e47, 4e46, 4e4b), 0x10020172 (second 4e44 entry, never registered). The early archive carries the same values and 0x10020008 for 5245. Nothing reads these words.

**Inferred.** The second words have the form of a subsystem vendor and device pair. All three option ROM images carry 1002:0152 beside the device ID in their ATI header, equal to the table value for 4e47 and 4e4b, so the cards would report subsystem 1002:0152. This is a match of values only.

**Established.** The attach routine reads vendor (offset 0), device (2), revision (8), the class-code bytes (9 to 0xb; base class kept), subsystem vendor (0x2c) and subsystem ID (0x2e) into its board record and compares neither the subsystem pair nor the revision with anything. Detach checks the class code at offset 9 and refuses a device that is not base class 3, subclass 0. **Inferred** (read at call level only): a separate ATI-layer check, run after attach has accepted the card, probes a fixed list of 51 vendor 0x1002 device IDs (R100 to R480 and mobile parts, including 4e47 and 4e4b), reads the identity again and derives an identifier word and flag bits. Which identifier an X1 or X2 gets is **unknown**; it would be settled by following the Onyx4 IDs through the shared exit blocks of that routine.

**Unknown.** The subsystem pair and the revision byte a card reports in configuration space. Settled by a published `lspci -v`, `hinv -vvv` or `pciba` listing of an Onyx4 card; no shipped software compares them. See also [open-questions.md](../../questions/open-questions.md#identity).

**Established.** For the board that carries the console, the early VGA layer does not assume BAR 0 is the frame buffer. It reads the six base address registers (configuration offsets 0x10 to 0x24) in order and takes the first with bit 3 set (prefetchable) and bits 1:0 clear (32-bit memory); if none matches it logs that no usable frame buffer was found and carries on without mapping it. The kernel driver's attach maps BAR 0 unconditionally. They agree on an R300 or R350 only if BAR 0 is the prefetchable one, which the public R300 layout gives.

## Bus attachment

**Established.** The IRIX host expects a card behind a PIC bridge or an XBridge. The VGA console code reads the widget identification word at offset 4 of the bridge window and accepts part number 0xd102 or 0xd112 (PIC bus 0 and bus 1) with manufacturer 36, and 0xd002 (XBridge) with manufacturer 36 (`vga_check_for_pic`; Linux SN2 `pic.h` and `bridge.h` define the numbers). A published G2N capture prints the bridge at widget 15 and a G2 capture at widget 10, both "ASIC BRIDGE Rev 3" (observed); that the part is a PIC is inferred ([onyx4-bus-attach.md](../../software/kernel/onyx4-bus-attach.md), [r300-kernel-topology.md](../../software/kernel/r300-kernel-topology.md#widgets-and-the-pic)).

**Observed** (published inventories, the G2 and G2N bricks): the G2N capture shows `1002:4e47` and `1002:4e67` twice each (one pair per pipe), the G2 capture shows `4e47` twice, and both put the cards behind a Bridge-family ASIC that `hinv` prints as "ASIC BRIDGE Rev 3"; no capture shows `4e4b`. Both pipes of a brick print as PCI slot 1, which is **inferred** to be the two buses of one bridge ASIC with one card each (a PIC has two buses; "pci id 1" is the bridge's device number, the first usable device on a PIC). That the G2N widget is on the brick's own crossbar and that G2 widget 10 is the XIO port are **inferred**; a raw PCI tree listing or a widget-ID read from an Onyx4 graphics brick would settle them. Evidence record: [onyx4-bus-attach.md](../../software/kernel/onyx4-bus-attach.md#verdict).

**Established.** `fglrx_attach` has two mapping paths. If the card's connection point is a crossbar widget, BARs 0 and 2 are mapped through the bridge's per-device windows. If not, it climbs one more connection point and maps BARs 0 and 2 as plain PCI memory through a PIO map. **Inferred**: the second path is a card behind a PCI-to-PCI bridge; a published capture lists the VGA adapter directly under the bridge, which makes the first path the one an Onyx4 takes.

**Established.** During attach the kernel driver, and the early VGA code, call an IP35 hub set-up routine with the card's node, its widget number and the constants 3 and 2 (`hub_setup_prb`; [kernel-attach.md](../../software/kernel/kernel-attach.md#hub_setup_prb-kernelo)).

**Unknown.** Whether the bus is PCI, PCI-X or AGP behind a bridge, and its clock and width. The ROM strings say "AGP", the user's guide says PCI/PCI-X, the host driver never mentions AGP, and neither attach nor the VGA code reads or sets the bus clock or width. Settled by an SGI document naming the riser, or a PCI capability listing from an Onyx4. Do not copy a PC arrangement.

## BARs and mapping flags

Offsets are from the start of each BAR. Flags are the kernel PCI I/O layer's values (public Linux SN `pciio.h` names them).

| BAR | Role | Mapping flag | Grade |
|---|---|---|---|
| 0 | frame buffer (local memory) | word-values (0x2000) | role inferred from the public R300 layout; mapping established |
| 1 | I/O ports (the VGA code places it at I/O address 0x400) | byte-stream (0x1000) | role inferred; mapping established |
| 2 | 64 KB register window; every register offset in this repository is from here | word-values (0x2000) | role inferred from the register stores made through it; size inferred from what the public drivers use; mapping established |
| ROM | expansion ROM | byte-stream (0x1000) | established |

Also mapped, byte-stream: a 1024-byte legacy I/O window and a 128 KB legacy VGA memory window at bus address 0xa0000 (established). The frame-buffer and I/O BAR sizes and the prefetch bits are **unknown**; a configuration-space dump of a card, or the masks a ROM or kernel reads back, would settle them.

## Byte order

| Fact | Grade |
|---|---|
| BARs 0 and 2 use the word-values flag; BAR 1, the ROM and both legacy windows use byte-stream. | established |
| The VGA console code sets bit 22 of the bridge widget control register after mapping the frame buffer (Linux `bridge.h` names it `BRIDGE_CTRL_MEM_SWAP`, the byte swap for PCI memory-space PIO; a 64-bit access at offset 0x20 on a PIC, 32-bit at 0x24 otherwise) and clears it when it unmaps. | established as code; the name is a software expectation |
| The kernel and X module read and write 32-bit register values with plain loads and stores and no software swap, so a 32-bit value stored by the host arrives at the chip's little-endian register unchanged under the word-values mapping. | inferred |
| The kernel's own DMA buffers are mapped with the flag word 0x2022 ("clear byte swap"): bridge Device register bit 19 stays clear for the direct window and the swap rides in the address for the translated and 64-bit windows ([r300-kernel-dma.md](../../software/kernel/r300-kernel-dma.md#the-bit-19-answer-in-full)). | established |
| The X module writes the PLL index as one byte at register offset 0xb and the palette index as one byte at 0xb3. Which byte lane of the little-endian register such a store reaches through the bridge is not settled. The ring's `BUF_SWAP` field (`CP_RB_CNTL` bits 17:16) is kept from whatever it held, so what IRIX uses for ring and write-back data is not stated. | unknown; settled by the bridge's PIO swap rules checked against the PLL index being needed in bits 5:0 of `CLOCK_CNTL_INDEX`, and by the ring-setup routine's other writers of `CP_RB_CNTL` |
| The bridge's handling of DMA from the card, and the bits of the two Device(n) values (legacy I/O and linear frame buffer), around legacy accesses. | unknown; settled by the Device-register writes of the bridge objects read against Linux `bridge.h` |
| The ROM is accepted with 0x55 0xaa in bytes 0 and 1, or in bytes 3 and 2, in which case each 32-bit word is byte-reversed. | established |

## Reset values

- **Established** (AMD R3xx 3D Register Reference rev 1.0, default columns; R3xx and R5xx text, so inferred for these boards): `GB_TILE_CONFIG` 0x11 (tiling on, `PIPE_COUNT` 0 = one pipe, 16-pixel tiles), `GB_ENABLE`, `GB_MSPOS0` and `GB_MSPOS1` 0, `CP_RB_CNTL`, `CP_RB_RPTR_ADDR`, `CP_RB_WPTR`, `CP_RB_WPTR_DELAY` and `CP_CSQ_CNTL` 0, `CP_ME_CNTL` 0x40000000 in its writable fields. The same AMD columns give `SU_REG_DEST` 0xf and the `ZB_*` registers 0 ([pipes](../pipes/README.md#reset-values)). `GA_SOFT_RESET` is 0 in the default column and "def 256" in the field text, so its reset value is unsettled (another AMD reference for the same register would settle it). `CP_RB_BASE`, `CP_RB_RPTR` and `CP_ME_RAM_*` have no default in any source read; the drivers write them before use.
- **Unknown**: the reset value of every register with only a Linux or Mesa name (display, interrupt, clock, status): no source read states one. IRIX does not rely on one: it writes `GEN_INT_CNTL` and the CRTC enables before use ([first register writes](#first-register-writes-at-attach)). Settled by an AMD register reference covering the display block with default columns.
- A read taken after the option ROM has run is not a reset value. What the ROM leaves in each register is the sum of the writes in [init-scripts.md](../rom/init-scripts.md) and [init-sequence.md](../rom/init-sequence.md); the state at power-on before the ROM is **unknown** and not needed by any shipped software.

## Attach sequence

Two IRIX components touch the card before the X server does. All **established** as code unless marked.

1. **Early console.** The VGA console driver runs before the PCI layer attaches drivers. With the bridge master timeout disabled around the call (**inferred**: the ROM's code can hold the bus longer than the timeout allows), it maps configuration space, a legacy I/O map, the frame-buffer BAR, the legacy VGA memory and the ROM; writes 0x400 to configuration offset 0x14 (BAR 1) when the vendor is 0x1002 and the BAR reads as I/O; copies the ROM to kernel memory (accepting the byte-reversed form); turns the ROM decode off; runs the ROM's init in the kernel's x86 emulation; sets VESA mode 0x107 (1280 x 1024, 256 colours) with VBE calls 0x4f02 and 0x4f03; and writes 6 to graphics-controller index 6 through ports 0x3ce and 0x3cf (**inferred**: selects the 64 KB window at 0xa0000 with odd/even chaining). This path applies to a board whose pipe record marks it as the console text-port pipe; when the boot console option starts with `d` no board takes it. A card that is not the console takes the VGA layer's own attach: it reads identity and class, maps configuration space, the ROM, the legacy windows (no frame buffer), runs the ROM with no mode set, unmaps, names its node `vga` (mode 0600) and its interrupt "VGA Graphics Controller", adds an inventory entry of class 7, type 26 and makes the same hub call with 3 and 2. **Unknown**: why one board is the console and another is not on an Onyx4 (the pipe-lookup routine is in a part of the IP35 kernel set not read). [The IP35 PROM does the same earlier.](../../software/kernel/kernel-attach.md#the-ip35-proms-vga-bring-up-ip35promimg)
2. **Driver init.** The FireGL kernel driver builds one board record per graphics pipe the VGA layer found, then asks the PCI layer to replay found devices to its attach routine.
3. **Per-card attach** (`fglrx_attach`), in order: take a semaphore; map 256 bytes of configuration space; set bits 0 and 1 of the configuration byte at offset 7 (**inferred**: low byte of the PCI command register, memory and I/O decode enable); read the identity above; map BAR 1, then BARs 0 and 2; size the expansion ROM BAR (write 0xffffffff, read back), map it, copy it when 0x55 0xaa is present (any other signature fails the attach); map the legacy I/O and VGA windows; the [first register writes](#first-register-writes-at-attach); add device nodes; allocate an interrupt for both lines A and B named "FireGL Graphics Controller"; add an inventory entry (class 7, type 24; the names of those numbers are **unknown**); call the ATI layer's module initialiser; reserve physically contiguous memory (4 MB twice, 1 MB twice, 64 KB once; a zero result for 4 MB or 1 MB logs a tunable message but does not fail; which buffer uses which block is unknown); register an error handler; mask the display and interrupt sources again; connect the interrupt handler. A failed step returns 5, success 0. Full routine: [kernel-attach.md](../../software/kernel/kernel-attach.md#fglrx_attach-in-order), and for the 6.5.22 build [r300-kernel-attach.md](../../software/kernel/r300-kernel-attach.md#fglrx_attach-in-order-patch-build).
4. **The kernel never programs the command processor.** A scan of every constant-offset access in the kernel driver finds no store to the ring base, ring control, ring read-pointer address or microcode RAM registers (0x700, 0x704, 0x70c, 0x7d4, 0x7dc, 0x7e0) and none to the memory-controller location or GART registers. The X server module does that later through its own mapping of BAR 2 ([kernel-attach.md](../../software/kernel/kernel-attach.md#command-processor-start-up-x-server-module)); the register-level steps belong to the [cp](../cp/registers.md) unit. Accesses through computed offsets were not traced. **Unknown**: who writes the frame-buffer location register (`MC_FB_LOCATION`, 0x148), whether the PCI GART is used at all (the [gart](../gart/README.md) unit says no), and what bus addresses an aperture maps to through the bridge.

### First register writes at attach

32-bit stores through BAR 2, in this order, no delay or read-back between them. **Established** as code (the two reads of step 5 precede both writes of step 6 in the disassembly; the values are the same either way); names are software expectation by offset.

| Order | Register (offset) | Action | Public meaning |
|---|---|---|---|
| 1 | `GB_TILE_CONFIG` (0x4018) | write 0x17 | tile enable, pipe count 3 (bits 3:1), 16-pixel tiles |
| 2 | `GA_SOFT_RESET` (0x429c) | write 0x400 | reset asserted for 1024 cycles; also asserts the RB3D soft reset (Mesa comment, so inferred for this chip) |
| 3 | `GB_TILE_CONFIG` (0x4018) | write 0x17 | as 1 |
| 4 | `GEN_INT_CNTL` (0x40) | write 0 | all interrupt sources masked |
| 5 | `CRTC_GEN_CNTL` (0x50), `CRTC2_GEN_CNTL` (0x3f8) | read both | |
| 6 | 0x50, then 0x3f8 | write old AND 0xfdfeffff | clear bit 25 (CRTC enable) and bit 16 (cursor enable) of each head |

Just before connecting the interrupt the routine masks 0x50 and 0x3f8 the same way again, and writes `GEN_INT_CNTL` = 0 first when a board flag says the board is already running (established). **Unknown**: why the tile configuration is written on both sides of the reset; no public source or code comment says. Linux writes the same 0x17 for two-pipe R300 and R350 parts ([r350-r420-delta.md](r350-r420-delta.md#r350-over-r300)).

## Register blocks IRIX touches

Every register is 32 bits wide and the drivers use 32-bit accesses only, apart from the two single-byte stores at 0xb and 0xb3 (**established** as accesses). AMD lists each AMD-matched register as readable and writable at 8, 16 or 32 bits, except `CP_STAT` (read-only), the `CP_RB_RPTR` field (read-only) and `ME_STAT` and `ME_BUSY` in `CP_ME_CNTL` (read-only), and `ME_STEP` (write-only) (R5xx Acceleration guide; **inferred** for the R300).

The register aperture is BAR 2. The full per-offset tables (12 offsets in the kernel driver, 197 in the X module, with widths and sites) are in [bit-layouts.md](bit-layouts.md#access-tables); the public-name match is in [amd-register-match.md](amd-register-match.md). A public name says the offset matches, not that IRIX uses the register as the name suggests.

| Block (offsets) | Accessed by | What was read | Grade |
|---|---|---|---|
| Interrupt: `GEN_INT_CNTL` 0x40, `GEN_INT_STATUS` 0x44 | kernel handler and ioctls, X module vsync wait | see [interrupts](#interrupts) | bit tests established; "vertical sync" for bit 2 inferred from the routine called |
| CRTC: `CRTC_GEN_CNTL` 0x50, `CRTC_EXT_CNTL` 0x54, `CRTC_STATUS` 0x5c, `CRTC2_GEN_CNTL` 0x3f8 | kernel attach, X module | attach masks 0x50 and 0x3f8 as above; other fields at offset and grade level only | attach bits established; the rest inferred |
| Clock/PLL: `CLOCK_CNTL_INDEX` 0x8, `CLOCK_CNTL_DATA` 0xc | X module | index in 0x8 (six bits; bit 7 `PLL_WR_EN` on writes), data in 0xc; one helper stores the index as one byte at 0xb | established |
| Engine status: `CP_STAT` 0x7c0, `RBBM_STATUS` 0xe40 | kernel reset helper, X module waits | reset helper polls 0x7c0 until bit 30 (`CMDSTRM_BUSY`) clears, then reads 0xe40 and tests bit 31 (`GUI_ACTIVE`); the X module masks 0xe40 with 0x7f (`CMDFIFO_AVAIL`) and loops up to 2,000,000 times for a FIFO count, or until bit 31 clears for idle | established |
| Strap and scratch: `CONFIG_XSTRAP` 0xe4, `BIOS_6_SCRATCH` 0x28, `BIOS_5_SCRATCH` 0x24 | kernel board-type check, X module | a kernel helper decides a workstation-board flag (0x10 in the board record): it clears the flag; a global flag word then overrides (when its bit 1 is set the flag is set only if its bit 0 is also set); otherwise bit 27 of 0xe4 sets it, and failing that bit 13 of 0x28 sets it, only when the ATI-layer identifier word (0x85000004 or 0x8820ffff, belonging to IDs 0x4964 and 0x4e54, not Onyx4 IDs) matches. The X module saves and restores 0x24 through a record word. | 0xe4 and the override order established as code (the identifier words and the global flag word live in the device record, not the board record); 0x28 bit 13 and 0x24 inferred; no public meaning for 0x28 bit 13; where the global flag word comes from is unknown |
| Stereo: 0x228, 0x294 | kernel stereo helper, X module | [see below](#display-control) | established as code; the meaning of the bits unknown |
| Ring and command processor: 0x700 to 0x7e0, 0x740, 0x770, 0x774, 0x15e0 to 0x15ec | X module only | the [cp](../cp/registers.md) unit and [kernel-attach.md](../../software/kernel/kernel-attach.md#command-processor-start-up-x-server-module) | established |
| Memory controller: 0x148, 0x14c, 0x170 | X module | 0x148 written 0xffff0000 and again from a computed word; 0x14c and 0x170 from driver words (aperture end and start in 64 KB units; both 0xffffffff when the AGP window is parked) | inferred; the aperture's bus addresses are unknown |
| Cache and engine control: 0x1724, 0x2140, 0x26ac | X module (`FGLInitCP`) | 3 to 0x1724 (see [rbbm](../rbbm/README.md#what-irix-does)); 0 to 0x2140; OR 0x110 into 0x26ac for the older chip codes only | written values established; meaning of 0x2140 and 0x26ac unknown |
| No public name: 0x194, 0x294, 0x350, 0x354, 0x358, 0x878, 0x87c, 0x880, 0x884, 0x1700, 0x26ac | X module (0x294 also kernel) | offsets only; 0x350 and 0x358 are `R300_CRTC_TILE_X0_Y0` and `R300_CRTC2_TILE_X0_Y0` in xf86-video-ati 6.14.6 ([tiled-scanout.md](tiled-scanout.md)) | other meanings unknown; settled by reading each access routine against the AMD M56 reference |

The kernel also reads the word at 0xf18 once when it maps the aperture for the ATI layer and keeps its upper half; Linux lists 0xf18 as `REG_BASE` in configuration space, so the role is **unknown** (settled by following the later loads of the field that stores that half; none were found in the kernel object).

## Interrupts

Chip side, delivery and the acknowledge sequence are in [interrupts-and-waits.md](interrupts-and-waits.md#a-interrupt-sources-and-acknowledge) (6.5.30) and [r300-kernel-interrupts.md](../../software/kernel/r300-kernel-interrupts.md) (6.5.22). Added here, **established** as code unless marked:

- **Two independent routes in 6.5.30.** The handler `fglrx_intr` acts only on bit 2 of `GEN_INT_CNTL` and `GEN_INT_STATUS` (`r100d.h` names them the first CRTC's vertical-sync enable and status). It is enabled by the first call of either of two ioctls (vertical-sync count, wait for sync): a per-board state word goes 0 to 1 and 4 is written to 0x40. A separate ATI-layer route, reached through the "install interrupt" ioctl, ORs a constant from a three-word table (all three words are 1) into 0x44 and then 0x40, which sets bit 0 (the first CRTC's vertical blank in `r100d.h`); the service routines read 0x44, AND it with the first table word and, if anything remains, write the status ORed with the second table word back with a `sync`. The "vertical sync" and "frame lock" variants have identical code and differ in the installed handler. The ATI layer's four request, free, enable and disable entry points do nothing with the hardware in 6.5.30 (three are bare returns, the request routine returns 1), so that route is never hooked to the hardware ([interrupts-and-waits.md](interrupts-and-waits.md#c-how-the-interrupt-reaches-irix)).
- **Disable paths.** Registering a board manager (when its argument copy succeeds), a forced exit of a board manager's boards (only boards whose state word is 1) and the ATI layer's close write 0 to 0x40. The handler clears bits 2 and 6 of 0x40 (AND 0xffffffbb) when its state word or board entry is zero.
- **State word.** 0 off, 1 switched on by an ioctl, 2 set by a routine the image-sync driver uses (it turns 0 into 2, skips boards in state 1, and for boards in state 2 counts the interrupt and runs the vertical-sync validator). Board index 0 cannot be reached through that routine. The handler always counts the interrupt and runs the validator when bit 2 is set.
- **Waiters.** The wait ioctl takes a 12-byte request `(period, phase, ...)`: period must be positive and phase non-negative and below period, else the ioctl fails with error 22. Waiters sit on a per-board list; on each interrupt the validator takes the interrupt count modulo the period and wakes the waiter when the remainder equals its phase, writing the count back to the caller. A waiter sleeps with a timed wait of 30 (unit **unknown**); a timed-out or interrupted waiter fails with 22.
- **Level and pin.** The card has one handler shared by lines A and B; the code never reads which fired. Level or edge, and which bridge pin INTA reaches on each bus, are **unknown** beyond the PIC pin arithmetic in [r300-kernel-interrupts.md](../../software/kernel/r300-kernel-interrupts.md#delivery-through-the-pic-inta-and-intb); an Onyx4 `/hw` listing naming the bridge interrupt bit would settle it.

## Error behaviour

**Established** as code.

- **Registered handler.** `fglrx_attach` registers `fglrx_error_handler` (0x3ff4) for the card. It returns 9 for any error whose validity word lacks bits 23 and 22, then accepts two cases: an access to I/O space at an address below 0x400 (returns 0 at once) and an access to memory space at address 0x44 of the card (`GEN_INT_STATUS`). For the memory case it finds the node's register window at 0x9200000001c00000 plus node number times 2^33, reads the 64-bit register at offset 0x198 plus 8 times a widget number derived from the error record and, if its bit 49 is set, writes a bit to the register at offset 0x1f8, logs "Handled interrupt io error" and returns 0; otherwise it returns 9. **Inferred** from the public `ioerror.h` layout (the 6.5.7 tree has no IP35 code): bits 23 and 22 are the bus-space and bus-address valid bits, space 2 is I/O and space 4 is memory, so the handler absorbs stray ports below 0x400 and stray status-register reads. **Unknown** that the two registers are hub or bridge error-status registers; no public source names them (settled by the IP35 PROM or a published IP35 header naming the hub I/O interrupt registers at those offsets). The early VGA layer has a simpler handler that returns 0 for the I/O case only; nothing read registers it.
- **Failed attach.** A failed step returns 5; a ROM whose first bytes are not 0x55 0xaa fails the attach ("endian swapped" message for 0xaa 0x55; a zero ROM BAR also fails). A refused physical-memory reservation does not.
- **Engine wait loops.** The X module's FIFO and idle waits give up after 2,000,000 reads and reset the engine and loop again; several kernel waits have no bound ([interrupts-and-waits.md](interrupts-and-waits.md#polled-waits)).
- No access fault is defined for the card's registers: a wrong or missing status bit shows as a hang in these loops, not as an error (the kernel reset helper reads `RBBM_STATUS` five times and decodes one of the reads).

## Display control

Engine reset and the display registers the kernel and X module change after attach. **Established** as code unless marked.

- **Engine reset (X module, `R200EngineReset` 0x40a5c0).** Reads PLL register 0x0d, ORs 0x1fff8000 into it, writes it back (**inferred** from Linux `radeon_reg.h`: the sclk control register, clock-force bits 28:15); writes 0 to `CP_CSQ_CNTL` (0x740); writes `RBBM_SOFT_RESET` (0xf0) = 0x79 (bits 0, 3, 4, 5 and 6: the CP, RE, PP, E2 and RB resets of `r300d.h`), then 0, reading it back each time; polls `RBBM_STATUS` bit 31 until clear, with no counter; waits for the memory controller idle bit of `MC_STATUS` (0x150): bit 4 when the driver's chip code is 44, 45 or 52, bit 2 otherwise, with a delay helper between polls (unit **unknown**); restores PLL register 0x0d and clears the write-enable bit of the PLL index. **Inferred**: chip codes 44, 45 and 52 are R300-generation parts (they load the R300 microcode table and use the R300 form of the idle bit, which `radeon_reg.h` gives as bit 4). Which code is the X1 and which the X2 is **unknown**; settled by finding where the X module sets the code from the PCI ID ([x-video-driver.md](../../software/xsgi/x-video-driver.md#chip-code-from-the-pci-device-id)).
- **Kernel recovery (`_r6x_resetPM4`).** Spins on `CP_STAT` bit 30, waits for `RBBM_STATUS` bit 31 with no limit, then queues two small packet sequences in the ring with a marker (**inferred** only, from a decompiler reading).
- **Restart of both display controllers (`firegl_sync_dacs`).** Clears bit 25 of `CRTC_GEN_CNTL` (0x50) then of `CRTC2_GEN_CNTL` (0x3f8), then writes the original value back to each in the same order, with a `sync` after every store.
- **Stereo.** The X module's routine changes only 0x228: enabling clears bits 19:18 and ORs in a driver word shifted left by 18; disabling clears bits 20:17. The kernel's helper (only when board record flag 0x20 is set) sets and clears bits 20 and 17 of the same register, and bits 13:12 of 0x294 (OR 0x3000, AND 0xffffcfff), each by read-modify-write with a `sync`. The public headers define only bit 15 of 0x228, so what these bits mean on this board is **unknown**; settled by the AMD M56 reference or by tracing what the X module's stereo enable computes for the driver word.
- **Second-head transmitter sync.** The X module's transmitter routine rewrites `CRTC2_GEN_CNTL` as `(v & 0xfdfff0ff) | 0x04800000` (clears bit 25 and bits 11:8, sets bits 26 and 23) when its last argument is zero, read-modify-writes 0x294 (low four bits from an argument; bits 13:12 from another or cleared) and waits for the frame counter `CRTC_CRNT_FRAME` (0x214, low 21 bits) to advance by 2 or 3 frames. The meaning of the 0x294 fields is **unknown**.
- **Overlay.** The overlay lock sets bit 0 of 0x410 and waits for bit 3 to read back set (sleeping 10 units between reads, no counter); the unlock clears bit 0 of 0x410 and sets bit 1 of `CRTC_STATUS` (0x5c). Hiding the overlay clears bit 30 of `OV0_SCALE_CNTL` (0x420) under that lock. Showing it programs the overlay scaler registers (0x400 to 0x4f8, and six transform words 0xd20 to 0xd34 written 0, 0x10000000, 0x10000000, 0, 0x1000, 0); that routine was read mostly, so the entry is **inferred** ([x-video-driver.md](../../software/xsgi/x-video-driver.md#overlay-scaler)).
- **TV timing window.** A write stores `data & 0x0fffffff` to 0x844, the index (nine bits) to 0x848, then the index with bit 14 set, polls bit 15 of 0x848 for at most 100 reads and stores 0. A read replaces the low nine bits of 0x848 with the index, sets bit 12, polls bit 13 for at most 100 reads, stores 0 and returns 0x840. Saving writes 0x80000680 to the master control 0x800 and reads indexes 401 to 511; restoring writes that range back with 0x8ac set to 200 around the writes. What the indexes select is **unknown**.
- **PLL index handshake.** The X module's late-init routine loops (no counter) until register 0x8, with bit 6 masked, reads 0x88, storing the byte 0x88 at offset 0xb meanwhile, then clears bits 9:8 of PLL register 8 (public `VCLK_ECP_CNTL`, which defines bits 7, 6 and 1:0 only; bits 9:8 **unknown**).
- **ROM read by the X module.** The chip-library initialisation reads two 16-bit values from the ROM through the server's ROM reader, at offset 0x48 (the pointer to the ATI table header) and at that pointer plus 6 (the header length), and passes them to a closed chip library. So the X driver does read the ROM's ATI header; what the library does with it is **unknown**.
- **Colour output chain and gamma.** [README.md](README.md#colour-output-chain-and-the-default-gamma).

## DMA

**Inferred** (AMD and Linux meaning of the registers written): after the X module clears `BUS_CNTL` (0x30) bit 6 the card bus-masters ring fetches, read-pointer and scratch write-back, and any occlusion-count stores. The aperture window in `AGP_BASE` and `MC_AGP_LOCATION` comes from two driver words and is parked at 0xffffffff in the shipped path; the card is handed plain PCI bus addresses by the bridge, in its direct window, a 64-bit form on PCI-X, or the translated window ([r300-kernel-dma.md](../../software/kernel/r300-kernel-dma.md#short-answers)). The kernel has no constant-offset access to the GART registers `AIC_*` (0x1d0 to 0x1ec) ([gart](../gart/README.md)). Ring, descriptor and packet formats belong to the [cp](../cp/registers.md) unit; the bridge's translation of the card's addresses is [r300-kernel-dma.md](../../software/kernel/r300-kernel-dma.md#how-a-kernel-buffer-becomes-a-bus-address).

## Software expectations

What IRIX 6.5.30 needs from a card, as expectations of the code read (not hardware proof):

- Configuration space for vendor 0x1002 and device 0x4e47 or 0x4e4b, base class 3 subclass 0; the command register's memory and I/O enables; BAR 0 prefetchable frame buffer, BAR 1 I/O, BAR 2 a 64 KB register window, an expansion ROM BAR that sizes by write-all-ones and returns 0x55 0xaa at offset 0.
- A ROM that the kernel can run: it is executed (not just parsed) by both the IP35 PROM and the kernel, and a missing or bad ROM fails the attach ([onyx4-bus-attach.md](../../software/kernel/onyx4-bus-attach.md#does-anything-run-without-the-cards-option-rom)).
- 32-bit register accesses through BAR 2 that read back what was written, with the two single-byte stores at 0xb and 0xb3 landing in the low byte of the dword.
- `GEN_INT_STATUS` bit 2 write-one-to-clear and, with `GEN_INT_CNTL` bit 2 set, an interrupt per first-head vertical sync; the status bit latches at each vertical blank even when not enabled (inferred from `R200WaitForVerticalSync`, which polls it with nothing enabled; no caller of that routine was found inside the module).
- `RBBM_STATUS` bit 31 clear when idle and a free-entry count in bits 6:0, `CP_STAT` bit 30 clear when idle; no AGP capability.

## Errata and driver workarounds

Nothing here is a published erratum. Driver and ROM behaviour that reads as a workaround:

- `GB_TILE_CONFIG` written on both sides of the soft reset at attach, reason unknown ([above](#first-register-writes-at-attach)).
- The sg2 ROM sets bit 9 of configuration dword 0x70 on an Intel 0x25528086 PCI-to-AGP bridge at bus 0 device 1; sg3 and sg3a carry no such step ([init-sequence.md](../rom/init-sequence.md), [host-contract.md](../rom/host-contract.md#chipset-bridge-fix)).
- The R300 microcode IRIX loads is not the public Linux image (66 of 256 pairs match `R300_cp.bin`, 62 `R420_cp.bin`); R200-class codes load a table equal to the public R200 image ([kernel-attach.md](../../software/kernel/kernel-attach.md#command-processor-start-up-x-server-module)).
- The PIC revision-1 re-arm in the bridge interrupt dispatch is inferred not to apply to the revision 3 part the Onyx4 prints ([r300-kernel-interrupts.md](../../software/kernel/r300-kernel-interrupts.md#delivery-through-the-pic-inta-and-intb)).

## Board wiring

- **Outputs.** Two DVI-I connectors per card: entry 0x3300 of the ROM connector table (DDC line 3, first DAC, internal TMDS transmitter) and entry 0x3211 (DDC line 2, second DAC, external transmitter); values established, meaning inferred from the public layout ([images-and-tables.md](../rom/images-and-tables.md)). Which connector is DAC 1, DAC 2 or the panel link, and which channel is CRTC 1 or CRTC 2, is **unknown** (the user's guide 007-4634-002 gives the connectors per board but not the register mapping); settled by tracing the X module's connector-layout reader against the CRTC and DAC registers it programs.
- **Pads.** `GPIOPAD_Y` at 0x1a4 holds strap-like bits: bits 7:6 choose between `sg3.bin` and `sg3a.bin` in the flash tool; the X module uses another bit (bit 2, with `GPIOPAD_MASK` 0x198 = 4 and `GPIOPAD_EN` 0x1a0 = 0) for a "No TV dongle present" test ([rom](../rom/host-contract.md#firmware-and-flashing)). GPIO pads are also used by the swap-barrier and frame-lock code ([r300-swap-framelock.md](../../software/kernel/r300-swap-framelock.md)). What drives the pad inputs on the board is **unknown**, settled by a board photograph showing strap resistors on those pads or an SGI schematic.
- **Interrupt pins.** One handler on lines A and B; the pin pair is the card's slot number s and s xor 4 on the bridge ([r300-kernel-interrupts.md](../../software/kernel/r300-kernel-interrupts.md#delivery-through-the-pic-inta-and-intb)); slot arithmetic is in [onyx4-bus-attach.md](../../software/kernel/onyx4-bus-attach.md#verdict).
- **I2C.** The compositor path uses the chip's I2C registers 0x2e0, 0x2e4 and 0x2e8; the ROM's X2 external-transmitter script uses the I2C engine at address 0x70 (8-bit form; 7-bit 0x38 inferred; the part is unknown).

### Image-sync option board

**Established.** A separate PCI function is accepted with vendor 0x10a9 and device 0x100c or 0x100f. Its driver (`is1.o`) uses status and control offsets 0x24, 0x28, 0x2c, 0x30, 0x34, 0x40, 0x60 and 0x74 of its own window, and reaches the graphics card's CRTC registers at 0x50, 0x210 and 0x310. Resynchronisation masks 0xfdfeffff at 0x50 and, when applicable, at 0x3f8, then writes the saved line value masked by 0x7ff to 0x210 and 0x310. The board's field meanings and wiring are **unknown**; the full register map is in [r300-imagesync-card.md](../../software/kernel/r300-imagesync-card.md) and [image-sync-functions.md](../../software/kernel/image-sync-functions.md).

### Compositor probe and maps

**Inferred.** Attach probes for an optional compositor over the card's I2C engine. It reads device 0xab registers 87 and 90 and accepts a result only when the first value has both high nibbles set to 1, no disallowed bits under the stated mask, and the second has a nonzero low 24 bits. A failed read means no compositor. The bus-error callback and compositor accessors accept only dword indexes 184 to 186 (byte offsets 0x2e0 to 0x2e8); the I2C read path masks and writes 0x2e0 and 0x2e4, sets bit 12, then polls bits 2:0 up to ten times with a 2000-unit delay (established). The compositor's register meanings and wiring are **unknown**; the routes are the kernel's compositor tile routine and the multipipe user guides ([r300-swap-framelock.md](../../software/kernel/r300-swap-framelock.md)).

**Established.** The map ioctl rejects offsets and sizes that are not multiples of 16384. Map type 1 is the single register map and records the register window plus 0x40 and 0x898; types 0 and 1 may reserve write-combining space. These are the driver's map rules, not a claim about hardware topology.

## Unknowns that remain

1. Which card (X1 or X2) and which bus path an Onyx4 has: a published raw PCI listing or `hinv -vvv` would settle it.
2. BAR sizes and prefetch bits for BARs 0 and 1: a configuration dump.
3. The chip's state after the option ROM runs: the ROM's register writes are tabulated in [init-scripts.md](../rom/init-scripts.md); what they leave is the sum of those writes against the register defaults.
4. The byte lane of the single-byte stores through the bridge, and the swap value left in `BUF_SWAP`.
5. Interrupt route through the bridge and level or edge.
6. Which chip code is an X1 and which an X2.
