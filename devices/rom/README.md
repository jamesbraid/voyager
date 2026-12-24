# rom: FireGL option ROM images

Other names: the video BIOS, VBIOS, "BIOS" or "ROM" of the Onyx4 FireGL boards, the card's expansion ROM (PCI ROM BAR, `rom.le`), the ATI legacy table BIOS (the format Linux reads as COMBIOS, not AtomBIOS), the files `sg2.bin`, `sg3.bin` and `sg3a.bin` under `usr/gfx/ucode/VOYAGER/`, and the flash tool `sg2flash`.

The two video option ROM images that IRIX 6.5.22 ships for the Onyx4 FireGL X1 (`sg2.bin`, PCI 1002:4e47) and X2 (`sg3.bin`, PCI 1002:4e4b), read as data and as 16-bit x86 code: header and tables, the init the kernel's x86 emulation runs, the video interrupt and VESA services, and the differences between the two boards and from the 6.5.30 images. The 6.5.30 images (`sg2.bin`, `sg3.bin`, `sg3a.bin`) are described in [option-roms.md](../../software/ucode/option-roms.md); these pages add the 6.5.22 pair and the comparison, and go further than that page on the init's register sequence and the services.

The images themselves are not in this repository, and no byte dump of them is: offsets, field values and register sequences only. The 6.5.22 pair is in the IRIX 6.5.22 patch `SG0005448` (`usr/gfx/ucode/VOYAGER/`, 45056 bytes each; hashes in [onyx4-bus-attach.md](../../software/kernel/onyx4-bus-attach.md)); the 6.5.30 images are in the 6.5.30 install at the same path (40960 bytes each).

## Pages

| Page | What it covers |
|---|---|
| [images-and-tables.md](images-and-tables.md) | PCI expansion ROM header, PCI data structure, the ATI table header and every table it points to, the VESA and PMID blocks |
| [init-scripts.md](init-scripts.md) | The register and PLL script tables the init interprets, entry by entry, and what changed between 6.5.22 and 6.5.30 |
| [init-sequence.md](init-sequence.md) | The init entry in execution order: ports, registers, values, the monitor detection and the sg3 transmitter set-up |
| [int10-vesa-services.md](int10-vesa-services.md) | The `int 0x10` function table, the VBE functions, the vendor functions, the modes, and what mode 0x107 programs |
| [differences.md](differences.md) | sg2 against sg3, and 6.5.22 against 6.5.30 |
| [host-contract.md](host-contract.md) | What the 6.5.30 ROM expects of the code that runs it (I/O window, writable image, waits, chipset bridge fix), the state it leaves, errors, and the flash tool's image selection |

## Summary of what the images do

- **Init (offset 3), 6.5.22 sg2 (sg3 in brackets).** Reads the card's I/O BAR, records where it runs in three scratch words, clears the other BIOS scratch registers, runs the ASIC init 1 register script (bus control, CRTC and DAC control, memory-controller indirect writes), sets up the VGA ports and the real-mode vectors (0x10 and 0x6d to the ROM's handler), then the main set-up: PLL init script, ASIC init 2 script (including the internal TMDS block), a DDR-style memory-mode load through `SDRAM_MODE_REG`, the memory size literal (256 MB, **inferred**; a published inventory reports 128 MB for an X1, so the X1's size is **unknown** and a `gfxinfo` transcript or product data sheet for an X1 would settle it, [memory size](../../software/ucode/option-roms.md#memory-size-slots-0x5e-and-0x48)), a second-DAC test, the monitor detection over DDC (software bit-bang for the X1, the chip's I2C engine for the X2), the dynamic clock script, display-combination and scratch-byte set-up; for the X2 the external transmitter script (five register writes to the device at I2C address 0x70); a text mode 3 set; the title line; and a checksum fix-up. See [init-sequence.md](init-sequence.md).
- **Services.** The ROM replaces vectors 0x10 and 0x6d with a handler for the standard `int 0x10` functions 0x00 to 0x13, 0x1a, 0x1b and 0x1c, the VBE functions 0x00 to 0x0a, 0x10 and 0x15 (the rest return unchanged), and 15 vendor functions under `ah` = 0xa0. VBE mode 0x107 (1280 by 1024, 8 bits per pixel) is in the 56-mode list and the mode records, and the mode set programs the CRTC timing for 1280 by 1024 with a 256-entry palette. See [int10-vesa-services.md](int10-vesa-services.md).
- **6.5.22 against 6.5.30.** The later ROM drops the monitor detection and the internal TMDS programming and the DFP table, adds a host-bridge fix, and changes a few register values; the mode list, mode records, VBE handlers and script interpreters are unchanged. See [differences.md](differences.md).

## Grades

Every fact on these pages carries one of the three labels of the [evidence section of AGENTS.md](../../AGENTS.md#5-evidence-software-only-any-source), read as follows.

- **established**: read in the image bytes (a table, a field, or the whole body of a routine), or counted from a measurement of the images (routine counts, byte comparisons).
- **established**: what a shipped or public program does or needs, not what the silicon does. A name, layout or meaning taken from a public source: the PCI Local Bus specification, the VESA BIOS Extension, and the Linux radeon driver (`drivers/gpu/drm/radeon/radeon_reg.h`, `radeon_combios.c`) at the pinned commit of `references/code/linux`; a register name from there is a cross-check, not proof of what this board does.
- **inferred**: a run of the ROM's own x86 code under a CPU emulation, with a small model standing in for the chip (a register file that returns what was last written; the PCI configuration mechanism, the BIOS time-of-day timer and interrupt 0x1a answered by the model; I2C status registers reading as ready; every other detection read returning zero). It shows what the ROM writes, and in what order, given those answers. It is model behaviour and never hardware evidence, so these results stay inferred. The harness is not committed, so they cannot be reproduced from this repository; the same sequences read statically from the images are established as what the code does (see [init-sequence.md](init-sequence.md#method)).
- **established**: none here. No hardware was read.
- **inferred**: a reading with its reasoning stated.
- **inferred**: none here. A model that differs from the source states the difference; the pages describe none.
- **unknown**: nothing read supports a value or meaning; the routes tried are named, and the entry is in [questions/open-questions.md](../../questions/open-questions.md#option-rom).

Register names in the "Linux name" columns are the public Linux names; names marked as this repository's display unit are the names of [devices/display](../display/README.md). `P` is the base of the card's I/O BAR (configuration offset 0x14), and "indexed" and "direct" are the two ways the init reaches registers through it, described in [init-sequence.md](init-sequence.md#how-the-chip-is-reached).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [ATI legacy table header](images-and-tables.md#ati-legacy-table-header) |
| reset values | [Reset and state after init](host-contract.md#reset-and-state-after-init) |
| bring-up sequence | [What the ROM expects of its host](host-contract.md#what-the-rom-expects-of-its-host) |
| interrupts | [Interrupts, DMA, byte order and timing](host-contract.md#interrupts-dma-byte-order-and-timing) |
| DMA and descriptor formats | Not applicable: the ROM's init path starts no bus-master transfer and the image has no descriptors ([Interrupts, DMA, byte order and timing](host-contract.md#interrupts-dma-byte-order-and-timing)) |
| byte order | [Interrupts, DMA, byte order and timing](host-contract.md#interrupts-dma-byte-order-and-timing) |
| error behaviour | [Error behaviour](host-contract.md#error-behaviour) |
| timing and ordering | [Interrupts, DMA, byte order and timing](host-contract.md#interrupts-dma-byte-order-and-timing) |
| revision differences | [sg2 against sg3](differences.md#sg2-against-sg3) |
| software expectations | [What the ROM expects of its host](host-contract.md#what-the-rom-expects-of-its-host) |
| pixel formats and arithmetic | [Mode information for mode 0x107 and neighbours](int10-vesa-services.md#mode-information-for-mode-0x107-and-neighbours) |
| algorithms | [How the tables are read](init-scripts.md#how-the-tables-are-read) |
| errata and driver workarounds | [Revision differences and errata](host-contract.md#revision-differences-and-errata) |
| board wiring | [Connector info and hardware config](images-and-tables.md#connector-info-slot-0x50-and-hardware-config-slot-0x36) gives the two connectors. Unknown: the DDC pin bits in the GPIO records at 0x5d03 and 0x5d1d (sg2 6.5.22) are not decoded, and the strap that feeds the X2 selector pads (`GPIOPAD_Y` bits 7:6) is not known; would be settled by decoding those records, from the 6.5.22 images or the 6.5.30 DDC transport, and by the board's strap wiring in a published board description |

Checklist: complete

## Method and limits

The images were extracted from the patch's inst archive with the project's own extraction code and checked against the hashes recorded in [onyx4-bus-attach.md](../../software/kernel/onyx4-bus-attach.md). Tables were decoded with a table decoder kept in the shared tools checkout. Code was disassembled as 16-bit x86 in the analysis container and walked with a recursive-descent disassembler (Capstone, 16-bit mode); a decompiler was not used. The ROM's own code was run under a CPU emulation to log the real order of register accesses (see [init-sequence.md](init-sequence.md#method)); that harness is not committed here, since tools live in the shared tools checkout, and the open questions list it as a follow-up.

Limits: no hardware was read; the monitor-dependent branches, the DDC transfers and the I2C results are not reproduced by the model, and the model run of the 6.5.22 sg3 image returned one default mode record for every mode, for a cause not found ([mode information](int10-vesa-services.md#mode-information-for-mode-0x107-and-neighbours)); the mode list and records in the file are the same bytes as sg2's (established), so the mode information the file holds is not in doubt and the gap is only why the harness run diverged. That is a harness result, not a hardware fact: it would be settled by a static read of the sg3 6.5.22 init for the stores that set the BIOS data area fields at 0x484 and 0x485 (this image is in patch SG0005448, not in the shared binary store, which holds the 6.5.30 images only) or by a rerun against a model that answers the DDC probes as the sg2 run did. The outcome of each monitor-dependent DDC branch depends on the attached monitor's EDID bytes, so only a rerun with the I2C engine answering as an EDID EEPROM, or a published trace of a real board's probe, shows which branch a given monitor takes. Routines that no handler or init path reaches (for example the bodies behind unread callees) were not read.

## Cold read

Last read at af708b447d60 on 2026-12-24: 9 gaps fixed, 4 hardware-only, 9 model approximations listed below. Partial: why the model run of the sg3 6.5.22 image returned one default mode record for every mode, which needs a static read of that image (patch SG0005448, not in the shared binary store); the DDC pin bits in the GPIO records at 0x5d03 and 0x5d1d, readable from the image and not yet decoded.

- CONFIG_MEMSIZE reads 128 MB for the X1 from reset in the QEMU model; this page leaves the X1 size unknown, and the ROM writes 256 MB only during init.
- Registers 0xec, 0x118, 0x168, 0x184, 0x188, 0x18c, 0x2f4, 0x3e8, 0xaa0 and 0xd10 are store-only in QEMU with no effect; their meanings are unknown here too. 0x180 is store-only and unnamed there as well, though [init-scripts.md](init-scripts.md) names it R300_MC_INIT_MISC_LAT_TIMER from the xf86 header.
- QEMU's I2C_CNTL_0 (0x90) and DVI_I2C_CNTL_0 (0x2e0) never report done, where this page's harness reported ready. Partial: whether the sg3 6.5.22 status poll (routine 0x5ce7) ends on its own bound in QEMU.
- QEMU's I2C_CNTL_1 (0x94) and I2C_DATA (0x98) do nothing, so the sg3 external transmitter writes to address 0x70 go nowhere; the part behind 0x70 is unknown.
- QEMU's MC_STATUS (0x150) reads 0x1f at once (power-up and idle); whether a real chip's bit 4 is set under load is unknown.
- QEMU's PPLL_REF_DIV bit 15 (atomic update) clears at once; the real update latency is unknown.
- With monitor=vga, QEMU serves one 1024 by 768 test EDID; this page leaves the monitor-dependent branch unknown, so the model fixes one case.
- With no monitor, QEMU's DDC pads read back stored values. Partial: whether the sg2 6.5.22 bit-bang DDC transfer completes with no monitor in QEMU, which the page's own run did not reach.
- QEMU's VGA core starts all-zero (vga-posted off) and CONFIG_CNTL reads 0, which reports revision A11; the chip's power-on state is unknown.
