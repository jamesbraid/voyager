// @generated from devices/gart/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 81828c6f7d36dc5c35cec11bd9a351f2e40108388b46d8bad7c09bb3ce1bb4f9
// AGP and PCI GART registers of the R3xx-class FireGL boards
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// High address bits of the AGP aperture base, for chips after the RV200 (the header comment says R200 and later). Linux writes bits 39:32 of the base in (inferred)
pub mod agp_base_2 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x15c;
    pub mod agp_base_hi { // bits 7:0, inferred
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
/// Bits 5:0 select the aperture size. Bits 19:17 are set (0xe0000) by Linux as a hardware workaround on chips older than the R200 only, so no R300 or R35 (inferred)
pub mod agp_cntl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x174;
    pub mod pre_r200_workaround { // bits 19:17, inferred
        pub const SHIFT: u32 = 17;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod aperture_size { // bits 5:0, inferred
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x3f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// (inferred)
pub mod aic_cntl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x1d0;
    pub mod dis_out_of_pci_gart_access { // bits 1:1, inferred
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pcigart_translate_en { // bits 0:0, inferred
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
/// (inferred)
pub mod aic_pt_base {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x1d8;
}
/// (inferred)
pub mod aic_lo_addr {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x1dc;
}
/// (inferred)
pub mod aic_hi_addr {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x1e0;
}
