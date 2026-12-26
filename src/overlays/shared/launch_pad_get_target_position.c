/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *level_cuboids;

typedef struct {
    u8 pad0[0x18];
    s32 cuboid_index;
} Vars;

typedef struct {
    u8 pad0[0x18];
    f32 height;
    u8 pad1C[0x90];
    Vars *vars;
} Moby;

static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Gives the place of the object's linked entry, no lower than the object itself. */
void launch_pad_get_target_position(Moby *moby, vu0_q *point) {
    s32 index = moby->vars->cuboid_index;

    if (index != -1) {
        *point = *(vu0_q *)(level_cuboids + index * 0x80 + 0x30);
    }
    *point = max_z(*point, vu0_float_x(moby->height));
}
