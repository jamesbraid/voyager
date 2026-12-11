"""generated from devices/pipes/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 b505ab8c19c2f9569f10c9f98fa965430cae0b97eaf31eb89dfa4409a0263cb7
per-pipe select and Z-buffer registers of the R3xx-class FireGL boards"""

UNIT = 'pipes'
REGISTERS = {'dst_pipe_config': {'offset': 5900, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'gb_z_peq_config': {'offset': 16424, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 0, 'grade': 'established'}, 'gb_pipe_select': {'offset': 16428, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 0, 'grade': 'inferred'}, 'su_reg_dest': {'offset': 17096, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 15, 'grade': 'established'}, 'zb_bw_cntl': {'offset': 20252, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 0, 'grade': 'established'}, 'zb_hiz_offset': {'offset': 20292, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 0, 'grade': 'established'}, 'zb_hiz_wrindex': {'offset': 20296, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 0, 'grade': 'established'}, 'zb_hiz_dword': {'offset': 20300, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 0, 'grade': 'established'}, 'zb_hiz_rdindex': {'offset': 20304, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 0, 'grade': 'established'}, 'zb_hiz_pitch': {'offset': 20308, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 0, 'grade': 'established'}, 'zb_zpass_data': {'offset': 20312, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 0, 'grade': 'established'}, 'zb_zpass_addr': {'offset': 20316, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 0, 'grade': 'established'}}
WORDS = {}
FIELDS = {'dst_pipe_config': {'pipe_auto_config': (31, 31)}, 'gb_z_peq_config': {'z_peq_size': (0, 0)}, 'gb_pipe_select': {'config_pipes': (18, 18), 'bad_pipes': (17, 14), 'max_pipe': (13, 12), 'pipe_mask': (11, 8), 'pipe3_id': (7, 6), 'pipe2_id': (5, 4), 'pipe1_id': (3, 2), 'pipe0_id': (1, 0)}, 'su_reg_dest': {'pipe1': (3, 3), 'pipe2_r4xx': (2, 2), 'pipe1_r4xx': (1, 1), 'pipe0': (0, 0)}, 'zb_bw_cntl': {'force_compressed_stencil_value': (6, 6), 'zb_cb_clear': (5, 5), 'wr_comp_enable': (4, 4), 'rd_comp_enable': (3, 3), 'fast_fill': (2, 2), 'hiz_min': (1, 1), 'hiz_enable': (0, 0)}, 'zb_hiz_offset': {'hiz_offset': (16, 2)}, 'zb_hiz_wrindex': {'index': (16, 2)}, 'zb_hiz_dword': {}, 'zb_hiz_rdindex': {'index': (16, 2)}, 'zb_hiz_pitch': {'pitch': (13, 4)}, 'zb_zpass_data': {}, 'zb_zpass_addr': {'address': (31, 2)}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {}
TESTS = [('gb_pipe_select', 16356, {'pipe0_id': 0, 'pipe1_id': 1, 'pipe2_id': 2, 'pipe3_id': 3, 'pipe_mask': 15, 'max_pipe': 3, 'bad_pipes': 0}), ('zb_bw_cntl', 32, {'zb_cb_clear': 1, 'hiz_enable': 0, 'fast_fill': 0, 'rd_comp_enable': 0, 'wr_comp_enable': 0})]


def decode(name, value):
    """Field name -> value for a register or word."""
    return {f: (value >> lo) & ((1 << (hi - lo + 1)) - 1) for f, (hi, lo) in FIELDS[name].items()}


def encode(name, **fields):
    v = 0
    for f, x in fields.items():
        hi, lo = FIELDS[name][f]
        if x >> (hi - lo + 1):
            raise ValueError('%s.%s: %d does not fit' % (name, f, x))
        v |= x << lo
    return v


def describe(name, value):
    """decode, with enum labels where the field has an enum."""
    out = {}
    for f, x in decode(name, value).items():
        e = ENUMS.get(FIELD_ENUM.get('%s.%s' % (name, f)))
        out[f] = e.get(x, x) if e else x
    return out


def selftest():
    for name, value, expect in TESTS:
        got = decode(name, value)
        for f, want in expect.items():
            assert got[f] == want, (name, hex(value), f, got[f], want)
    return len(TESTS)


if __name__ == '__main__':
    print('%s: %d vectors ok' % (UNIT, selftest()))
