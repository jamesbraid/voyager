// @generated from devices/zb/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 fcd98f92d5514f7126f422121a37b54548fe961c7563ce8177a3833d14db71a2
// Z buffer and hierarchical Z registers of the R300 and R350 3D engine
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// (established)
pub mod cntl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f00;
    pub mod stencil_front_back { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod zsigned_compare { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod zwriteenable { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod z_enable { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod stencil_enable { // bits 0:0, established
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
pub mod zstencilcntl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f04;
    pub mod stencilzfail_bf { // bits 26:24, established
        pub const SHIFT: u32 = 24;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod stencilzpass_bf { // bits 23:21, established
        pub const SHIFT: u32 = 21;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod stencilfail_bf { // bits 20:18, established
        pub const SHIFT: u32 = 18;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod stencilfunc_bf { // bits 17:15, established
        pub const SHIFT: u32 = 15;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod stencilzfail { // bits 14:12, established
        pub const SHIFT: u32 = 12;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod stencilzpass { // bits 11:9, established
        pub const SHIFT: u32 = 9;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod stencilfail { // bits 8:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod stencilfunc { // bits 5:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod zfunc { // bits 2:0, established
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
pub mod stencilrefmask {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f08;
    pub mod stencilwritemask { // bits 23:16, established
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod stencilmask { // bits 15:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod stencilref { // bits 7:0, established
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
pub mod format {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f10;
    pub mod peq8 { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod invert { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod depthformat { // bits 3:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const INT16: u32 = 0; // established
        pub const COMPRESSED16_13E3: u32 = 1; // established
        pub const INT24_STENCIL8: u32 = 2; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Int16,
            Compressed1613e3,
            Int24Stencil8,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Int16,
                    1 => Self::Compressed1613e3,
                    2 => Self::Int24Stencil8,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Int16 => 0,
                    Self::Compressed1613e3 => 1,
                    Self::Int24Stencil8 => 2,
                    Self::Other(v) => v,
                }
            }
        }
    }
}
/// (established)
#[allow(clippy::module_inception)]
pub mod ztop {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f14;
    pub mod ztop { // bits 0:0, established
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
/// ZC_FLUSH and ZC_FREE are sticky and clear themselves when the operation ends. ZC_BUSY is listed with idle and busy values, but the guide describes the (established)
pub mod zcache_ctlstat {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f18;
    pub mod zc_busy { // bits 31:31, established
        pub const SHIFT: u32 = 31;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod zc_free { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod zc_flush { // bits 0:0, established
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
#[allow(clippy::module_inception)]
pub mod depthoffset {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f20;
    pub mod depthoffset { // bits 31:5, established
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
/// The pitch field counts 4-pixel units, so the register value with the other fields clear is the pitch in pixels (bits 1:0 clear). The depth and colour  (established)
#[allow(clippy::module_inception)]
pub mod depthpitch {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f24;
    pub mod depthendian { // bits 20:19, established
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
    pub mod depthmicrotile { // bits 18:17, established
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
    pub mod depthmacrotile { // bits 16:16, established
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
    pub mod depthpitch { // bits 13:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0xfff;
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
pub mod depthclearvalue {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f28;
    pub mod depthclearvalue { // bits 31:0, established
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
/// (inferred)
pub mod zmask_offset {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f30;
}
/// (inferred)
pub mod zmask_pitch {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f34;
}
/// (inferred)
pub mod zmask_wrindex {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f38;
}
/// (inferred)
pub mod zmask_dword {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f3c;
}
/// (inferred)
pub mod zmask_rdindex {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f40;
}
/// (established)
pub mod depthxy_offset {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4f60;
    pub mod depthy_offset { // bits 27:17, established
        pub const SHIFT: u32 = 17;
        pub const MASK: u32 = 0x7ff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod depthx_offset { // bits 11:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x7ff;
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
    fn depthpitch_30040() {
        assert_eq!(depthpitch::depthpitch::get(0x30040), 16);
        assert_eq!(depthpitch::depthmacrotile::get(0x30040), 1);
        assert_eq!(depthpitch::depthmicrotile::get(0x30040), 1);
        assert_eq!(depthpitch::depthendian::get(0x30040), 0);
    }

    #[test]
    fn depthpitch_40040() {
        assert_eq!(depthpitch::depthpitch::get(0x40040), 16);
        assert_eq!(depthpitch::depthmacrotile::get(0x40040), 0);
        assert_eq!(depthpitch::depthmicrotile::get(0x40040), 2);
        assert_eq!(depthpitch::depthendian::get(0x40040), 0);
    }
}
