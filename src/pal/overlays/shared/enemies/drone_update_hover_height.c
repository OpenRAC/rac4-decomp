/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    s32 kind;
    void (*draw)(void);
} Effect;

extern void moby_motion_update(u8 *);
extern Effect *class_vtable_get_pal(s32, s32, s32);
extern void drone_destroy(u8 *, s32);

/* Whether a number lies below a limit, as a truth value. */
static __inline__ s32 below(f32 value, f32 limit)
{
    return value < limit;
}

/* Keeps a floating moby near the height in its data and runs its effect when the flag asks for one. */
void drone_update_hover_height(u8 *moby)
{
    u8 *data = *(u8 **)(moby + 0xAC);
    f32 height;
    f32 target;

    moby_motion_update(moby);
    height = vec_z(*(vu0_q *)(moby + 0x10));
    target = *(f32 *)(data + 0x134);
    if ((u8)below(height - 1.0f, target)) {
        *(vu0_q *)(moby + 0x10) = vu0_set_z(*(vu0_q *)(moby + 0x10), vu0_float_x(target + 1.0f));
    } else if ((u8)below(height - 3.8f, target)) {
        f32 rate;

        rate = (target + 3.8f - height) / 2.8f;
        *(vu0_q *)(moby + 0x10) =
            vu0_add_z(*(vu0_q *)(moby + 0x10), vu0_float_x(rate * 0.40000004f));
    }
    if (*(s32 *)(data + 0x54) & 0x100) {
        Effect *effect = class_vtable_get_pal(0x20ED, 0x12, 8);

        if (effect) {
            effect->draw();
        }
        drone_destroy(moby, 0);
    }
}
