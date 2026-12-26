#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern u8 *moby_array;
extern s32 moby_group_max;
extern s16 *moby_group_lists[];

/* Pick the active list entity nearest a right angle to the supplied heading. */
u8 *control_boss_pick_side_moby(s32 index, const vu0_q *pos, f32 angle)
{
    s16 *p = moby_group_lists[index];
    u8 *best = NULL;
    f32 bestDelta = 3.1415927410125732f;

    if ((index & 0xFF) == 0xFF) goto done;
    if (moby_group_max < index) goto done;
    if (p == NULL) goto done;
    {
        do {
            u8 *ent = (u8 *)((u32)moby_array + ((((u16)*p) & 0x7FFFU) << 8));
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
            if (moby_group_max < index) goto done;
            if (p == NULL) goto done;
        } while (p[-1] >= 0 || p == moby_group_lists[index]);
    }
done:
    return best;
}
