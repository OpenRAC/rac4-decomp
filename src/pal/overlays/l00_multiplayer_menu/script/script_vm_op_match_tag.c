/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00516A88. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    long count;
    s32 depth;
} C;

typedef struct {
    u8 _p0[0x10];
    u8 *f10;
    u8 _p14[0x48 - 0x14];
    long regs[16];
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
    C *fD8;
} ScriptVm;

typedef struct {
    long f0;
    long f8;
    u32 f10;
    u8 f14;
    u8 _p15[3];
} ScriptNode;

static __inline__ s32 lo(u8 b) { return b & 0x3F; }

/* Script instruction that tests the current node class, tag and flags (or a set of tags). With
   bit 3 of op it stores the mismatch mask in register 0, else returns 3 on a mismatch. */
s32 script_vm_op_match_tag(ScriptVm *a0, s32 op, s32 a2, s32 a3, s32 a4) {
    ScriptNode *e;
    long x, y, z;
    s32 r;

    if (a0->fD0 < 0) {
        return 2;
    }
    e = (ScriptNode *)(a0->f10 + a0->fD0 * 0x28);
    x = (a2 & 0x80) ? *(a0->regs + (a2 & 0xF)) : a2;
    y = (a3 & 0x80) ? *(a0->regs + (a3 & 0xF)) : a3;
    z = (a4 & 0x80) ? *(a0->regs + (a4 & 0xF)) : a4;
    if (!(op & 4)) {
        r = 0;
        if (((op & 3) << 6) != (e->f14 & 0xC0)) {
            r = 1;
        }
        if (x != e->f10) {
            r |= 2;
        }
        if ((lo(e->f14) & z) != y) {
            r |= 4;
        }
    } else {
        z = 1 << e->f10;
        r = x != (e->f14 & 0xC0);
        if ((z & y) != z) {
            r |= 2;
        }
    }
    if (op & 8) {
        a0->regs[0] = r;
        return 0;
    }
    return r ? 3 : 0;
}
