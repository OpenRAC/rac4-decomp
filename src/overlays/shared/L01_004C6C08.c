/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

extern void func_00473A88(void *object, s32 state, s32 animation);
extern s32 func_L01_005A2F40(void *, void *);

static __inline__ s32 first_time(u8 *m) {
    s32 f = m[0xBE];
    if (!(f & 2)) {
        m[0xBE] = f | 2;
        return 1;
    }
    return 0;
}

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = a < b;
    return r & 0xFF;
}

/* Runs the moby's state: the first frame of each state sets it up. */
void func_L01_004C6C08(u8 *m) {
    u8 *v = *(u8 **)(m + 0xAC);

    switch (m[0x69]) {
    case 0:
        if (first_time(m) && *(s32 *)(v + 0x40C) != -1) {
            func_00473A88(m, 4, -1);
        }
        if (func_L01_005A2F40(m, v + 0x310)) {
            if (!v[0x592] && *(s32 *)(v + 0x418) >= 0) {
                func_00473A88(m, 6, 1);
            } else {
                func_00473A88(m, 7, 3);
                *(vu0_q *)(v + 0x550) = *(vu0_q *)(m + 0x10);
            }
        }
        break;
    case 1:
        break;
    case 2:
        if (func_L01_005A2F40(m, v + 0x310)) {
            func_00473A88(m, 8, 3);
            *(vu0_q *)(v + 0x550) = *(vu0_q *)(m + 0x10);
        }
        break;
    case 3:
        if (first_time(m)) {
            f32 k = 3.8f;
            if (below(*(f32 *)(m + 0x18) - k, *(f32 *)(v + 0x134))) {
                *(vu0_q *)(v + 0x550) = vu0_set_z(*(vu0_q *)(v + 0x550), vu0_float_x(*(f32 *)(v + 0x134) + 3.8f));
            }
        }
        if (*(s32 *)(v + 0x334) < 0 && (m[0x20] == 8 || m[0x20] == 0xB)) {
            func_00473A88(m, 3, 2);
        }
        break;
    }
}
