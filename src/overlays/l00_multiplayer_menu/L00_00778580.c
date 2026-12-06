#include "common.h"

extern u32 func_0011D878(s8 *arg0, u32 arg1, s8 *arg2, ...);
extern s8 D_00221888[];
extern s8 D_00221898[];
extern s8 D_002218A8[];
extern s8 D_002218B0[];

typedef struct {
    s8 buf[0x40];
    u8 f40;
    u8 pad41[0x1F];
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} Msg;

Msg *func_L00_00778580(Msg *m, s32 type, s32 val, s32 extra) {
    m->f60 = 0xE0;
    m->f40 = 0;
    if (type == 1) {
        m->f64 = type;
        val -= 0x28;
        if (val < 0x20) {
            m->f6C = 0;
            m->f70 = 0;
            m->f68 = (s32)((s64)1 << val);
        } else if (val < 0x40) {
            m->f68 = 0;
            m->f70 = 0;
            m->f6C = (s32)((s64)1 << (val - 0x20));
        }
        func_0011D878(m->buf, 0x40, D_00221888, val, extra);
    } else if (type == 2) {
        m->f64 = type;
        m->f68 = val;
        m->f70 = 0;
        m->f6C = extra;
        func_0011D878(m->buf, 0x40, D_00221898, val, extra);
    } else if (type == 4) {
        m->f64 = type;
        m->f68 = val;
        m->f6C = 0;
        m->f70 = 0;
        func_0011D878(m->buf, 0x40, D_002218A8, val);
    } else if (type == 6) {
        m->f64 = type;
        m->f68 = 0;
        m->f6C = 0;
        m->f70 = 0;
        func_0011D878(m->buf, 0x40, D_002218B0, val);
    }
    m->f74 = 0x20;
    return m;
}
