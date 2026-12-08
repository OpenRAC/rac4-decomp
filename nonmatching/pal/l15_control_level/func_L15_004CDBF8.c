/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 80/428 (31 words differ). Vector lane extraction is restored. The loop entry, branches, register allocation and the list-address load remain different. Two calls and three data pairs resolve; the list pair addresses the right storage at shifted instructions.
 * Reproduce: python3 tools/check_func.py --version pal func_L15_004CDBF8
 * nonmatching/pal/l15_control_level/func_L15_004CDBF8.c --diff
 */
#include "common.h"
#include "vu0.h"

extern f32 func_00454208(f32, f32);
extern f32 func_00454410(f32, f32);
extern s32 D_00222794;
extern s32 D_002227E0;
extern s16 *D_00288C20[];

/* Pick the active list entity nearest a right angle to the supplied heading. */
u8 *func_L15_004CDBF8(s32 index, const vu0_q *pos, f32 angle)
{
    s16 *p = D_00288C20[index];
    u8 *best = NULL;
    f32 bestDelta = 3.1415927410125732f;
    s32 tag = index & 0xFF;

    if (tag == 0xFF) return best;
    if (D_002227E0 < index) return best;
    if (p == NULL) return best;
    {
        do {
            u8 *ent = (u8 *)((u32)D_00222794 + ((((u16)*p) & 0x7FFFU) << 8));
            if (ent == NULL) {
                break;
            }
            if (ent[0x20] == 1) {
                vu0_q ev = *(vu0_q *)(ent + 0x10);
                vu0_q qv = *pos;
                f32 ex = vec_x(ev);
                f32 qx = vec_x(qv);
                f32 ey = vec_y(ev);
                f32 qy = vec_y(qv);
                f32 dx = ex - qx;
                f32 dy = ey - qy;
                f32 delta = func_00454410(func_00454208(dx, dy), angle);

                delta = __builtin_fabsf(delta - 1.5707963705062866f);
                if (delta < bestDelta) {
                    best = ent;
                    bestDelta = delta;
                }
            }
            ++p;
            if (tag == 0xFF) break;
            if (D_002227E0 < index) return best;
            if (p == NULL) return best;
        } while (p[-1] >= 0 || p == D_00288C20[index]);
    }
    return best;
}
