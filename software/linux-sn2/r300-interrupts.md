# R300, R350 and R420 interrupts: GEN_INT_CNTL and GEN_INT_STATUS, what Linux enables, and what happens when none arrives

Which interrupt sources the legacy general interrupt registers of the R300, R350 and R420 carry, which of them the Linux `radeon` driver enables and acknowledges and how, which kernel paths wait for an interrupt and which do not, and what the kernel does when the card's interrupt never reaches it. It sits beside [the probe and mode-set page](radeon-r350-probe-and-modeset.md#11-is-the-card-interrupt-required), which first listed the waits; this page owns the register bits and the full account. How the line reaches a processor on a Prism is on the platform side (the chips repository, `platforms/sn2/prism-t2-kernel.md`).

Other inferred R300, R350 and R420 rules (tiling, points, the GTT address decode) are in [inferred rules](r300-inferred-rules.md).

**Grades.** *established*: read in full in the named public file at the named revision. *software expectation*: what a public driver writes or relies on, never a statement about silicon. *inferred*: reasoned, reason given. *unknown*: no public source states it. Linux names the bits and their use; no AMD document held here defines `GEN_INT_CNTL` or `GEN_INT_STATUS` at offsets `0x40` and `0x44` (section 7), so every bit position below is a software expectation.

**Sources.** Linux `linux-sn2` commit `eb5ca12536d3` (the kernel of the Prism live image), `drivers/gpu/drm/radeon/`: `radeon_reg.h`, `r100d.h`, `r100.c`, `r300.c`, `radeon_irq_kms.c`, `radeon_fence.c`, `radeon_asic.c`, `radeon_kms.c`, `radeon_connectors.c`; `drivers/gpu/drm/drm_vblank.c`. Line numbers refer to that commit. AMD *Radeon R3xx 3D Register Reference* revision 1.0, *Radeon R5xx Acceleration* revision 1.5 and the M56 register reference revision 0.03o, searched as text.

## 1. The registers

`GEN_INT_CNTL` is at `0x40` and `GEN_INT_STATUS` at `0x44` in the register aperture. One 32-bit register each. The same Linux callbacks (`r100_irq_set`, `r100_irq_process`, `r100_get_vblank_counter`, the `r100_hpd_*` set) serve the R300, R350 and R420: they sit in the `r300_asic` and `r420_asic` tables (`radeon_asic.c:361-406`, `:497-520`), so the three chips present one interrupt register pair to this driver (*established* for the driver, *inferred* for silicon).

| Bit | `GEN_INT_CNTL` (enable) | `GEN_INT_STATUS` | Linux | Grade |
|---|---|---|---|---|
| 0 | `CRTC_VBLANK_MASK` | `CRTC_VBLANK_STAT` | enable while head 1 has a vblank user (a vblank wait or a page flip); handler calls `drm_handle_vblank` and completes a flip | software expectation (`radeon_reg.h:1013-1034`, `r100.c:735-737`, `:799-807`) |
| 1 | `CRTC_VLINE` | `CRTC_VLINE_STAT` | never used | software expectation (`r100d.h:196-203`) |
| 2 | `CRTC_VSYNC` | `CRTC_VSYNC_STAT` | never used | software expectation |
| 3 | `SNAPSHOT` | `SNAPSHOT_STAT` | never used | software expectation |
| 4 | `FP_DETECT_MASK` | `FP_DETECT_STAT` | DVI hot-plug of connector HPD_1; handler queues the hot-plug work, which re-detects every connector | software expectation (`r100.c:743-745`, `:817-820`) |
| 5, 6, 7 | `CRTC2_VLINE`, `CRTC2_VSYNC`, `SNAPSHOT2` | the `_STAT` forms | never used | software expectation |
| 8 | none | `CAP0_INT_ACTIVE` | never read | inferred (name only) |
| 9 | `CRTC2_VBLANK_MASK` | `CRTC2_VBLANK_STAT` | as bit 0 for head 2 | software expectation (`r100.c:739-742`, `:808-816`) |
| 10 | `FP2_DETECT_MASK` | `FP2_DETECT_STAT` | as bit 4 for HPD_2 | software expectation |
| 11 | `VSYNC_DIFF_OVER_LIMIT` | `_STAT` | never used | software expectation |
| 12 to 15 | `DMA_VIPH0..3_INT_EN` | `DMA_VIPH0..3_INT` | never used (video capture) | software expectation |
| 17 | `I2C_INT_EN` | `I2C_INT` | never used (DDC is bit-banged) | software expectation |
| 19 | `GUI_IDLE_MASK` | `GUI_IDLE_STAT` | **defined, never enabled**: `r100_irq_set` has no case for it and `r100_irq_ack` leaves it out of its mask | software expectation (`radeon_reg.h:1018`, `r100.c:723-755`, `:768-779`) |
| 24 | `VIPH_INT_EN` | `VIPH_INT` | never used | software expectation |
| 25 | `SW_INT_ENABLE` (`SW_INT_EN`) | `SW_INT_TEST` | the software interrupt, used to signal a fence; enabled while a fence waiter sleeps; handler calls `radeon_fence_process` | software expectation (`radeon_reg.h:1019`, `:1033`, `r100.c:732-734`, `:795-797`) |
| 26 | none | `SW_INT_FIRE` | write 1 to raise the software interrupt: bit 25 of the status then reads 1 | software expectation (`radeon_reg.h:1032`, `r100.c:887-888`) |
| 27 to 31 | `GEYSERVILLE`, `HDCP_AUTHORIZED_INT`, `DVI_I2C_INT`, `GUIDMA`, `VIDDMA` | the `_STAT` forms | never used | inferred (names from `r100d.h:254-`; no use read) |

The AMD register tables name no other source that Linux enables. Every bit marked "never used" is absent from `r100_irq_set` and `r100_irq_ack`, so a model that drives only bits 0, 4, 9, 10 and 25 meets everything this kernel does.

## 2. Enable, acknowledge and fire

- **Enable.** `r100_irq_set` rebuilds the whole `GEN_INT_CNTL` from driver state on every change and reads it back to post the write (`r100.c:723-755`): bit 25 when any fence waiter holds the ring's interrupt count (`ring_int`), bit 0 or 9 when that head has a vblank user or a pending flip, bit 4 or 10 for each connector with a hot-plug pin. The driver never sets a bit read-modify-write; an enable write replaces the register. Software expectation.
- **Acknowledge.** `r100_irq_ack` reads `GEN_INT_STATUS`, writes the value it read straight back to `GEN_INT_STATUS` when it is non-zero, and returns the bits in the mask 0, 4, 9, 10 and 25 (`r100.c:768-779`). The register therefore **clears a bit when a 1 is written to it** (write-1-to-clear), including bits the driver does not handle. The handler loops until a read returns none of its bits (`r100.c:781-826`). Software expectation.
- **Fire.** Writing 1 to bit 26 raises the software interrupt; the fence emit puts that write into the command stream after the fence value (`r100_fence_ring_emit` `r100.c:869-889`, `r300_fence_ring_emit` `r300.c:212-244`; R420 uses the R300 ring operations, `radeon_asic.c:513-514`). A read of status returning bit 26 set would make the acknowledge write refire, so it must read 0 (inferred from the acknowledge above).
- **Masked reads.** The status register shows an event whether or not it is enabled: the acknowledge path writes back the whole value, and the disable path reads status once after clearing `GEN_INT_CNTL` and writes it back (`r100_irq_disable`, `r100.c:757-766`), which only makes sense if events latch while masked (inferred).
- **Line.** The card drives INTA while `GEN_INT_STATUS & GEN_INT_CNTL` is non-zero (inferred from the enable and acknowledge sequence; no public text states it for these chips). The M56 register reference, an R5xx-generation part with its interrupt registers in a different block, says the same of its own registers: the status bits "can be polled and acknowledged even if interrupts are disabled", the control bits decide whether a status bit "is enabled to drive the system interrupt pin", and the pin is not driven unless enabled in PCI configuration space. That is a sibling chip, so it fills no field here.

## 3. How the driver uses them, in order

1. `radeon_irq_kms_init` (`radeon_irq_kms.c:308-347`): initialises vblank support, decides MSI, then installs the handler. MSI is refused for families before the RV380 and for any card with an AGP capability (`radeon_msi_ok` `:238-247`; the flag comes from the capability in `radeon_kms.c:124-125`), so a Prism card, which has one, uses the legacy line, `pdev->irq`. If the line is not connected (`IRQ_NOTCONNECTED`) the install fails with `-ENOTCONN`, otherwise nothing waits on it.
2. `radeon_irq_install` (`:198-217`): pre-install clears all enables and runs the handler once (writes `GEN_INT_CNTL`, reads and acknowledges `GEN_INT_STATUS`), then `request_irq(irq, ..., IRQF_SHARED)`. The log line "radeon: irq initialized." follows whether or not an interrupt ever arrives.
3. `r100_hpd_init` (`r100.c:604-617`) sets each hot-plug polarity from the sensed state and enables bit 4 or 10. See section 6.
4. After that the register is rewritten only when a user comes or goes (section 4).

## 4. Which paths need the interrupt

| Path | Needs the card interrupt? | Without it | Source |
|---|---|---|---|
| Probe, ring test, indirect-buffer test | no: poll the scratch register in 1 µs steps | unaffected | `r100.c:3675-3782` |
| Fence wait (`radeon_fence_wait`, GEM wait-idle, buffer move) | **no**: the wait first reads the fence value; only a wait that finds it unsignalled sleeps, enabling bit 25 first and re-checking | wakes by the lockup worker, which `radeon_fence_emit` queues every `HZ/2` (0.5 s) and which polls the fence value and wakes every sleeper; each sleeping wait then costs up to 0.5 s instead of finishing at once | `radeon_fence.c:105-121`, `:267-306`, `:381-410`, `:477-513` |
| GPU lockup detection | no | the same worker declares a lockup from a ring that stops advancing; it does not depend on the interrupt | `radeon_fence.c:293-306` |
| Mode set, framebuffer console, fbdev creation | no | unaffected | [probe page](radeon-r350-probe-and-modeset.md#11-is-the-card-interrupt-required) |
| `drm_crtc_wait_one_vblank`, reached from `FBIO_WAITFORVSYNC` | **yes**, and the head's frame counter must also advance: the wait ends when the vblank count read by `drm_handle_vblank` changes | times out after 100 ms (`msecs_to_jiffies(100)`) and warns "vblank wait timed out on crtc N" | `drm_vblank.c:1310-1334`, `r100.c:845-851` (the counter is `CRTC_CRNT_FRAME`, `0x214`, and `CRTC2_CRNT_FRAME`, `0x314`) |
| User-space page flip (`DRM_IOCTL_MODE_PAGE_FLIP`) | **yes** | the flip waits for a vblank interrupt (bit 0 or 9) to complete; a compositor or double-buffered program stalls | `radeon_display.c:283-470` |
| Hot-plug of the DVI connector | **yes** (bit 4 or 10) | a monitor change is not noticed on that connector; the VGA connector is polled every 10 s instead | `r100.c:817-828`, probe page section 6 |
| Software interrupt as a fence signal | covered by the fence row | | |
| GUI idle | not used | | `r100.c:768-779` |

What the kernel does with no interrupt at all, in one line: boots, sets the mode, runs 3D and waits on fences with a 0.5 s worst-case delay per sleeping wait, and loses only vblank waits (100 ms each, with a warning), user-space flips and DVI hot-plug.

An asserted line that is never delivered cannot hang the probe or the framebuffer client. The opposite case, a delivered interrupt with no status bit set, makes the handler return `IRQ_NONE` (`r100.c:786-789`), harmless for the occasional stray and a normal shared-line outcome.

**A count of zero is the expected idle value.** After a boot, a framebuffer console and a 3D program that never sleeps on a fence, nothing has enabled an interrupt source, so `/proc/interrupts` shows 0 for the card's line on real hardware as well. Delivery is shown only by a sleeping fence wait (bit 25) or a vertical-blank wait or flip (bit 0 or 9) followed by a non-zero count.

## 5. Vertical blank

The vblank interrupt is `CRTC_VBLANK_STAT` (head 1) and `CRTC2_VBLANK_STAT` (head 2). To complete a wait it must be raised once per frame while its enable is set, and the frame counter must have advanced by then: `drm_handle_vblank` recomputes the count from `radeon_get_vblank_counter_kms`, which reads `CRTC_CRNT_FRAME` and adjusts it by the distance to the start of vertical blank (`radeon_kms.c:744-811`, software expectation; the scan-out position comes from the CRTC line registers). `CRTC_VBLANK_SAVE`-style latching of the bit in `CRTC_STATUS` (bit 1) is a separate register and is not an interrupt. When the first `drm_vblank_get` enables bit 0, the driver disables it again as soon as the last user leaves (`vblank_disable_immediate`, `radeon_irq_kms.c:314-315`), so a model sees the enable bit toggle around every wait.

## 6. Hot-plug (bit 4 and bit 10)

`FP_GEN_CNTL` (`0x284`) bit 8 is `FP_DETECT_SENSE` and bit 9 is `FP_DETECT_INT_POL`; `FP2_GEN_CNTL` (`0x288`) has the same two (`radeon_reg.h:910-911`, `:934-935`). `r100_hpd_set_polarity` writes the polarity from the sensed state: connected clears it, disconnected sets it (`r100.c:568-594`). Read as the rule "the event is the sense taking the polarity's value", a connected monitor with polarity 0 raises the interrupt on removal, and a disconnected one with polarity 1 on insertion (*inferred*: Linux states the setting, not the comparison). Linux re-reads the sense and rewrites the polarity inside the hot-plug work (`radeon_connector_hotplug`, `radeon_connectors.c:40-52`), so a model that holds the status bit until acknowledged and re-evaluates after the polarity write cannot loop. A board whose monitor never changes needs no event: bit 4 stays 0.

## 7. What the AMD references say

Searched as text, the *R3xx 3D Register Reference* revision 1.0 has no entry for `GEN_INT_CNTL`, `GEN_INT_STATUS`, `SW_INT` or `VBLANK`: it is a 3D-block reference. The *R5xx Acceleration* revision 1.5 has none of the first three and mentions interrupts only for the R5xx scratch-register compare (an interrupt when a scratch pair reaches the driver's timestamp pair, section "Updated CP Scratch compare logic"), an R5xx addition that R3xx-era Linux does not use. The M56 register reference defines `GEN_INT_CNTL` and `GEN_INT_STATUS` at `0x100` and `0x104` of its video-capture block with only the video-port DMA, I2C and capture bits, and a second `GEN_INT_STATUS` at `0x104` in the display block with two bits (display controller and VGA interrupt); that is the later display architecture, not these chips. So the bit layout of section 1 rests on Linux alone: no AMD or SGI document fixes it for the R300, R350 or R420.

## 8. What a model needs for the full set

In increasing order of effort, each step enough for the kernel behaviour named:

1. **Software interrupt (fences).** Status bit 25 set by a write of bit 26, write-1-to-clear on bit 25, line = `status & enable`. This ends the 0.5 s wait per sleeping fence.
2. **Vertical blank (waits, flips).** A 60 Hz frame event per enabled head that sets bit 0 (head 1) or 9 (head 2) in status and advances `CRTC_CRNT_FRAME` or `CRTC2_CRNT_FRAME`, held while the head is enabled (`CRTC_GEN_CNTL` bit 25 or its head 2 form). This ends the 100 ms vblank timeout and lets flips complete.
3. **Hot-plug.** Sets bit 4 (10) when the connector sense differs from the polarity the driver set; needs a monitor attach and detach event. Needed only to follow a monitor change at run time.
4. Everything else in the table: no events; reads return 0 and a write of 1 does nothing.

The status register must also accept a write of any bits at word width without a fault, since the driver writes back whatever it read. Byte and half-word accesses to these two registers are not used by this driver.

## 9. Unknown

| Unknown | Route |
|---|---|
| Whether the chip raises INTA while an enabled status bit is set (level) or once per event | no public source; the driver works with either as long as the line drops when the status bits clear |
| Reset values of both registers | no source; the driver clears the enable first and acknowledges whatever status reads |
| Silicon differences between R300, R350 and R420 in these two registers | none visible in the shared driver code; no AMD text held |
| Whether bit 19 (GUI idle) raises anything on these chips | no software enables it |
