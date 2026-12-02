/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * SIZE 480/428. The vector components are extracted through memory. Retail extracts the components directly from the quadword register.
 * Reproduce: python3 tools/check_func.py --version pal func_L15_004CDBF8 nonmatching/pal/l15_control_level/func_L15_004CDBF8.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));
typedef union { s32 i; f32 f; } Bits;

extern f32 func_00454208(f32, f32);
extern f32 func_00454410(f32, f32);
extern s32 D_00222794;
extern s32 D_002227E0[];
extern s16 *D_00288C20[];

/* Pick the listed entity whose heading is closest to a right angle from the query. */
u8 *func_L15_004CDBF8(s32 index, u128 *pos, f32 angle) {
    u16 *p;
    u8 *best;
    f32 bestDelta;

    p = D_00288C20[index];
    best = 0;
    bestDelta = 3.1415927410125732f;
    if ((index & 0xFF) != 0xFF && !(D_002227E0[0] < index) && p != 0) {
        do {
            u8 *ent;
            u128 ev;
            u128 qv;
            Bits ex;
            Bits ey;
            Bits qx;
            Bits qy;
            f32 delta;

            ent = (u8 *)((u32)D_00222794 + ((*p & 0x7FFF) << 8));
            if (ent == 0)
                break;
            if (ent[0x20] == 1) {
                ev = *(u128 *)(ent + 0x10);
                qv = *pos;
                ex.i = (s32)ev;
                qx.i = (s32)qv;
                ey.i = (s32)__builtin_prot3w(ev);
                qy.i = (s32)__builtin_prot3w(qv);
                delta = func_00454410(func_00454208(ex.f - qx.f, ey.f - qy.f), angle);
                delta = __builtin_fabsf(delta - 1.5707963705062866f);
                if (delta < bestDelta) {
                    best = ent;
                    bestDelta = delta;
                }
            }
            p += 1;
            if ((index & 0xFF) == 0xFF)
                break;
            if (D_002227E0[0] < index)
                return best;
            if (p == 0)
                return best;
        } while ((s16)p[-1] >= 0 || p == D_00288C20[index]);
    }
    return best;
}
