# gart: AGP aperture and PCI GART registers

The chip-side translation of bus addresses on the R3xx-class FireGL boards (R300 in the FireGL X1, R350 in the X2): the AGP control word `AGP_CNTL` (0x174), the high half of the AGP base `AGP_BASE_2` (0x15c) and the PCI GART registers `AIC_CNTL`, `AIC_PT_BASE`, `AIC_LO_ADDR` and `AIC_HI_ADDR` (0x1d0 to 0x1e0). Other names: graphics address remapping table, GTT, AGP aperture, "AIC" (the prefix of the public Linux names; the AMD M56 reference uses it for the unit that receives translated addresses). The two aperture location words `MC_AGP_LOCATION` (0x14c) and `AGP_BASE` (0x170) are in the [display](../display/README.md) unit.

The register map is [registers.toml](registers.toml), graded inferred throughout because the offsets and names come only from public Linux; [registers.md](registers.md) is the generated table.

Grades follow [AGENTS.md](../../AGENTS.md) section 5. **Established** marks what public Linux `radeon` code does (pinned commit db2ddb871435, `r100.c`, `radeon_gart.c`, `radeon_agp.c`, `radeon_reg.h`); it is a cross-check, not proof of what the silicon does. Neither the AMD R3xx 3D Register Reference nor the R5xx Acceleration guide has an entry for any register here (both searched for GART, AIC and PCIGART; only command-processor apertures match).

## What IRIX does

**Established** for the shipped software: no routine of the kernel object (`fglrx.o`) or the X module (`fglrx_drv.so`) reaches `AIC_*` or `AGP_CNTL` by a constant offset, and the only computed-offset route to registers is the vendor protocol extension's register get and set requests, which take any offset from the request and which no shipped software was found to use for these registers ([rbbm](../rbbm/README.md#what-irix-does)). The X module parks the aperture: the AGP-init stub in `R200DRIScreenInit` sets the two aperture words to size 0 and base -1, so `AGP_BASE` and `MC_AGP_LOCATION` become 0xffffffff. Every buffer the card reads is made reachable with `pciio_dma_addr` and used by its bus address ([onyx4-bus-attach.md](../../software/kernel/onyx4-bus-attach.md#verdict), [r300-kernel-dma.md](../../software/kernel/r300-kernel-dma.md#short-answers)). Accesses through computed offsets were not traced, so a use through a computed register address is not excluded for the kernel object. The registers below therefore describe the chip for a guest that uses them, not what IRIX does.

## Enabling the PCI GART

**Established** (`r100_pci_gart_enable`, valid for R100 to R300-class parts): in order, read-modify-write `AIC_CNTL` to set bit 1 (`DIS_OUT_OF_PCI_GART_ACCESS`, discard requests outside the configured range); write `AIC_LO_ADDR` with the first address of the translated range and `AIC_HI_ADDR` with the last; write `AIC_PT_BASE` with the bus address of the table; read-modify-write `AIC_CNTL` to set bit 0 (`PCIGART_TRANSLATE_EN`). Disable (`r100_pci_gart_disable`) sets bit 1, clears bit 0 and zeroes both range registers. `AGP_CNTL` bits 5:0 select the AGP aperture size in a public encoding (0x00 256 MB, 0x20 128 MB, 0x30 64 MB, 0x38 32 MB, 0x3c 16 MB, 0x3e 8 MB, 0x3f 4 MB; inferred from `radeon_reg.h`, as the register file grades it).

## Table format and address translation

- **Table.** A single-level table in host memory of 32-bit entries, one per 4 KB page of the range, so its size is the number of 4 KB pages in the range times 4 bytes (**established**, `r100_pci_gart_init`, `radeon_gart_table_ram_alloc`: the R1xx to R3xx chips need the table in system memory). Entry i holds the bus address of page i, stored with a little-endian 32-bit store and no flag bits (`r100_pci_gart_get_page_entry` returns the address unchanged and `r100_pci_gart_set_page` stores its low 32 bits). The table's alignment and what bits 11:0 of an entry mean are **unknown**; Linux writes them as zero and an AMD register reference for these registers would settle them.
- **Lookup.** **Inferred** from how Linux places the range: the page index is the offset of the request from `AIC_LO_ADDR` in 4 KB units, and a translated request goes to the entry's bus address plus the offset in the page. Linux sets `AIC_LO_ADDR` equal to the start of its GTT and `AIC_HI_ADDR` to its end.
- **AGP aperture form.** For a window set by `MC_AGP_LOCATION` and `AGP_BASE`, the AMD M56 reference (page 2-3) states that the address sent on is the requested address minus the window start plus `AGP_BASE`, with the start on a 4 MB boundary and `AGP_BASE` bits 21:0 zero; a start above the top makes the window non-existent and all addresses go to the PCI or frame buffer side. **Established** for M56 and RS690, **inferred** for R300 and R350 (same fields, same Linux code). Linux (**established**, `r100_mc_program`) encodes the window in `MC_AGP_LOCATION` as the start of the range in bits 15:0 and its last address in bits 31:16, both in 64 KiB units, and writes `AGP_BASE` with the bus address of the start; a card without AGP gets 0x0fffffff (start above top, an empty window) and `AGP_BASE` 0. Whether a start off a 4 MB boundary works on the R300 is **unknown**; an AMD R300 memory-controller description would settle it. `AGP_BASE_2` (0x15c) extends the base above 32 bits: Linux writes bits 39:32 of the base into its low byte for chips after the RV200 and zero when AGP is off (**established**, `r100_mc_program`); how it enters the formula is **unknown**, settled by the same AMD description. The rule for an overlap of the window and the frame-buffer range is **unknown**, and so is the effect of the AGP command enable bit on the card; an AMD description of the R300 memory controller's aperture decode or a measurement would settle both ([r300-inferred-rules.md](../../software/linux-sn2/r300-inferred-rules.md#9-rule-8-the-gtt-address-decode)).

## Reset values

**Unknown**: no source read states a reset value for `AGP_CNTL` or any `AIC_*` register, and IRIX never reads them. Linux reads `AIC_CNTL` before setting bits, so it does not assume a value. The AMD references held (R3xx, R5xx Acceleration rev 1.5, M56 rev 0.03o, RS690 rev 3.00o) list none of `AGP_CNTL`, `AIC_CNTL`, `AIC_PT_BASE`, `AIC_LO_ADDR` or `AIC_HI_ADDR`. Would be settled by an AMD reference for the R300 with a default column, or by Linux or another driver that writes them unconditionally on a freshly reset chip.

## Interrupts and DMA

The GART is **inferred** to raise no interrupt of its own: no `GEN_INT_STATUS` source belongs to it in the public headers, and no AMD text held covers the unit. The bit table in [r300-interrupts.md](../../software/linux-sn2/r300-interrupts.md#1-the-registers) names every bit of both registers that the public headers define (vertical sync, vline, snapshot, scratch and software, GUI idle, I2C, video-port and GUI DMA, panel and DVI detect and the rest) and none of them is a translation or table event; bits 16, 18 and 20 to 23 have no public name, so a GART event on one of those is **unknown** (no shipped path enables them). IRIX's enable and acknowledge paths are in [interrupts-and-waits.md](../display/interrupts-and-waits.md#a-interrupt-sources-and-acknowledge) (**established**, Linux headers plus the shipped driver).

The table is read by the chip as a bus master. The R300 and R350 translate card addresses toward host memory through this table; the card's own memory is not translated (**established**, Linux `r100_pci_gart_*` and its memory-controller set-up; no AMD text for these registers). The R420 PCI Express parts (R423, RV410) use a different PCI Express GART through an indirect register port and are not covered here (**established**; [r350-r420-delta.md](../display/r350-r420-delta.md#r420-over-r300)). Descriptor formats beyond the table entry above do not exist.

## Byte order

**Established** as what Linux does: it stores table entries with `cpu_to_le32`. That the chip reads them little-endian is **inferred** from that. On a big-endian host such as the IP35 the guest must store them byte-swapped, or the bridge's swap for the page the table lives in must undo the swap; which of the two the Onyx4 path would use is **unknown** because IRIX never builds a table (the card's DMA, including the ring and write-back page, runs with no byte swap chosen in the address or in the bridge's slot value, **inferred**: [byte order](../display/board-attachment.md#byte-order)). Would be settled by the bridge's DMA swap rules for the direct window against the entry layout, as in [r300-kernel-dma.md](../../software/kernel/r300-kernel-dma.md#the-bit-19-answer-in-full).

## Error behaviour and timing

- With bit 1 of `AIC_CNTL` set, requests outside the configured range are discarded (**established**, the Linux comment on that bit). What a translated request to an entry that was never written does, and whether a discarded read returns data, are **unknown**; Linux fills every entry before enabling, so no public code depends on it. Would be settled by an AMD register reference for the unit.
- Linux flushes nothing after changing an entry: its TLB flush, which it calls after binding or unbinding entries and at the end of the enable path, is an empty routine for this unit whose comment says the hardware seems to cache only one entry, which could hit a stale mapping if the first GART read matched it. **Established**; whether the cached entry is invalidated by a write to `AIC_PT_BASE` or `AIC_CNTL` is **unknown**; an AMD statement for the unit or a measurement would settle it.

## Revision differences and errata

- R300 and R350 share these registers and the Linux code path; R350 changes nothing here (**established**, `radeon_asic.c` gives both the same ASIC table). R420 adds a PCI Express variant on other register ports.
- Linux sets bits 19:17 of `AGP_CNTL` (0x000e0000, the TOML's `pre_r200_workaround`) as a "workaround some hw issues" for chips older than R200 only, so it does not apply to R300 or R350 (**established**, `radeon_agp.c`).
- No shipped IRIX software is a workaround for these registers: none reaches them by a constant offset.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md) (bit meanings in [Enabling the PCI GART](#enabling-the-pci-gart)) |
| reset values | Unknown: none of the six held AMD references lists these registers and no source states a reset value; would be settled by an AMD reference for the R300 with a default column, or a driver that writes them unconditionally on a freshly reset chip. See [Reset values](#reset-values) |
| bring-up sequence | [Enabling the PCI GART](#enabling-the-pci-gart) |
| interrupts | [Interrupts and DMA](#interrupts-and-dma): no `GEN_INT_STATUS` bit belongs to the GART (checked against the table of named bits; bits 16, 18 and 20 to 23 are unnamed) |
| DMA and descriptor formats | [Table format and address translation](#table-format-and-address-translation) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour and timing](#error-behaviour-and-timing) |
| timing and ordering | [Error behaviour and timing](#error-behaviour-and-timing) |
| revision differences | [Revision differences and errata](#revision-differences-and-errata) |
| software expectations | [What IRIX does](#what-irix-does) |
| pixel formats and arithmetic | Not applicable: the registers translate addresses and move no pixels |
| algorithms | [Table format and address translation](#table-format-and-address-translation) |
| errata and driver workarounds | [Revision differences and errata](#revision-differences-and-errata) |
| board wiring | [Board wiring](../cp/README.md#board-wiring) (the registers are inside the chip and have no pins of their own; the bus the chip faces is in [board-attachment.md](../display/board-attachment.md#bus-attachment)) |

Checklist: complete

## Cold read

Last read at af708b447d60 on 2026-12-24: 3 gaps fixed, 8 hardware-only, 6 model approximations listed below.

- Model keeps `AIC_*` as plain storage and never translates card requests through the table, which the page says R300 and R350 do.
- Model accepts any 64 KiB-aligned AGP window start; the page leaves a start off a 4 MB boundary unknown on R300.
- Model refuses a surface in the window when the window does not start at `AGP_BASE`, where the page infers an offset formula for R300, or when a stored `AGP_BASE_2` is nonzero, whose part the page leaves unknown; without its monitor option the model drops the `AGP_BASE_2` write and does not see the value.
- An AGP window overlapping the frame-buffer range resolves to board memory; the page leaves the rule unknown.
- Model does not read the AGP command enable; a programmed window and nonzero `AGP_BASE` stand for it.
- `AGP_CNTL` aperture bits do not size the model's window; placement reads only `MC_AGP_LOCATION`, `AGP_BASE` and `AGP_BASE_2`.
