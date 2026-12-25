/* cflags: @divpad -ffast-math */
/* C from the PAL source src/pal/game/camera/camera_spring_value.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern s32 D_00172174[];
extern s32 D_0021DDA0;

/* Moves a value toward a target with a damped spring, keeping the speed in *velocity, limited to
   'limit' (0 for none) and never passing the target. Returns the new value. */
f32 camera_spring_value(f32 *velocity, f32 current, f32 target, f32 stiffness, f32 damping, f32 limit) {
    f32 difference = target - current;
    f32 a;

    if (D_00172174[0] >= 2 && D_0021DDA0 == 1) {
        f32 fps = 30.0f;

        stiffness = stiffness * 60.0f / fps;
        if (limit != 0.0f) {
            limit = limit * 60.0f / fps;
        }
    }
    *velocity = *velocity + (stiffness * difference - damping * *velocity);
    if (limit != 0.0f) {
        *velocity = MAX(-limit, MIN(limit, *velocity));
    }
    a = difference < 0.0f ? -difference : difference;
    *velocity = MAX(-a, MIN(a, *velocity));
    return current + *velocity;
}
