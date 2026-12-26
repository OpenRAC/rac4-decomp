/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct {
    Moby *f0;
    char _p4[0xEC];
    Moby *center_moby;
} Vars;
struct Moby {
    char _p0[0x10];
    vu0_q pos;
    u8 state;
    char _p21[0x8B];
    Vars *pvars;
};

extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_wrap_floor(f32);
extern f32 angle_add(f32, f32);
extern u8 *moby_array;
extern s32 moby_group_max;
extern s16 *moby_group_lists[];

/* Find the widest gap in the list of mobys around the moby's circling centre, giving the heading of its
   middle to direction and its width to width. */
void drone_group_find_widest_gap(Moby *moby, s32 index, f32 *direction, f32 *width)
{
    s16 *p;
    Vars *vars = moby->pvars;
    vu0_q ev = moby->pos;
    vu0_q cv = vars->center_moby->pos;
    f32 heading = math_atan2(vec_x(ev) - vec_x(cv), vec_y(ev) - vec_y(cv));
    f32 lowest = 6.282185078f;
    f32 highest = 0.0f;

    p = moby_group_lists[index];
    if ((index & 0xFF) == 0xFF) goto done;
    if (moby_group_max < index) goto done;
    if (p == NULL) goto done;
    do {
        Moby *ent = (Moby *)((u32)moby_array + ((((u16)*p) & 0x7FFFU) << 8));
        if (ent == NULL) {
            break;
        }
        if (ent->state != 7 && ent != moby) {
            vu0_q at = ent->pos;
            vu0_q from = vars->center_moby->pos;
            f32 delta = angle_sub(math_atan2(vec_x(at) - vec_x(from), vec_y(at) - vec_y(from)), heading);
            if (delta < 0.0f) {
                delta += 6.282185078f;
            }
            if (delta < lowest) {
                lowest = delta;
            }
            if (highest < delta) {
                highest = delta;
            }
        }
        ++p;
        if ((index & 0xFF) == 0xFF) break;
        if (moby_group_max < index) goto done;
        if (p == NULL) goto done;
    } while (p[-1] >= 0 || p == moby_group_lists[index]);
done:
    if (highest < lowest) {
        *direction = angle_sub(heading, 0.785398185f);
        *width = 1.57079637f;
    } else {
        *width = 6.282185078f - (highest - lowest);
        *direction = angle_add(heading, angle_wrap_floor(highest));
    }
}
