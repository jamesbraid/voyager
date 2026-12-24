/* generated from devices/crtc/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 7bc12af80f36c7bd96d3aa11885e6095c907e68ff86d17ac0e53b53231e0e5df */
/* second CRTC, cursor, palette and DAC registers of the R3xx-class FireGL
 * boards */
#ifndef R300_CRTC_GEN_H
#define R300_CRTC_GEN_H

#include <stdint.h>


/* palette_index: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_PALETTE_INDEX */
#define R300_CRTC_PALETTE_INDEX_OFFSET               0xb0u /* inferred */

/* palette_data: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_PALETTE_DATA */
#define R300_CRTC_PALETTE_DATA_OFFSET                0xb4u /* inferred */

/* palette_30_data: rw32, reset unknown; xf86-video-ati XORG-6_8_2
 * src/radeon_reg.h, RADEON_PALETTE_30_DATA */
#define R300_CRTC_PALETTE_30_DATA_OFFSET             0xb8u /* inferred */

/* crtc_vline_crnt_vline: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CRTC_VLINE_CRNT_VLINE */
#define R300_CRTC_CRTC_VLINE_CRNT_VLINE_OFFSET       0x210u /* inferred */

/* crtc_crnt_frame: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CRTC_CRNT_FRAME */
#define R300_CRTC_CRTC_CRNT_FRAME_OFFSET             0x214u /* inferred */

/* crtc_gui_trig_vline: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CRTC_GUI_TRIG_VLINE */
#define R300_CRTC_CRTC_GUI_TRIG_VLINE_OFFSET         0x218u /* inferred */

/* crtc_offset_right: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CRTC_OFFSET_RIGHT */
#define R300_CRTC_CRTC_OFFSET_RIGHT_OFFSET           0x220u /* inferred */

/* crtc_offset: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_CRTC_OFFSET */
#define R300_CRTC_CRTC_OFFSET_OFFSET                 0x224u /* inferred */

/* crtc_pitch: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_CRTC_PITCH */
#define R300_CRTC_CRTC_PITCH_OFFSET                  0x22cu /* inferred */

/*
 * Cursor image address: bits 26:0 are the offset from the display base address
 * and bit 31 is a lock bit (Linux r100d.h; Linux sets it in this register while
 * it stops the display and in the cursor position and hot-spot registers). No
 * source states the alignment of the offset or what bits 30:27 do.
 */
/* cur_offset: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_CUR_OFFSET */
#define R300_CRTC_CUR_OFFSET_OFFSET                  0x260u /* inferred */
#define R300_CRTC_CUR_OFFSET_CUR_LOCK_SHIFT          31 /* inferred */
#define R300_CRTC_CUR_OFFSET_CUR_LOCK_MASK           0x1u
#define R300_CRTC_CUR_OFFSET_CUR_LOCK_INPLACE (R300_CRTC_CUR_OFFSET_CUR_LOCK_MASK << R300_CRTC_CUR_OFFSET_CUR_LOCK_SHIFT)
#define R300_CRTC_CUR_OFFSET_CUR_OFFSET_SHIFT        0 /* inferred */
#define R300_CRTC_CUR_OFFSET_CUR_OFFSET_MASK         0x7ffffffu
#define R300_CRTC_CUR_OFFSET_CUR_OFFSET_INPLACE (R300_CRTC_CUR_OFFSET_CUR_OFFSET_MASK << R300_CRTC_CUR_OFFSET_CUR_OFFSET_SHIFT)

/* cur_horz_vert_posn: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CUR_HORZ_VERT_POSN */
#define R300_CRTC_CUR_HORZ_VERT_POSN_OFFSET          0x264u /* inferred */

/* cur_horz_vert_off: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CUR_HORZ_VERT_OFF */
#define R300_CRTC_CUR_HORZ_VERT_OFF_OFFSET           0x268u /* inferred */

/* cur_clr0: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_CUR_CLR0 */
#define R300_CRTC_CUR_CLR0_OFFSET                    0x26cu /* inferred */

/* cur_clr1: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_CUR_CLR1 */
#define R300_CRTC_CUR_CLR1_OFFSET                    0x270u /* inferred */

/*
 * Linux writes it at every mode set of the first head, 0 unless it centres a
 * smaller mode in the panel. No shipped IRIX code reaches it by a constant
 * offset.
 */
/* fp_horz_vert_active: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_FP_HORZ_VERT_ACTIVE */
#define R300_CRTC_FP_HORZ_VERT_ACTIVE_OFFSET         0x278u /* inferred */

/*
 * Linux reads bit 8 (FP_DETECT_SENSE) as the DVI hot-plug level and sets
 * interrupt polarity with bit 9. On an R350 the level does not decide
 * connection.
 */
/* fp_gen_cntl: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_FP_GEN_CNTL */
#define R300_CRTC_FP_GEN_CNTL_OFFSET                 0x284u /* inferred */

/* fp_horz_stretch: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_FP_HORZ_STRETCH */
#define R300_CRTC_FP_HORZ_STRETCH_OFFSET             0x28cu /* inferred */

/* fp_vert_stretch: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_FP_VERT_STRETCH */
#define R300_CRTC_FP_VERT_STRETCH_OFFSET             0x290u /* inferred */

/* fp_h_sync_strt_wid: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_FP_H_SYNC_STRT_WID */
#define R300_CRTC_FP_H_SYNC_STRT_WID_OFFSET          0x2c4u /* inferred */

/* fp_v_sync_strt_wid: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_FP_V_SYNC_STRT_WID */
#define R300_CRTC_FP_V_SYNC_STRT_WID_OFFSET          0x2c8u /* inferred */

/* crtc2_h_total_disp: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CRTC2_H_TOTAL_DISP */
#define R300_CRTC_CRTC2_H_TOTAL_DISP_OFFSET          0x300u /* inferred */

/* crtc2_h_sync_strt_wid: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CRTC2_H_SYNC_STRT_WID */
#define R300_CRTC_CRTC2_H_SYNC_STRT_WID_OFFSET       0x304u /* inferred */

/* crtc2_v_total_disp: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CRTC2_V_TOTAL_DISP */
#define R300_CRTC_CRTC2_V_TOTAL_DISP_OFFSET          0x308u /* inferred */

/* crtc2_v_sync_strt_wid: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CRTC2_V_SYNC_STRT_WID */
#define R300_CRTC_CRTC2_V_SYNC_STRT_WID_OFFSET       0x30cu /* inferred */

/* crtc2_vline_crnt_vline: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CRTC2_VLINE_CRNT_VLINE */
#define R300_CRTC_CRTC2_VLINE_CRNT_VLINE_OFFSET      0x310u /* inferred */

/* crtc2_crnt_frame: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CRTC2_CRNT_FRAME */
#define R300_CRTC_CRTC2_CRNT_FRAME_OFFSET            0x314u /* inferred */

/* crtc2_gui_trig_vline: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CRTC2_GUI_TRIG_VLINE */
#define R300_CRTC_CRTC2_GUI_TRIG_VLINE_OFFSET        0x318u /* inferred */

/* crtc2_offset: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_CRTC2_OFFSET */
#define R300_CRTC_CRTC2_OFFSET_OFFSET                0x324u /* inferred */

/* crtc2_offset_cntl: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CRTC2_OFFSET_CNTL */
#define R300_CRTC_CRTC2_OFFSET_CNTL_OFFSET           0x328u /* inferred */

/* crtc2_pitch: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_CRTC2_PITCH */
#define R300_CRTC_CRTC2_PITCH_OFFSET                 0x32cu /* inferred */

/*
 * The second head's twin of DISPLAY_BASE_ADDR (display unit): Linux writes the
 * start of video memory to both while it restarts the memory controller. The
 * IRIX X module stores the frame buffer's card address to it in its engine
 * start-up, and software counts CRTC2_OFFSET from it.
 */
/* crtc2_display_base_addr: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/r100d.h, R_00033C_CRTC2_DISPLAY_BASE_ADDR */
#define R300_CRTC_CRTC2_DISPLAY_BASE_ADDR_OFFSET     0x33cu /* inferred */

/*
 * The second head's counterpart of CUR_OFFSET, with the same layout.
 */
/* cur2_offset: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_CUR2_OFFSET */
#define R300_CRTC_CUR2_OFFSET_OFFSET                 0x360u /* inferred */
#define R300_CRTC_CUR2_OFFSET_CUR2_LOCK_SHIFT        31 /* inferred */
#define R300_CRTC_CUR2_OFFSET_CUR2_LOCK_MASK         0x1u
#define R300_CRTC_CUR2_OFFSET_CUR2_LOCK_INPLACE (R300_CRTC_CUR2_OFFSET_CUR2_LOCK_MASK << R300_CRTC_CUR2_OFFSET_CUR2_LOCK_SHIFT)
#define R300_CRTC_CUR2_OFFSET_CUR2_OFFSET_SHIFT      0 /* inferred */
#define R300_CRTC_CUR2_OFFSET_CUR2_OFFSET_MASK       0x7ffffffu
#define R300_CRTC_CUR2_OFFSET_CUR2_OFFSET_INPLACE (R300_CRTC_CUR2_OFFSET_CUR2_OFFSET_MASK << R300_CRTC_CUR2_OFFSET_CUR2_OFFSET_SHIFT)

/* cur2_horz_vert_posn: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CUR2_HORZ_VERT_POSN */
#define R300_CRTC_CUR2_HORZ_VERT_POSN_OFFSET         0x364u /* inferred */

/* cur2_horz_vert_off: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_CUR2_HORZ_VERT_OFF */
#define R300_CRTC_CUR2_HORZ_VERT_OFF_OFFSET          0x368u /* inferred */

/* cur2_clr0: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_CUR2_CLR0 */
#define R300_CRTC_CUR2_CLR0_OFFSET                   0x36cu /* inferred */

/* cur2_clr1: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_CUR2_CLR1 */
#define R300_CRTC_CUR2_CLR1_OFFSET                   0x370u /* inferred */

/* crtc2_status: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_CRTC2_STATUS */
#define R300_CRTC_CRTC2_STATUS_OFFSET                0x3fcu /* inferred */

/* disp_misc_cntl: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_DISP_MISC_CNTL */
#define R300_CRTC_DISP_MISC_CNTL_OFFSET              0xd00u /* inferred */

/* dac_macro_cntl: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_DAC_MACRO_CNTL */
#define R300_CRTC_DAC_MACRO_CNTL_OFFSET              0xd04u /* inferred */

/* disp_pwr_man: rw32, reset unknown; Linux drivers/gpu/drm/radeon/radeon_reg.h,
 * RADEON_DISP_PWR_MAN */
#define R300_CRTC_DISP_PWR_MAN_OFFSET                0xd08u /* inferred */

/* disp_output_cntl: rw32, reset unknown; Linux
 * drivers/gpu/drm/radeon/radeon_reg.h, RADEON_DISP_OUTPUT_CNTL */
#define R300_CRTC_DISP_OUTPUT_CNTL_OFFSET            0xd64u /* inferred */

#endif /* R300_CRTC_GEN_H */
