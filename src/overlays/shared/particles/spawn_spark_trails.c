/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 random_next_int(void);
extern s32 color_mix(s32, s32, f32);
extern void particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

/* Sets the x of a vector. */
static __inline__ void set_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

/* Sets the y of a vector. */
static __inline__ void set_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

/* Sets the z of a vector. */
static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* Sets the w of a vector. */
static __inline__ void set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_w_float(w));
}

/* Adds to the x of a vector. */
static __inline__ void add_to_x(vu0_q *v, f32 x) {
    *v = vu0_add_x(*v, vu0_float_x(x));
}

/* Adds to the y of a vector. */
static __inline__ void add_to_y(vu0_q *v, f32 y) {
    *v = vu0_add_y(*v, vu0_float_x(y));
}

/* Spawns one or two spark trails at a point; more of them and longer-lived ones for a larger strength. The velocity is
 * read before it is set, as on the disc: only its w is replaced by hand, x to z follow one by one. */
void spawn_spark_trails(f32 *origin, f32 amount) {
    vu0_q position;
    vu0_q velocity;
    vu0_q end;
    f32 strength;
    s32 count;
    s32 i;
    s32 life;
    s32 bias;
    s32 size;
    s32 first;
    s32 colour;

    strength = amount; strength = strength < 1.0f ? strength : 1.0f;
    strength = strength > 0.0f ? strength : 0.0f;
    count = rand_range(0.0f, 1.0f) < strength ? 2 : 1;
    for (i = 0; i < count; i++) {
        {
            f32 x = origin[0] * (1.0f / 1024.0f);
            f32 y = origin[1] * (1.0f / 1024.0f);
            f32 z = origin[2] * (1.0f / 1024.0f);

            position = vu0_join(vu0_xy_mixed(x, y), vu0_z_float(z));
        }
        add_to_x(&position, rand_range(-0.2f, 0.2f));
        add_to_y(&position, rand_range(-0.2f, 0.2f));
        set_x(&velocity, rand_range(-0.0033333336f, 0.0033333336f));
        set_y(&velocity, rand_range(-0.0033333336f, 0.0033333336f));
        set_z(&velocity, rand_range(0.0033333336f, 0.020000001f));
        set_w(&velocity, rand_range(0.075f, 0.125f));
        end = velocity;
        {
            u64 zero = vu0_pair_const(0, 0);
            end = vu0_set_xy(end, vu0_pack(zero, zero));
        }
        set_w(&end, rand_range(0.3f, 0.6f));
        life = rand_below(0x14);
        bias = (s32)(strength * 60.0f) + 0x1E;
        life += bias;
        size = rand_below(0xA) + bias;
        first = random_next_int();
        colour = color_mix(0x30202020, 0x40707070, (f32)(first * random_next_int()));
        particle_spawn_type2(&position, &velocity, &end, colour, 0x20606060, 1, life, size, -1);
    }
}
