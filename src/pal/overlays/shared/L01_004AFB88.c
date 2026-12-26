/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[3];
} Moby;

extern f32 rand_angle_pal(void);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern s32 color_mix_pal(s32, s32, f32);
extern void particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* Sets x and y of a vector to a direction in the plane with a length, and z to 0. */
static __inline__ void flat_direction(vu0_q *v, f32 angle, f32 length) {
    f32 heading[2];
    vu0_q lanes;
    s32 vf15;

    lanes = vu0_call_c60(angle, vf15);
    heading[0] = vec_x(lanes);
    heading[1] = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_join(vu0_quad_floats(heading[1] * length, heading[0] * length), vu0_pair_const_q(0, 0)));
}

/* Turns a vector by a basis, on a copy (see the note at the end). */
static __inline__ void turn(vu0_q *v, const vu0_q *basis) {
    vu0_q r;

    r = *v;
    r = vu0_turn_xyz(r, basis);
    *v = r;
}

static __inline__ void set_height(vu0_q *v, f32 height) {
    *v = vu0_set_z(*v, vu0_float_x(height));
}

/* Sets the w lane, on a copy. */
static __inline__ void set_time(vu0_q *v, f32 time) {
    vu0_q r;

    r = *v;
    r = vu0_set_w(r, vu0_w_float(time));
    *v = r;
}

static __inline__ void scale(vu0_q *out, const vu0_q *v, vu0_q by) {
    *out = vu0_scale_xyz(*v, by);
}

/* Throws ten puffs of smoke below a moby, spread over a disc in its own frame. position and velocity are read before they are
 * set, as on the disc: only the w of position is left, and the w of velocity is set last. */
void moby_spawn_tumble_smoke(Moby *moby) {
    vu0_q position;
    vu0_q velocity;
    vu0_q drag;
    vu0_q centre;
    s32 i;

    centre = pack(vu0_xy_const(0, 0), vu0_z_const(0));
    turn(&centre, moby->basis);
    centre = vu0_add_xyz(centre, moby->position);
    for (i = 0; i < 10; i++) {
        s32 first = (rand_int_pal(1, 1) * 5 + 2) / 6;
        s32 life = (rand_int_pal(15, 25) * 5 + 2) / 6;
        s32 fade = (rand_int_pal(5, 8) * 5 + 2) / 6;
        f32 angle;
        s32 color;

        angle = rand_angle_pal();
        flat_direction(&position, angle, rand_range_pal(0.0f, 1.0f));
        turn(&position, moby->basis);
        position = vu0_add_xyz(position, centre);
        angle = rand_angle_pal();
        flat_direction(&velocity, angle, rand_range_pal(0.0f, 0.120000005f));
        set_height(&velocity, -rand_range_pal(0.120000005f, 0.36f));
        turn(&velocity, moby->basis);
        set_time(&velocity, rand_range_pal(0.0f, 0.1f) + 2.0f);
        scale(&drag, &velocity, vu0_const_x(0x40000000));
        turn(&drag, moby->basis);
        set_time(&drag, rand_range_pal(0.0f, 0.1f) + 2.0f);
        color = color_mix_pal(0x60606060, 0x50404040, rand_range_pal(0.0f, 1.0f));
        particle_spawn_type2(&position, &velocity, &drag, color, 0x202020, first, life, fade,
                          rand_below_pal(6) == 0 ? 0x10017 : 0x17);
    }
}

/* The copies in turn and set_time do not change the result. They are there for the order of the four spill slots
 * (0x60 to 0x80): it follows the compiler's hash table of expressions, whose size comes from the number of
 * instructions. An asm is hashed with its file and line, so the place of vu0_turn_xyz in vu0.h and the line of
 * vu0_const_x above count as well. */
