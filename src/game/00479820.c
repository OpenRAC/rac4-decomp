/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

extern void func_0046C880(u8 *, s32, vu0_q *);
extern void func_004706F0(u8 *);
extern void func_004700C8(u8 *, s32 *, s32 *, s32 *);
extern void func_004700B0(u8 *, s32, s32, s32);
extern void func_004FDD10(u8 *);
extern void func_00470870(u8 *);

static inline void copy3(vu0_q *d, vu0_q *s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }

/* Put a held object on a joint of its owner: position and axes, with flags 1, 2 and 4 negating an axis. */
void func_00479820(u8 *owner, u8 *part, s32 joint, s32 flags) {
    vu0_q m[4];
    s32 r;
    s32 g;
    s32 b;

    func_0046C880(owner, joint, m);
    *(vu0_q *)(part + 0x10) = m[3];
    if (flags & 1) {
        m[0] = vu0_scale_xyz(m[0], vu0_const_x(0xBF800000));
    }
    if (flags & 2) {
        m[1] = vu0_scale_xyz(m[1], vu0_const_x(0xBF800000));
    }
    if (flags & 4) {
        m[2] = vu0_scale_xyz(m[2], vu0_const_x(0xBF800000));
    }
    if (!(*(u16 *)(part + 0x34) & 4)) {
        func_004706F0(part);
    }
    copy3(((vu0_q *)(part + 0xC0)), m); func_004700C8(owner, &r, &g, &b);
    func_004700B0(part, r, g, b);
    func_004FDD10(part + 0xC0);
    func_00470870(part);
    if (*(u16 *)(owner + 0x34) & 1) {
        *(u16 *)(part + 0x34) |= 0x41;
    } else {
        *(u16 *)(part + 0x34) &= ~0x41;
    }
    *(u16 *)(part + 0x34) |= 6;
}
