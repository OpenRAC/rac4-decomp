/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xC0];
    vu0_q x;
    vu0_q y;
    vu0_q z;
} Object;

extern void moby_set_interact_record(Object *obj, s32 a, s32 b, s32 c, s32 d);
extern void moby_set_state(Object *obj, s32 a, s32 b);

// Sets up the object, resets its 3x3 matrix at 0xC0 to identity, then calls `moby_set_state`.
void func_L02_004CF6A0(Object *obj)
{
    vu0_q x, y, z;

    moby_set_interact_record(obj, 2, 1, 1, 0);
    /* z = (0, 0, 1, 0) rotated out of vf0 */
    z = vu0_rotated_axis();
    /* y = (0, 1, 0, 0) */
    y = vu0_rotate_lanes(z);
    /* x = (1, 0, 0, 0) */
    x = vu0_rotate_lanes(y);
    obj->z = z;
    obj->y = y;
    obj->x = x;
    moby_set_state(obj, 1, -1);
}
