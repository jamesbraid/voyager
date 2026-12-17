// @generated from devices/rb3d/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 b5cdba773054e9362c60e9b0141eb7ba26e2f0e5129d22c4892fd4b020bd8590
// colour buffer registers of the R300 and R350 3D engine
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// (established)
pub mod cctl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e00;
    pub mod reserved { // bits 10:10, established
        pub const SHIFT: u32 = 10;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod aa_compression_enable { // bits 9:9, established
        pub const SHIFT: u32 = 9;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod clrcmp_flipe_enable { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod num_multiwrites { // bits 6:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// AMD gives defaults per field: read_enable 1, alpha_blend_enable, separate_alpha_enable and discard_src_pixels 0, and none for comb_fcn, srcblend and d (established)
pub mod blendcntl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e04;
    pub mod destblend { // bits 29:24, established
        pub const SHIFT: u32 = 24;
        pub const MASK: u32 = 0x3f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod srcblend { // bits 21:16, established
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0x3f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod comb_fcn { // bits 14:12, established
        pub const SHIFT: u32 = 12;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const ADD_CLAMP: u32 = 0; // established
        pub const ADD: u32 = 1; // established
        pub const SUB_DST_FROM_SRC_CLAMP: u32 = 2; // established
        pub const SUB_DST_FROM_SRC: u32 = 3; // established
        pub const MIN: u32 = 4; // established
        pub const MAX: u32 = 5; // established
        pub const SUB_SRC_FROM_DST_CLAMP: u32 = 6; // established
        pub const SUB_SRC_FROM_DST: u32 = 7; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            AddClamp,
            Add,
            SubDstFromSrcClamp,
            SubDstFromSrc,
            Min,
            Max,
            SubSrcFromDstClamp,
            SubSrcFromDst,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::AddClamp,
                    1 => Self::Add,
                    2 => Self::SubDstFromSrcClamp,
                    3 => Self::SubDstFromSrc,
                    4 => Self::Min,
                    5 => Self::Max,
                    6 => Self::SubSrcFromDstClamp,
                    7 => Self::SubSrcFromDst,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::AddClamp => 0,
                    Self::Add => 1,
                    Self::SubDstFromSrcClamp => 2,
                    Self::SubDstFromSrc => 3,
                    Self::Min => 4,
                    Self::Max => 5,
                    Self::SubSrcFromDstClamp => 6,
                    Self::SubSrcFromDst => 7,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod discard_src_pixels { // bits 5:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const OFF: u32 = 0; // established
        pub const ALPHA_ZERO: u32 = 1; // established
        pub const COLOR_ZERO: u32 = 2; // established
        pub const ALPHA_COLOR_ZERO: u32 = 3; // established
        pub const ALPHA_ONE: u32 = 4; // established
        pub const COLOR_ONE: u32 = 5; // established
        pub const ALPHA_COLOR_ONE: u32 = 6; // established
        pub const RESERVED: u32 = 7; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Off,
            AlphaZero,
            ColorZero,
            AlphaColorZero,
            AlphaOne,
            ColorOne,
            AlphaColorOne,
            Reserved,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Off,
                    1 => Self::AlphaZero,
                    2 => Self::ColorZero,
                    3 => Self::AlphaColorZero,
                    4 => Self::AlphaOne,
                    5 => Self::ColorOne,
                    6 => Self::AlphaColorOne,
                    7 => Self::Reserved,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Off => 0,
                    Self::AlphaZero => 1,
                    Self::ColorZero => 2,
                    Self::AlphaColorZero => 3,
                    Self::AlphaOne => 4,
                    Self::ColorOne => 5,
                    Self::AlphaColorOne => 6,
                    Self::Reserved => 7,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod read_enable { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod separate_alpha_enable { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod alpha_blend_enable { // bits 0:0, established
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
/// (established)
pub mod ablendcntl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e08;
    pub mod destblend { // bits 29:24, established
        pub const SHIFT: u32 = 24;
        pub const MASK: u32 = 0x3f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod srcblend { // bits 21:16, established
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0x3f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod comb_fcn { // bits 14:12, established
        pub const SHIFT: u32 = 12;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const ADD_CLAMP: u32 = 0; // established
        pub const ADD: u32 = 1; // established
        pub const SUB_DST_FROM_SRC_CLAMP: u32 = 2; // established
        pub const SUB_DST_FROM_SRC: u32 = 3; // established
        pub const MIN: u32 = 4; // established
        pub const MAX: u32 = 5; // established
        pub const SUB_SRC_FROM_DST_CLAMP: u32 = 6; // established
        pub const SUB_SRC_FROM_DST: u32 = 7; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            AddClamp,
            Add,
            SubDstFromSrcClamp,
            SubDstFromSrc,
            Min,
            Max,
            SubSrcFromDstClamp,
            SubSrcFromDst,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::AddClamp,
                    1 => Self::Add,
                    2 => Self::SubDstFromSrcClamp,
                    3 => Self::SubDstFromSrc,
                    4 => Self::Min,
                    5 => Self::Max,
                    6 => Self::SubSrcFromDstClamp,
                    7 => Self::SubSrcFromDst,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::AddClamp => 0,
                    Self::Add => 1,
                    Self::SubDstFromSrcClamp => 2,
                    Self::SubDstFromSrc => 3,
                    Self::Min => 4,
                    Self::Max => 5,
                    Self::SubSrcFromDstClamp => 6,
                    Self::SubSrcFromDst => 7,
                    Self::Other(v) => v,
                }
            }
        }
    }
}
/// The guide names the bits blue, green, red and alpha. Mesa's own comment says the swizzle of the mask was found by trial and error: for a stored lane o (established)
pub mod color_channel_mask {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e0c;
    pub mod alpha_mask { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod red_mask { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod green_mask { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod blue_mask { // bits 0:0, established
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
/// (established)
pub mod constant_color {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e10;
    pub mod alpha { // bits 31:24, established
        pub const SHIFT: u32 = 24;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod red { // bits 23:16, established
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod green { // bits 15:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod blue { // bits 7:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// (established)
pub mod color_clear_value {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e14;
}
/// (established)
pub mod ropcntl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e18;
    pub mod rop { // bits 11:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rop_enable { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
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
pub mod clrcmp_flipe {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e1c;
    pub mod clrcmp_flipe { // bits 31:0, established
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
pub mod clrcmp_clr {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e20;
    pub mod clrcmp_clr { // bits 31:0, established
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
pub mod clrcmp_msk {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e24;
    pub mod clrcmp_msk { // bits 31:0, established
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
pub mod coloroffset {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e28;
    pub const COUNT: u32 = 4;
    pub const STRIDE: u64 = 4;
    pub mod coloroffset { // bits 31:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x7ffffff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// AMD defaults: colorformat 6, and none for colorpitch, colortile, colormicrotile and colorendian, so there is no whole-register reset value. The pitch  (established)
#[allow(clippy::module_inception)]
pub mod colorpitch {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e38;
    pub const COUNT: u32 = 4;
    pub const STRIDE: u64 = 4;
    pub mod colorformat { // bits 24:21, established
        pub const SHIFT: u32 = 21;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const ARGB10101010: u32 = 0; // inferred
        pub const UV1010: u32 = 1; // inferred
        pub const CI8: u32 = 2; // inferred
        pub const ARGB1555: u32 = 3; // established
        pub const RGB565: u32 = 4; // established
        pub const ARGB2101010: u32 = 5; // inferred
        pub const ARGB8888: u32 = 6; // established
        pub const ARGB32323232: u32 = 7; // established
        pub const I8: u32 = 9; // established
        pub const ARGB16161616: u32 = 10; // established
        pub const YUV422_VYUY: u32 = 11; // established
        pub const YUV422_YVYU: u32 = 12; // established
        pub const UV88: u32 = 13; // established
        pub const I10: u32 = 14; // inferred
        pub const ARGB4444: u32 = 15; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Argb10101010,
            Uv1010,
            Ci8,
            Argb1555,
            Rgb565,
            Argb2101010,
            Argb8888,
            Argb32323232,
            I8,
            Argb16161616,
            Yuv422Vyuy,
            Yuv422Yvyu,
            Uv88,
            I10,
            Argb4444,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Argb10101010,
                    1 => Self::Uv1010,
                    2 => Self::Ci8,
                    3 => Self::Argb1555,
                    4 => Self::Rgb565,
                    5 => Self::Argb2101010,
                    6 => Self::Argb8888,
                    7 => Self::Argb32323232,
                    9 => Self::I8,
                    10 => Self::Argb16161616,
                    11 => Self::Yuv422Vyuy,
                    12 => Self::Yuv422Yvyu,
                    13 => Self::Uv88,
                    14 => Self::I10,
                    15 => Self::Argb4444,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Argb10101010 => 0,
                    Self::Uv1010 => 1,
                    Self::Ci8 => 2,
                    Self::Argb1555 => 3,
                    Self::Rgb565 => 4,
                    Self::Argb2101010 => 5,
                    Self::Argb8888 => 6,
                    Self::Argb32323232 => 7,
                    Self::I8 => 9,
                    Self::Argb16161616 => 10,
                    Self::Yuv422Vyuy => 11,
                    Self::Yuv422Yvyu => 12,
                    Self::Uv88 => 13,
                    Self::I10 => 14,
                    Self::Argb4444 => 15,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod colorendian { // bits 20:19, established
        pub const SHIFT: u32 = 19;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const NO_SWAP: u32 = 0; // established
        pub const WORD_SWAP: u32 = 1; // established
        pub const DWORD_SWAP: u32 = 2; // established
        pub const HALF_DWORD_SWAP: u32 = 3; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            NoSwap,
            WordSwap,
            DwordSwap,
            HalfDwordSwap,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::NoSwap,
                    1 => Self::WordSwap,
                    2 => Self::DwordSwap,
                    3 => Self::HalfDwordSwap,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::NoSwap => 0,
                    Self::WordSwap => 1,
                    Self::DwordSwap => 2,
                    Self::HalfDwordSwap => 3,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod colormicrotile { // bits 18:17, established
        pub const SHIFT: u32 = 17;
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
        pub const RESERVED: u32 = 3; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Linear,
            Tiled,
            TiledSquare,
            Reserved,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Linear,
                    1 => Self::Tiled,
                    2 => Self::TiledSquare,
                    3 => Self::Reserved,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Linear => 0,
                    Self::Tiled => 1,
                    Self::TiledSquare => 2,
                    Self::Reserved => 3,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod colortile { // bits 16:16, established
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const LINEAR: u32 = 0; // established
        pub const MACROTILED: u32 = 1; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Linear,
            Macrotiled,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Linear,
                    1 => Self::Macrotiled,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Linear => 0,
                    Self::Macrotiled => 1,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod colorpitch { // bits 13:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1fff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// (established)
pub mod dstcache_ctlstat {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e4c;
    pub mod dc_finish { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dc_free { // bits 3:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dc_flush { // bits 1:0, established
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
/// The guide names the three modes and gives no arithmetic or table. Mesa writes 0 (truncate) on every draw. FG_ALPHA_FUNC bit 20 is a second, separate d (established)
pub mod dither_ctl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e50;
    pub mod alpha_dither_mode { // bits 3:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const TRUNCATE: u32 = 0; // established
        pub const ROUND: u32 = 1; // established
        pub const LUT: u32 = 2; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Truncate,
            Round,
            Lut,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Truncate,
                    1 => Self::Round,
                    2 => Self::Lut,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Truncate => 0,
                    Self::Round => 1,
                    Self::Lut => 2,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod dither_mode { // bits 1:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const TRUNCATE: u32 = 0; // established
        pub const ROUND: u32 = 1; // established
        pub const LUT: u32 = 2; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Truncate,
            Round,
            Lut,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Truncate,
                    1 => Self::Round,
                    2 => Self::Lut,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Truncate => 0,
                    Self::Round => 1,
                    Self::Lut => 2,
                    Self::Other(v) => v,
                }
            }
        }
    }
}
/// (inferred)
pub mod cmask_offset {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e54;
    pub const COUNT: u32 = 4;
    pub const STRIDE: u64 = 4;
}
/// (inferred)
pub mod cmask_pitch {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e64;
    pub const COUNT: u32 = 4;
    pub const STRIDE: u64 = 4;
}
/// (inferred)
pub mod cmask_wrindex {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e74;
}
/// (inferred)
pub mod cmask_dword {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e78;
}
/// (inferred)
pub mod cmask_rdindex {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e7c;
}
/// (established)
#[allow(clippy::module_inception)]
pub mod aaresolve_offset {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e80;
    pub mod aaresolve_offset { // bits 31:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x7ffffff;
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
pub mod aaresolve_pitch {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e84;
    pub mod aaresolve_pitch { // bits 13:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1fff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// (established)
pub mod aaresolve_ctl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4e88;
    pub mod aaresolve_gamma { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod aaresolve_mode { // bits 0:0, established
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
/// Threshold for the source-pixel discard of RB3D_CBLEND bits 5:3 when the mode is 'less than or equal' (values 1 to 3). Mesa writes 0x01010101 on every  (inferred)
pub mod discard_src_pixel_lte_threshold {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4ea0;
    pub mod alpha { // bits 31:24, inferred
        pub const SHIFT: u32 = 24;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod red { // bits 23:16, inferred
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod green { // bits 15:8, inferred
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod blue { // bits 7:0, inferred
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Threshold for the source-pixel discard when the mode is 'greater than or equal' (values 4 to 6). Mesa writes 0xfefefefe on every RV350-or-later chip.  (inferred)
pub mod discard_src_pixel_gte_threshold {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4ea4;
    pub mod alpha { // bits 31:24, inferred
        pub const SHIFT: u32 = 24;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod red { // bits 23:16, inferred
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod green { // bits 15:8, inferred
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod blue { // bits 7:0, inferred
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xff;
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
    fn colorpitch_c00040() {
        assert_eq!(colorpitch::colorpitch::get(0xc00040), 32);
        assert_eq!(colorpitch::colortile::get(0xc00040), 0);
        assert_eq!(colorpitch::colormicrotile::get(0xc00040), 0);
        assert_eq!(colorpitch::colorendian::get(0xc00040), 0);
        assert_eq!(colorpitch::colorformat::get(0xc00040), 6);
    }

    #[test]
    fn colorpitch_c30040() {
        assert_eq!(colorpitch::colorpitch::get(0xc30040), 32);
        assert_eq!(colorpitch::colortile::get(0xc30040), 1);
        assert_eq!(colorpitch::colormicrotile::get(0xc30040), 1);
        assert_eq!(colorpitch::colorendian::get(0xc30040), 0);
        assert_eq!(colorpitch::colorformat::get(0xc30040), 6);
    }
}
