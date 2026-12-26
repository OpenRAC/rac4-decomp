/* cflags: -mvu0-use-vf0-vf2 */
/* PAL counterpart of func_0042F918. */
#include "common.h"
#include "vu0.h"
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern vu0_q cameras;

extern s16 player_max_health[];
extern s32 D_002213B0__pal[2];
extern s32 is_online_game;
extern void vehicle_release_rider(void *);
extern void moby_delete(void *);
extern void moby_set_state(u8 *, u8, s32);

static __inline__ void startObjectEffect(u8 *moby)
{
    vehicle_release_rider(moby);
    explosion_spawn(*(PalEffectQuad *)(moby + 0x10),
                  0, 20, 20, 20, 30, 10, 4, 0.75f, 0.0f, player_max_health[0] / 5.0f, 5.0f,
                  0, 1, 0, 0, 1, 0, 0x88800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                  0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                  *(PalEffectQuad *)D_002213B0__pal);
}

static __inline__ void finishObjectEffect(u8 *moby)
{
    *(s32 *)(moby + 0x98) = 0;
    if (is_online_game != 1) {
        moby_delete(moby);
    } else {
        moby_set_state(moby, 17, -1);
    }
}

extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern void particle_spawn_growing_puff_over_floor(vu0_q *, vu0_q *, s32);
extern void moby_spawn_particles(u8 *, s32, vu0_q, f32, f32, f32, s32, s32, f32, f32, s32, f32, f32, s32, s32, s32);

/* The heading from one place to another. */
static __inline__ f32 heading(vu0_q to, vu0_q from) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Puts a spark at a random offset from a place, raised by up. */
static __inline__ void place_spark(vu0_q *out, vu0_q from, vu0_q random, vu0_q up) {
    *out = vu0_add_xyz(from, random);
    *out = vu0_add_z(*out, up);
}

/* Sets the way of a spark from an angle: 0.08 long and level. */
static __inline__ void set_level(vu0_q *v, f32 angle) {
    vu0_q lanes;
    f32 turn[2];
    s32 vf15;

    lanes = vu0_call_c60(angle, vf15);
    turn[0] = vec_x(lanes);
    turn[1] = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_join(vu0_quad_floats(turn[1] * 0.080000006f, turn[0] * 0.080000006f), vu0_pair_const(0, 0)));
}

/* Starts the effect of an object that blows up, throws 25 sparks out from round it, lights a flash on it and switches it to
 * its next state. velocity and flash are read before they are set, as on the disc: only their w is left. */
void vehicle_explode_with_sparks(u8 *moby) {
    if (moby) {
        vu0_q random, place, velocity, flash, offset;
        s32 i;

        startObjectEffect(moby);
        offset = vu0_lit_x(0.75f);
        for (i = 0; i < 25; i++) {
            f32 angle = heading(cameras, *(vu0_q *)(moby + 0x10));

            rand_range_signed(1.0f, 2.0f);
            vector_random_speed(&random, -0.7f, 0.7f);
            place_spark(&place, *(vu0_q *)(moby + 0x10), random, offset);
            set_level(&velocity, angle_add(angle, rand_range_signed(0.0f, -1.5707964f)));
            velocity = vu0_set_z(velocity, vu0_lit_x_once_lo(0.09f));
            particle_spawn_growing_puff_over_floor(&place, &velocity, 187);
        }
        flash = vu0_set_x(flash, vu0_lit_x(0.0f));
        flash = vu0_set_y(flash, vu0_lit_x(0.0f));
        flash = vu0_set_z(flash, vu0_lit_x(0.10000001f));
        moby_spawn_particles(moby, 0xFF, flash, -1.0f, 1.0f, 2.0f, 1, 30, 1.0f, 2.0f, 0xFF, -1.0f, -1.0f, 300, 1, 0);
        finishObjectEffect(moby);
    }
}
