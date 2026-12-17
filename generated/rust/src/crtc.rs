// @generated from devices/crtc/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 4dc77da664482437dfc5e3e1e30f6accd6cec3081227a83d4a42dc8f3b07c18e
// second CRTC, cursor, palette and DAC registers of the R3xx-class FireGL boards
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// (inferred)
pub mod palette_index {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xb0;
}
/// (inferred)
pub mod palette_data {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xb4;
}
/// (inferred)
pub mod palette_30_data {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xb8;
}
/// (inferred)
pub mod crtc_vline_crnt_vline {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x210;
}
/// (inferred)
pub mod crtc_crnt_frame {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x214;
}
/// (inferred)
pub mod crtc_gui_trig_vline {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x218;
}
/// (inferred)
pub mod crtc_offset_right {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x220;
}
/// (inferred)
pub mod crtc_offset {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x224;
}
/// (inferred)
pub mod crtc_pitch {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x22c;
}
/// Cursor image address: bits 26:0 are the offset from the display base address and bit 31 is a lock bit (Linux r100d.h; Linux sets it in this register w (inferred)
#[allow(clippy::module_inception)]
pub mod cur_offset {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x260;
    pub mod cur_lock { // bits 31:31, inferred
        pub const SHIFT: u32 = 31;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod cur_offset { // bits 26:0, inferred
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x7ffffff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// (inferred)
pub mod cur_horz_vert_posn {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x264;
}
/// (inferred)
pub mod cur_horz_vert_off {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x268;
}
/// (inferred)
pub mod cur_clr0 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x26c;
}
/// (inferred)
pub mod cur_clr1 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x270;
}
/// Linux writes it at every mode set of the first head, 0 unless it centres a smaller mode in the panel. No shipped IRIX code reaches it by a constant of (inferred)
pub mod fp_horz_vert_active {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x278;
}
/// Linux reads bit 8 (FP_DETECT_SENSE) as the DVI hot-plug level and sets interrupt polarity with bit 9. On an R350 the level does not decide connection. (inferred)
pub mod fp_gen_cntl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x284;
}
/// (inferred)
pub mod fp_horz_stretch {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x28c;
}
/// (inferred)
pub mod fp_vert_stretch {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x290;
}
/// (inferred)
pub mod fp_h_sync_strt_wid {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x2c4;
}
/// (inferred)
pub mod fp_v_sync_strt_wid {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x2c8;
}
/// (inferred)
pub mod crtc2_h_total_disp {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x300;
}
/// (inferred)
pub mod crtc2_h_sync_strt_wid {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x304;
}
/// (inferred)
pub mod crtc2_v_total_disp {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x308;
}
/// (inferred)
pub mod crtc2_v_sync_strt_wid {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x30c;
}
/// (inferred)
pub mod crtc2_vline_crnt_vline {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x310;
}
/// (inferred)
pub mod crtc2_crnt_frame {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x314;
}
/// (inferred)
pub mod crtc2_gui_trig_vline {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x318;
}
/// (inferred)
pub mod crtc2_offset {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x324;
}
/// (inferred)
pub mod crtc2_offset_cntl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x328;
}
/// (inferred)
pub mod crtc2_pitch {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x32c;
}
/// The second head's twin of DISPLAY_BASE_ADDR (display unit): Linux writes the start of video memory to both while it restarts the memory controller. IR (inferred)
pub mod crtc2_display_base_addr {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x33c;
}
/// The second head's counterpart of CUR_OFFSET, with the same layout. (inferred)
#[allow(clippy::module_inception)]
pub mod cur2_offset {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x360;
    pub mod cur2_lock { // bits 31:31, inferred
        pub const SHIFT: u32 = 31;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod cur2_offset { // bits 26:0, inferred
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x7ffffff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// (inferred)
pub mod cur2_horz_vert_posn {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x364;
}
/// (inferred)
pub mod cur2_horz_vert_off {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x368;
}
/// (inferred)
pub mod cur2_clr0 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x36c;
}
/// (inferred)
pub mod cur2_clr1 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x370;
}
/// (inferred)
pub mod crtc2_status {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x3fc;
}
/// (inferred)
pub mod disp_misc_cntl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xd00;
}
/// (inferred)
pub mod dac_macro_cntl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xd04;
}
/// (inferred)
pub mod disp_pwr_man {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xd08;
}
/// (inferred)
pub mod disp_output_cntl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xd64;
}
