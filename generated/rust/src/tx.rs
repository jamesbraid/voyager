// @generated from devices/tx/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 d97ee7197234a59095e5c2d30aa8a79535ae7bea6ded9669c05560cdb99bceba
// texture unit registers of the R300 and R350 3D engine
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// (established)
pub mod invaltags {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4100;
}
/// (established)
pub mod enable {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4104;
    pub mod tex_15_enable { // bits 15:15, established
        pub const SHIFT: u32 = 15;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_14_enable { // bits 14:14, established
        pub const SHIFT: u32 = 14;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_13_enable { // bits 13:13, established
        pub const SHIFT: u32 = 13;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_12_enable { // bits 12:12, established
        pub const SHIFT: u32 = 12;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_11_enable { // bits 11:11, established
        pub const SHIFT: u32 = 11;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_10_enable { // bits 10:10, established
        pub const SHIFT: u32 = 10;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_9_enable { // bits 9:9, established
        pub const SHIFT: u32 = 9;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_8_enable { // bits 8:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_7_enable { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_6_enable { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_5_enable { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_4_enable { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_3_enable { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_2_enable { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_1_enable { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_0_enable { // bits 0:0, established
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
/// The R3xx guide has no entry. A shipped diagnostic tool writes this offset with four 5-bit performance counter event selects; the tx page lists the eve (inferred)
pub mod tx_perf {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4108;
    pub mod perf3_sel { // bits 19:15, inferred
        pub const SHIFT: u32 = 15;
        pub const MASK: u32 = 0x1f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod perf2_sel { // bits 14:10, inferred
        pub const SHIFT: u32 = 10;
        pub const MASK: u32 = 0x1f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod perf1_sel { // bits 9:5, inferred
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod perf0_sel { // bits 4:0, inferred
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x1f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// (established)
pub mod filter0 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4400;
    pub const COUNT: u32 = 16;
    pub const STRIDE: u64 = 4;
    pub mod id { // bits 31:28, established
        pub const SHIFT: u32 = 28;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod max_mip_level { // bits 20:17, established
        pub const SHIFT: u32 = 17;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod vol_filter { // bits 16:15, established
        pub const SHIFT: u32 = 15;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod mip_filter { // bits 14:13, established
        pub const SHIFT: u32 = 13;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod min_filter { // bits 12:11, established
        pub const SHIFT: u32 = 11;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod mag_filter { // bits 10:9, established
        pub const SHIFT: u32 = 9;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod clamp_r { // bits 8:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod clamp_t { // bits 5:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod clamp_s { // bits 2:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// (established)
pub mod filter1 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4440;
    pub const COUNT: u32 = 16;
    pub const STRIDE: u64 = 4;
    pub mod mc_coord_truncate { // bits 14:14, established
        pub const SHIFT: u32 = 14;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod lod_bias { // bits 12:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x3ff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod mc_round { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod chroma_key_mode { // bits 1:0, established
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
/// (established)
pub mod format0 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4480;
    pub const COUNT: u32 = 16;
    pub const STRIDE: u64 = 4;
    pub mod txpitch_en { // bits 31:31, established
        pub const SHIFT: u32 = 31;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod projected { // bits 30:30, established
        pub const SHIFT: u32 = 30;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod num_levels { // bits 29:26, established
        pub const SHIFT: u32 = 26;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod txdepth { // bits 25:22, established
        pub const SHIFT: u32 = 22;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod txheight { // bits 21:11, established
        pub const SHIFT: u32 = 11;
        pub const MASK: u32 = 0x7ff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod txwidth { // bits 10:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x7ff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// The R3xx guide lists format values 15 to 17 as reserved; Linux and Mesa use them for DXT1, DXT3 and DXT5 (inferred). Value 31 is the two-channel ATI2N (established)
pub mod format1 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x44c0;
    pub const COUNT: u32 = 16;
    pub const STRIDE: u64 = 4;
    pub mod cache { // bits 31:27, established
        pub const SHIFT: u32 = 27;
        pub const MASK: u32 = 0x1f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tex_coord_type { // bits 26:25, established
        pub const SHIFT: u32 = 25;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod swap_yuv { // bits 24:24, established
        pub const SHIFT: u32 = 24;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod yuv_to_rgb { // bits 23:22, established
        pub const SHIFT: u32 = 22;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod gamma { // bits 21:21, established
        pub const SHIFT: u32 = 21;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod sel_blue { // bits 20:18, established
        pub const SHIFT: u32 = 18;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const COMP0: u32 = 0; // established
        pub const COMP1: u32 = 1; // established
        pub const COMP2: u32 = 2; // established
        pub const COMP3: u32 = 3; // established
        pub const ZERO: u32 = 4; // established
        pub const ONE: u32 = 5; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Comp0,
            Comp1,
            Comp2,
            Comp3,
            Zero,
            One,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Comp0,
                    1 => Self::Comp1,
                    2 => Self::Comp2,
                    3 => Self::Comp3,
                    4 => Self::Zero,
                    5 => Self::One,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Comp0 => 0,
                    Self::Comp1 => 1,
                    Self::Comp2 => 2,
                    Self::Comp3 => 3,
                    Self::Zero => 4,
                    Self::One => 5,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod sel_green { // bits 17:15, established
        pub const SHIFT: u32 = 15;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const COMP0: u32 = 0; // established
        pub const COMP1: u32 = 1; // established
        pub const COMP2: u32 = 2; // established
        pub const COMP3: u32 = 3; // established
        pub const ZERO: u32 = 4; // established
        pub const ONE: u32 = 5; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Comp0,
            Comp1,
            Comp2,
            Comp3,
            Zero,
            One,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Comp0,
                    1 => Self::Comp1,
                    2 => Self::Comp2,
                    3 => Self::Comp3,
                    4 => Self::Zero,
                    5 => Self::One,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Comp0 => 0,
                    Self::Comp1 => 1,
                    Self::Comp2 => 2,
                    Self::Comp3 => 3,
                    Self::Zero => 4,
                    Self::One => 5,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod sel_red { // bits 14:12, established
        pub const SHIFT: u32 = 12;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const COMP0: u32 = 0; // established
        pub const COMP1: u32 = 1; // established
        pub const COMP2: u32 = 2; // established
        pub const COMP3: u32 = 3; // established
        pub const ZERO: u32 = 4; // established
        pub const ONE: u32 = 5; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Comp0,
            Comp1,
            Comp2,
            Comp3,
            Zero,
            One,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Comp0,
                    1 => Self::Comp1,
                    2 => Self::Comp2,
                    3 => Self::Comp3,
                    4 => Self::Zero,
                    5 => Self::One,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Comp0 => 0,
                    Self::Comp1 => 1,
                    Self::Comp2 => 2,
                    Self::Comp3 => 3,
                    Self::Zero => 4,
                    Self::One => 5,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod sel_alpha { // bits 11:9, established
        pub const SHIFT: u32 = 9;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const COMP0: u32 = 0; // established
        pub const COMP1: u32 = 1; // established
        pub const COMP2: u32 = 2; // established
        pub const COMP3: u32 = 3; // established
        pub const ZERO: u32 = 4; // established
        pub const ONE: u32 = 5; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Comp0,
            Comp1,
            Comp2,
            Comp3,
            Zero,
            One,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Comp0,
                    1 => Self::Comp1,
                    2 => Self::Comp2,
                    3 => Self::Comp3,
                    4 => Self::Zero,
                    5 => Self::One,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Comp0 => 0,
                    Self::Comp1 => 1,
                    Self::Comp2 => 2,
                    Self::Comp3 => 3,
                    Self::Zero => 4,
                    Self::One => 5,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod signed_comp3 { // bits 8:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod signed_comp2 { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod signed_comp1 { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod signed_comp0 { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod txformat { // bits 4:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x1f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const FMT_8: u32 = 0; // established
        pub const FMT_16: u32 = 1; // established
        pub const FMT_4_4: u32 = 2; // established
        pub const FMT_8_8: u32 = 3; // established
        pub const FMT_16_16: u32 = 4; // established
        pub const FMT_3_3_2: u32 = 5; // established
        pub const FMT_5_6_5: u32 = 6; // established
        pub const FMT_6_5_5: u32 = 7; // established
        pub const FMT_11_11_10: u32 = 8; // established
        pub const FMT_10_11_11: u32 = 9; // established
        pub const FMT_4_4_4_4: u32 = 10; // established
        pub const FMT_1_5_5_5: u32 = 11; // established
        pub const FMT_8_8_8_8: u32 = 12; // established
        pub const FMT_2_10_10_10: u32 = 13; // established
        pub const FMT_16_16_16_16: u32 = 14; // established
        pub const DXT1: u32 = 15; // inferred
        pub const DXT3: u32 = 16; // inferred
        pub const DXT5: u32 = 17; // inferred
        pub const FMT_Y8: u32 = 18; // established
        pub const FMT_AVYU444: u32 = 19; // established
        pub const FMT_VYUY422: u32 = 20; // established
        pub const FMT_YVYU422: u32 = 21; // established
        pub const FMT_16_MPEG: u32 = 22; // established
        pub const FMT_16_16_MPEG: u32 = 23; // established
        pub const FMT_16F: u32 = 24; // established
        pub const FMT_16F_16F: u32 = 25; // established
        pub const FMT_16F_16F_16F_16F: u32 = 26; // established
        pub const FMT_32F: u32 = 27; // established
        pub const FMT_32F_32F: u32 = 28; // established
        pub const FMT_32F_32F_32F_32F: u32 = 29; // established
        pub const FMT_W24_FP: u32 = 30; // established
        pub const ATI2N: u32 = 31; // inferred
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Fmt8,
            Fmt16,
            Fmt44,
            Fmt88,
            Fmt1616,
            Fmt332,
            Fmt565,
            Fmt655,
            Fmt111110,
            Fmt101111,
            Fmt4444,
            Fmt1555,
            Fmt8888,
            Fmt2101010,
            Fmt16161616,
            Dxt1,
            Dxt3,
            Dxt5,
            FmtY8,
            FmtAvyu444,
            FmtVyuy422,
            FmtYvyu422,
            Fmt16Mpeg,
            Fmt1616Mpeg,
            Fmt16f,
            Fmt16f16f,
            Fmt16f16f16f16f,
            Fmt32f,
            Fmt32f32f,
            Fmt32f32f32f32f,
            FmtW24Fp,
            Ati2n,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Fmt8,
                    1 => Self::Fmt16,
                    2 => Self::Fmt44,
                    3 => Self::Fmt88,
                    4 => Self::Fmt1616,
                    5 => Self::Fmt332,
                    6 => Self::Fmt565,
                    7 => Self::Fmt655,
                    8 => Self::Fmt111110,
                    9 => Self::Fmt101111,
                    10 => Self::Fmt4444,
                    11 => Self::Fmt1555,
                    12 => Self::Fmt8888,
                    13 => Self::Fmt2101010,
                    14 => Self::Fmt16161616,
                    15 => Self::Dxt1,
                    16 => Self::Dxt3,
                    17 => Self::Dxt5,
                    18 => Self::FmtY8,
                    19 => Self::FmtAvyu444,
                    20 => Self::FmtVyuy422,
                    21 => Self::FmtYvyu422,
                    22 => Self::Fmt16Mpeg,
                    23 => Self::Fmt1616Mpeg,
                    24 => Self::Fmt16f,
                    25 => Self::Fmt16f16f,
                    26 => Self::Fmt16f16f16f16f,
                    27 => Self::Fmt32f,
                    28 => Self::Fmt32f32f,
                    29 => Self::Fmt32f32f32f32f,
                    30 => Self::FmtW24Fp,
                    31 => Self::Ati2n,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Fmt8 => 0,
                    Self::Fmt16 => 1,
                    Self::Fmt44 => 2,
                    Self::Fmt88 => 3,
                    Self::Fmt1616 => 4,
                    Self::Fmt332 => 5,
                    Self::Fmt565 => 6,
                    Self::Fmt655 => 7,
                    Self::Fmt111110 => 8,
                    Self::Fmt101111 => 9,
                    Self::Fmt4444 => 10,
                    Self::Fmt1555 => 11,
                    Self::Fmt8888 => 12,
                    Self::Fmt2101010 => 13,
                    Self::Fmt16161616 => 14,
                    Self::Dxt1 => 15,
                    Self::Dxt3 => 16,
                    Self::Dxt5 => 17,
                    Self::FmtY8 => 18,
                    Self::FmtAvyu444 => 19,
                    Self::FmtVyuy422 => 20,
                    Self::FmtYvyu422 => 21,
                    Self::Fmt16Mpeg => 22,
                    Self::Fmt1616Mpeg => 23,
                    Self::Fmt16f => 24,
                    Self::Fmt16f16f => 25,
                    Self::Fmt16f16f16f16f => 26,
                    Self::Fmt32f => 27,
                    Self::Fmt32f32f => 28,
                    Self::Fmt32f32f32f32f => 29,
                    Self::FmtW24Fp => 30,
                    Self::Ati2n => 31,
                    Self::Other(v) => v,
                }
            }
        }
    }
}
/// Bits 14 to 17 are in the R5xx guide (p. 227) and not in the R3xx guide; the R300, R350 and R420 define only the pitch. (established)
pub mod format2 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4500;
    pub const COUNT: u32 = 16;
    pub const STRIDE: u64 = 4;
    pub mod pow2fix2flt { // bits 17:17, inferred
        pub const SHIFT: u32 = 17;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod txheight_11 { // bits 16:16, inferred
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod txwidth_11 { // bits 15:15, inferred
        pub const SHIFT: u32 = 15;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod txformat_msb { // bits 14:14, inferred
        pub const SHIFT: u32 = 14;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod txpitch { // bits 13:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x3fff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// (established)
pub mod offset {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4540;
    pub const COUNT: u32 = 16;
    pub const STRIDE: u64 = 4;
    pub mod txoffset { // bits 31:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x7ffffff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod micro_tile { // bits 4:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const LINEAR: u32 = 0; // established
        pub const TILED: u32 = 1; // established
        pub const TILED_SQUARE: u32 = 2; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Linear,
            Tiled,
            TiledSquare,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Linear,
                    1 => Self::Tiled,
                    2 => Self::TiledSquare,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Linear => 0,
                    Self::Tiled => 1,
                    Self::TiledSquare => 2,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod macro_tile { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const LINEAR: u32 = 0; // established
        pub const TILED: u32 = 1; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Linear,
            Tiled,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Linear,
                    1 => Self::Tiled,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Linear => 0,
                    Self::Tiled => 1,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod endian_swap { // bits 1:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const NO_SWAP: u32 = 0; // established
        pub const SWAP_16: u32 = 1; // established
        pub const SWAP_32: u32 = 2; // established
        pub const HALF_DWORD_SWAP: u32 = 3; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            NoSwap,
            Swap16,
            Swap32,
            HalfDwordSwap,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::NoSwap,
                    1 => Self::Swap16,
                    2 => Self::Swap32,
                    3 => Self::HalfDwordSwap,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::NoSwap => 0,
                    Self::Swap16 => 1,
                    Self::Swap32 => 2,
                    Self::HalfDwordSwap => 3,
                    Self::Other(v) => v,
                }
            }
        }
    }
}
/// (established)
#[allow(clippy::module_inception)]
pub mod chroma_key {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4580;
    pub const COUNT: u32 = 16;
    pub const STRIDE: u64 = 4;
    pub mod chroma_key { // bits 31:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xffffffff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// (established)
#[allow(clippy::module_inception)]
pub mod border_color {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x45c0;
    pub const COUNT: u32 = 16;
    pub const STRIDE: u64 = 4;
    pub mod border_color { // bits 31:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xffffffff;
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
    fn offset_c() {
        assert_eq!(offset::txoffset::get(0xc), 0);
        assert_eq!(offset::macro_tile::get(0xc), 1);
        assert_eq!(offset::micro_tile::get(0xc), 1);
        assert_eq!(offset::endian_swap::get(0xc), 0);
    }
}
