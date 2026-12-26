/* cflags: @stackargs -mvu0-use-vf0-vf4 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_07.h"
#include "names/pal/levels.h"

typedef struct { f32 v[3]; } Vec3f;
typedef struct { u8 p0[0x10]; vu0_q position; u8 p20[0x14]; u16 mode_flags; u8 p36[0x8A]; vu0_q basis[3]; vu0_q rotation; } Moby;
typedef struct {
    vu0_q pivot_position; vu0_q pivot; vu0_q rest_angles; u8 p30[0x18];
    f32 f48[3]; f32 f54[3]; f32 f60[3]; f32 f6C[3]; f32 f78[3]; f32 phase[3]; f32 phase_speed[3]; f32 amplitude[3];
} Sway;
extern const Vec3f moby_sway_default_stiffness;
extern const Vec3f moby_sway_default_damping;
extern const Vec3f moby_sway_default_gain;
extern const Vec3f moby_sway_default_kick;
extern const Vec3f moby_sway_default_limits;
extern const Vec3f moby_sway_default_wave_rate;
extern f32 rand_angle_pal(void);

void moby_sway_init(Moby *moby, Sway *sway, vu0_q *pivot, vu0_q *angles, f32 *amp, f32 *rate, f32 *k48, f32 *k54, f32 *k6C, f32 *k60, f32 *k78) STACK_ARGS;

/* Initializes a swaying moby's pivot, rest angles and per-axis spring values, with defaults for null tables. */
void moby_sway_init(Moby *moby, Sway *sway, vu0_q *pivot, vu0_q *angles, f32 *amp, f32 *rate, f32 *k48, f32 *k54, f32 *k6C, f32 *k60, f32 *k78) {
    Vec3f stiffness, damping, gain, kick, limits, wamp, wrate;
    s32 i;
    stiffness = moby_sway_default_stiffness;
    damping = moby_sway_default_damping;
    gain = moby_sway_default_gain;
    kick = moby_sway_default_kick;
    limits = moby_sway_default_limits;
    wamp = moby_sway_default_kick;
    wrate = moby_sway_default_wave_rate;
    moby->mode_flags |= 0x100;
    if (pivot != 0) {
        sway->pivot_position = vu0_turn(*pivot, moby->basis);
        sway->pivot_position = vu0_add_xyz(sway->pivot_position, moby->position);
        sway->pivot = *pivot;
    } else {
        sway->pivot_position = moby->position;
    }
    if (angles != 0) {
        sway->rest_angles = *angles;
    } else {
        sway->rest_angles = moby->rotation;
    }
    if (amp == 0) amp = wamp.v;
    if (rate == 0) rate = wrate.v;
    if (k78 == 0) k78 = kick.v;
    if (k60 == 0) k60 = limits.v;
    if (k48 == 0) k48 = stiffness.v;
    if (k54 == 0) k54 = damping.v;
    if (k6C == 0) k6C = gain.v;
    for (i = 0; i < 3; i++) {
        sway->f78[i] = k78[i];
        sway->f48[i] = k48[i];
        sway->f60[i] = k60[i];
        sway->f54[i] = k54[i];
        sway->f6C[i] = k6C[i];
        sway->phase[i] = rand_angle_pal();
        sway->amplitude[i] = amp[i];
        sway->phase_speed[i] = rate[i] * 0.017453292f * 0.020000001f;
    }
}
