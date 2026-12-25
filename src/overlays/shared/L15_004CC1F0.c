#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern u8 *D_00222694;
extern s32 D_002226E0;
extern s16 *D_00288B20[];

/* Pick the active list entity nearest a right angle to the supplied heading. */
u8 *func_L15_004CC1F0(s32 index, const vu0_q *pos, f32 angle)
{
    s16 *p = D_00288B20[index];
    u8 *best = NULL;
    f32 bestDelta = 3.1415927410125732f;

    if ((index & 0xFF) == 0xFF) goto done;
    if (D_002226E0 < index) goto done;
    if (p == NULL) goto done;
    {
        do {
            u8 *ent = (u8 *)((u32)D_00222694 + ((((u16)*p) & 0x7FFFU) << 8));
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
                f32 delta = angle_distance(math_atan2(dx, dy), angle);

                delta = __builtin_fabsf(delta - 1.5707963705062866f);
                if (delta < bestDelta) {
                    best = ent;
                    bestDelta = delta;
                }
            }
            ++p;
            if ((index & 0xFF) == 0xFF) break;
            if (D_002226E0 < index) goto done;
            if (p == NULL) goto done;
        } while (p[-1] >= 0 || p == D_00288B20[index]);
    }
done:
    return best;
}
