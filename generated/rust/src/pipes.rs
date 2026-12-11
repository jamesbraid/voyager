// @generated from devices/pipes/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 b505ab8c19c2f9569f10c9f98fa965430cae0b97eaf31eb89dfa4409a0263cb7
// per-pipe select and Z-buffer registers of the R3xx-class FireGL boards
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// Destination pipe configuration. Linux sets the auto-configure bit with a read-modify-write after it programs GB_TILE_CONFIG on the R300, R350 and R420 (inferred)
pub mod dst_pipe_config {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x170c;
    pub mod pipe_auto_config { // bits 31:31, inferred
        pub const SHIFT: u32 = 31;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Z plane equation size. Chips from the RV350 on support 8x8 plane compression; with compression off the mode must stay 4x4 so the setup unit and the Z  (established)
pub mod gb_z_peq_config {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4028;
    pub mod z_peq_size { // bits 0:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Pipe mapping and pipe count of the R420 and later. The guide is the R5xx generation's; Linux reads bits 13:12 plus one as the pipe count on the R420 a (inferred)
pub mod gb_pipe_select {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x402c;
    pub mod config_pipes { // bits 18:18, inferred
        pub const SHIFT: u32 = 18;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod bad_pipes { // bits 17:14, inferred
        pub const SHIFT: u32 = 14;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod max_pipe { // bits 13:12, inferred
        pub const SHIFT: u32 = 12;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pipe_mask { // bits 11:8, inferred
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pipe3_id { // bits 7:6, inferred
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pipe2_id { // bits 5:4, inferred
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pipe1_id { // bits 3:2, inferred
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pipe0_id { // bits 1:0, inferred
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Selects the pixel pipes that receive register writes. On the R300 and R350 bit 0 is pipe 0 and bit 3 is pipe 1 (AMD R3xx p. 45; Mesa selects pipe 1 wi (established)
pub mod su_reg_dest {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x42c8;
    pub mod pipe1 { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pipe2_r4xx { // bits 2:2, inferred
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pipe1_r4xx { // bits 1:1, inferred
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pipe0 { // bits 0:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Z buffer bandwidth control. Hierarchical Z, compressed Z and the fast fill are switched on and off here; the Linux command checker refuses a stream th (established)
pub mod zb_bw_cntl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f1c;
    pub mod force_compressed_stencil_value { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod zb_cb_clear { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wr_comp_enable { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rd_comp_enable { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod fast_fill { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod hiz_min { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod hiz_enable { // bits 0:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Base of the hierarchical Z RAM in each pipe, in dwords. The Z RAM address of pixel (x, y) is the base in bits 16:3, plus the Y block index times the p (established)
pub mod zb_hiz_offset {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f44;
    pub mod hiz_offset { // bits 16:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x7fff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Dword index for writes to the Z RAM data port. Each write to the data port advances it by two dwords, because the data goes to both pipes. (established)
pub mod zb_hiz_wrindex {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f48;
    pub mod index { // bits 16:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x7fff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Z RAM data port. One write carries four 8-bit values for a 2x2 group of 4x4 blocks; the byte for block (X, Y) sits at bit 16 times X bit 2 plus 8 time (established)
pub mod zb_hiz_dword {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f4c;
}
/// Dword index for reads of the Z RAM data port. Each read advances it by two dwords. (established)
pub mod zb_hiz_rdindex {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f50;
    pub mod index { // bits 16:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x7fff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Row pitch of the hierarchical Z RAM, used with the base to address a block. (established)
pub mod zb_hiz_pitch {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f54;
    pub mod pitch { // bits 13:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x3ff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Count of samples that passed the Z test since this register was last written. A write sets the count to the value written. Each pipe keeps its own cou (established)
pub mod zb_zpass_data {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f58;
}
/// Writing a dword address makes each selected pipe write its occlusion count to memory at that address. A write that reaches both pipes makes both write (established)
pub mod zb_zpass_addr {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f5c;
    pub mod address { // bits 31:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x3fffffff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn gb_pipe_select_3fe4() {
        assert_eq!(gb_pipe_select::pipe0_id::get(0x3fe4), 0);
        assert_eq!(gb_pipe_select::pipe1_id::get(0x3fe4), 1);
        assert_eq!(gb_pipe_select::pipe2_id::get(0x3fe4), 2);
        assert_eq!(gb_pipe_select::pipe3_id::get(0x3fe4), 3);
        assert_eq!(gb_pipe_select::pipe_mask::get(0x3fe4), 15);
        assert_eq!(gb_pipe_select::max_pipe::get(0x3fe4), 3);
        assert_eq!(gb_pipe_select::bad_pipes::get(0x3fe4), 0);
    }

    #[test]
    fn zb_bw_cntl_20() {
        assert_eq!(zb_bw_cntl::zb_cb_clear::get(0x20), 1);
        assert_eq!(zb_bw_cntl::hiz_enable::get(0x20), 0);
        assert_eq!(zb_bw_cntl::fast_fill::get(0x20), 0);
        assert_eq!(zb_bw_cntl::rd_comp_enable::get(0x20), 0);
        assert_eq!(zb_bw_cntl::wr_comp_enable::get(0x20), 0);
    }
}
