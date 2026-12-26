/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    s32 joint;
    u8 pad4[0xC];
    vu0_q offset;
    u8 pad20[4];
    f32 f24;
    u8 pad28[4];
    f32 speed;
    f32 spread;
    u8 pad34[0x40 - 0x34];
} CarrierMuzzle;

typedef struct {
    u8 pad0[0x10];
    s32 count;
    CarrierMuzzle *muzzles;
    f32 f18;
    u8 pad1C[0x30 - 0x1C];
    s32 sound;
} CarrierGunKind;

typedef struct {
    u8 pad0[0x60];
    void *target;
    u8 pad64[0x158 - 0x64];
    f32 scale;
    s32 pause;
    s16 f160;
    s16 f162;
    s16 f164;
    u8 pad166[0x16E - 0x166];
    s16 f16E;
    Moby *gun;
    CarrierGunKind *kind;
    u8 pad178[0x1C0 - 0x178];
    s32 f1C0;
    s32 shots;
    u8 pad1C8[4];
    s32 timer;
} Vars;

typedef struct {
    vu0_q q;
} Point;

extern s32 timer_tick(s32 *);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_fading_ember(vu0_q *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern Moby *shot_1b1e_spawn(void *, vu0_q *, vu0_q *, s32, s32, f32, f32, void *, s32, s32, f32);
extern void moby_set_mode_level(Moby *, s32);
extern f32 difficulty_scale_value(f32);

/* The matrix of a muzzle's joint, and in out the muzzle's place. */
static __inline__ void find_muzzle(Moby *gun, const CarrierMuzzle *muzzle, vu0_q *m, vu0_q *out) {
    vu0_q slot[1];

    moby_joint_world_matrix(gun, muzzle->joint, m);
    *out = slot[0] = vu0_turn4(muzzle->offset, m);
}

/* Puts a vector times a factor into out. */
static __inline__ void put_scaled(vu0_q *out, vu0_q v, f32 scale) {
    *out = vu0_scale_xyz(v, vu0_float_x(scale));
}

/* v scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize_sum(&r, vu0_sum_own_ones(vu0_mul(r, r)));
    return r;
}

/* Fires one shot from a place along dir with a speed. */
static __inline__ void launch(Vars *vars, CarrierGunKind *kind, vu0_q *from, vu0_q dir, f32 speed) {
    vu0_q velocity;

    put_scaled(&velocity, dir, speed);
    shot_1b1e_spawn(vars->gun, from, &velocity, kind->f18, 0x808080, 0.3f, vars->scale * 0.104719765f, vars->target, vars->f16E, 10, 1.0f);
}

/* Sets the first three lanes of a vector in memory. */
static __inline__ void set_point(vu0_q *out, f32 x, f32 y, f32 z) {
    *out = vu0_set_xyz(*out, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
}

/* Fires a shot from each muzzle of a gun when its timer runs out, with a sound and a burst of smoke, and counts the shots of a round.
   at and way are read before they are set: only their w lanes, which nothing uses, come from there. */
void carrier_fire_guns(Moby *moby, Vars *vars) {
    CarrierGunKind *kind = vars->kind;
    CarrierMuzzle *muzzle;
    s32 i;

    if (kind->count == 0) {
        return;
    }
    muzzle = kind->muzzles;
    for (i = 0; i < kind->count; i++, muzzle++) {
        if (timer_tick(&vars->timer)) {
            vu0_q m[4];
            Point place;
            vu0_q at, way;
            vu0_q dir, step;
            f32 push;
            s32 j;

            find_muzzle(vars->gun, muzzle, m, &place.q);
            push = rand_range(-muzzle->spread, muzzle->spread) * vars->scale;
            dir = vu0_add_xyz(vu0_scale_xyz(m[0], vu0_float_x(push)), vu0_neg_xyz(m[1]));
            push = rand_range(-muzzle->spread, muzzle->spread) * vars->scale + muzzle->f24;
            dir = vu0_add_xyz(vu0_scale_xyz(m[2], vu0_float_x(push)), dir);
            dir = unit_of(dir);
            launch(vars, kind, &place.q, dir, difficulty_scale_value(muzzle->speed));
            if (vars->kind->sound >= 0) {
                sound_play_moby(vars->kind->sound, 0, vars->gun);
            }
            step = vu0_scale_xyz(dir, vu0_const_x(0x3E19999A));
            for (j = 0; j < 10; j++) {
                f32 x, y, z;
                f32 vx, vy, vz;
                s32 life;
                f32 size;

                x = vu0_lane_x(place.q);
                x += rand_range(-0.15f, 0.15f);
                y = vu0_lane_y(place.q);
                y += rand_range(-0.15f, 0.15f);
                z = vu0_lane_z(place.q);
                z += rand_range(-0.15f, 0.15f);
                set_point(&at, x, y, z);
                vx = vec_x(step);
                vx *= rand_range(0.85f, 1.15f);
                vy = vec_y(step);
                vy *= rand_range(0.85f, 1.15f);
                vz = vec_z(step);
                vz *= rand_range(0.85f, 1.15f);
                set_point(&way, vx, vy, vz);
                life = rand_range_signed(1.0f, 3.0f);
                size = rand_range(0.4f, 0.8f) * 210000.0f;
                at = vu0_sub_xyz(at, way);
                particle_spawn_fading_ember(&at, &way, 6, 0x7F, 0x808080, life, size, 500.0f, 0.95f, 0.0f, 0.0f);
            }
            if (--vars->shots == 0) {
                vars->shots = -1;
                vars->f1C0 = rand_int(vars->f160, vars->f162);
                moby_set_mode_level(moby, 1);
            } else if (vars->shots < 0) {
                vars->shots = vars->f164 - 1;
            }
            if (vars->timer == 0) {
                vars->timer = vars->pause;
            }
        }
    }
}
