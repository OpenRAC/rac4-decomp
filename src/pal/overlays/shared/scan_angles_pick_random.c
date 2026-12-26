#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

extern f32 rand_range(f32, f32);
extern s32 rand_int_excluding(s32, s32);

/* Returns {0, y, z, 0} from two `rand_range` ranges, y and z negated by the bits `rand_int_excluding` returns. */
Vec4 scan_angles_pick_random(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    Vec4 v;
    f32 first_angle;
    f32 second_angle;
    f32 t;
    s32 flags;

    first_angle = rand_range(0.08726646f, 0.2617994f);
    second_angle = rand_range(0.17453292f, 1.0471976f);
    v.x = 0.0f;
    v.y = first_angle;
    v.z = second_angle;
    v.w = 0.0f;
    flags = (*(f32 *)(vars + 0x194) < v.x) | ((*(f32 *)(vars + 0x198) < v.x) << 1);
    flags = rand_int_excluding(4, flags);
    t = v.y;
    if (flags & 1) {
        t = -t;
    }
    v.y = t;
    t = v.z;
    if (flags & 2) {
        t = -t;
    }
    v.z = t;
    return v;
}
