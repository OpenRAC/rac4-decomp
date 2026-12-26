/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x70];
    f32 scale;
} Moby;

extern s32 D_00222720[2];
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void effect_spawn_impact_burst(void *, vu0_q, vu0_q, f32, s32, s32, s32, s32);
extern void ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);

/* Adds x to the x lane of a vector. */
static __inline__ void add_to_x(vu0_q *v, f32 x) {
    *v = vu0_add_x(*v, vu0_float_x(x));
}

/* Adds y to the y lane of a vector. */
static __inline__ void add_to_y(vu0_q *v, f32 y) {
    *v = vu0_add_y(*v, vu0_float_x(y));
}

/* Adds z to the z lane of a vector. */
static __inline__ void add_to_z(vu0_q *v, f32 z) {
    *v = vu0_add_z(*v, vu0_float_x(z));
}

/* Adds the xyz of offset to a vector. */
static __inline__ void add_to(vu0_q *v, vu0_q offset) {
    *v = vu0_add_xyz(*v, offset);
}

/* Draws a bolt of lightning from a point to one a random length away, in a direction that is spread at random on each
 * axis, with a flash at either end if asked for. */
void lightning_arc_draw_long_sparks_l10(Moby *moby, vu0_q from, vu0_q to, s32 flash_from, s32 flash_to, f32 length, f32 spread_x,
                       f32 spread_y, f32 spread_z, f32 variance, f32 size) {
    f32 change;
    s32 spark_life;
    s32 spark_parts;

    add_to_x(&to, rand_range(-spread_x, spread_x));
    add_to_y(&to, rand_range(-spread_y, spread_y));
    add_to_z(&to, rand_range(-spread_z, spread_z));
    change = rand_range(length - length * variance, length + length * variance);
    to = vu0_resize_at(&to, rand_range(moby->scale * (length - change), moby->scale * (length + change)));
    if (flash_from != 0) {
        effect_spawn_impact_burst(D_00222720, from, to, size, 0x7F00207F, 0x7F000080, 1, 1);
    }
    add_to(&to, from);
    if (flash_to != 0) {
        effect_spawn_impact_burst(D_00222720, to, vu0_scale_xyz(vu0_sub_xyz(from, to), vu0_const_x(0x3F400000)), size, 0x7F00207F, 0x7F000080, 1, 1);
    }
    spark_life = rand_int(12, 25);
    spark_parts = rand_int(2, 3);
    ribbon_moby_request_spawn(D_00222720, &from, &to, spark_life, spark_parts, 0, 0, 0, 0, 0x7F00207F);
}
