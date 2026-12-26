/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    vu0_q velocity;
    vu0_q turn;
    s32 timer;
    s32 bounces;
    s32 life;
    s32 heavy;
    s32 trail;
} Shot;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Shot *shot;
    u8 padB0[0xBC - 0xB0];
    u16 cls;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 b[8];
} Options;

typedef struct {
    vu0_q start;
    vu0_q end;
    vu0_q velocity;
    Moby *moby;
    Options *options;
    s32 mode;
    f32 radius;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 material;
    s32 f58;
    s32 f5C;
} SweepParams;

typedef struct {
    vu0_q direction;
    Moby *moby;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 cls;
    f32 damage;
    s32 f20;
} DamageRecord;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[2];
    u8 fA;
    u8 fB;
} ParticleVars;

typedef struct {
    u8 pad0[0xA];
    s16 life;
    u8 padC[0x20 - 0xC];
    ParticleVars data;
} Smoke;

typedef struct {
    u8 pad0[0x10];
    f32 damage;
} WeaponLevel;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
} Hero;

typedef struct {
    f32 value;
} Setting;

typedef struct {
    s32 value;
} Time;

extern Options bouncing_shot_sweep_options_l05[];
extern s32 zero_vector[2];
extern vu0_q coll_hit_pushed_position[];
extern Hero *current_hero[2];
extern s32 D_0021E6E8[2];
extern s32 D_0021E6EC[2];
f32 D_00222028 = 0.45f;
Setting bouncing_shot_roll_radius_l05 = {0.4f};
f32 bouncing_shot_sweep_radius_l05 = 0.3f;
f32 bouncing_shot_heavy_scale_l05 = 1.6f;
f32 bouncing_shot_heavy_sweep_radius_l05 = 0.5f;
Setting bouncing_shot_roll_damping_l05 = {0.9f};
Time bouncing_shot_roll_frames_l05 = {0x1E};

extern vu0_q gravity_get_direction(vu0_q, s32);
extern s32 hero_held_class_id(s32);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern void projectile_path_follow_ground(s32, vu0_q *, s32, s32);
extern void projectile_offset_down(vu0_q *, vu0_q *, f32);
extern s32 timer_tick(s32 *);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern Smoke *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, void *, u32, s32);
extern s32 projectile_collide_bounce(SweepParams *, s32);
extern s32 surface_bounce_group(s32);
extern WeaponLevel *weapon_level_stats_get(s32, s32);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, DamageRecord *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern vu0_q moby_get_gravity_direction(Moby *, s32);
extern void canister_burst_l05(Moby *);
extern void moby_delete(Moby *);
extern void shadow_blob_add(Moby *, f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The quaternion of a turn around the unit axis at axis. */
static __inline__ vu0_q turn_of(const vu0_q *axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    vu0_q quat;

    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(quat) : "j"(*axis), "j"(lanes));
    return vu0_sub_y_w(quat, vu0_clear(), lanes);
}

/* Turns three axes by a quaternion. */
static __inline__ void turn_axes(vu0_q *basis, const vu0_q *turn) {
    s32 acc;

    basis[0] = vu0_spin_acc(basis[0], vu0_scale(*turn, vu0_root2_x()), acc);
    basis[1] = vu0_spin_acc(basis[1], vu0_scale(*turn, vu0_root2_x()), acc);
    basis[2] = vu0_spin_acc(basis[2], vu0_scale(*turn, vu0_root2_x()), acc);
}

/* The cross product a x b in xyz, written over old. */
static __inline__ vu0_q cross_over(vu0_q old, vu0_q a, vu0_q b) {
    s32 acc;

    return vu0_cross_acc(old, a, b, acc);
}

/* The unit vector at right angles to a and b. */
static __inline__ vu0_q side_of(const vu0_q *a, vu0_q b) {
    return unit_of(cross_over(*a, b, *a));
}

/* The dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The point the part t of the way from *a to *b. */
static __inline__ vu0_q between(const vu0_q *a, const vu0_q *b, f32 t) {
    return vu0_lerp_xyz(*a, *b, vu0_float_x(t));
}

/* Takes the part along a unit vector out of *v. */
static __inline__ void remove_part(vu0_q *v, vu0_q up) {
    vu0_q part = vu0_scale_xyz(up, vu0_float_x(dot(up, *v)));

    *v = vu0_sub_xyz(*v, part);
}

/* Scales *v to a length. */
static __inline__ void set_length(vu0_q *v, f32 length) {
    *v = vu0_resize_own_ones(v, length);
}

/* v with its w scaled by k. */
static __inline__ vu0_q scale_w(vu0_q v, vu0_q k) {
    __asm__("vmulx.w %0, %0, %1x" : "+j"(v) : "j"(k));
    return v;
}

/* Update of a bouncing shot: it flies under gravity with a trail of smoke, bounces, rolls after its fourth touch and
 * bursts when the roll timer ends, or at once when it hits a target or a surface that destroys it. State 2 removes it. */
void bouncing_shot_update_l05(Moby *moby) {
    Options options;
    SweepParams move;
    DamageRecord record;
    vu0_q puff;
    vu0_q normal, old, turn;
    Shot *shot = moby->shot;
    f32 size;

    normal = gravity_get_direction(moby->position, 1);
    if (hero_held_class_id(0)) {
        platform_carry_point(&moby->position, &moby->position, 0);
    }
    switch (moby->state) {
    case 0: {
        s32 hit, material;
        f32 radius, bounce;

        old = moby->position;
        moby->position = vu0_add_xyz(moby->position, shot->velocity);
        projectile_path_follow_ground(shot->trail, &shot->velocity, 0, 0);
        projectile_offset_down(&moby->position, &shot->velocity, 0.0040555559f);
        timer_tick(&shot->life);
        if (shot->life != 0) {
            s32 i;

            for (i = 0; i < 3; i++) {
                s32 spin, back;
                f32 size;
                Smoke *smoke;

                puff = between(&old, &moby->position, (f32)i * 0.3333f);
                spin = rand_below(6);
                back = rand_below(2);
                size = (f32)shot->life / 50.0f * 65000.0f + 10000.0f;
                smoke = particle_spawn_drifting_smoke(&puff, 0.025f, 1.0f, 1.0f, size, back ? -spin : spin,
                                      zero_vector, 0x80808080, 1);
                if (smoke != 0) {
                    ParticleVars *data;

                    smoke->life = 50;
                    data = &smoke->data;
                    data->f4 = 2;
                    data->fA = 0x7F;
                    data->fB = smoke->life;
                }
            }
        }
        options = bouncing_shot_sweep_options_l05[0];
        bounce = 1.5f;
        if ((f32)shot->bounces == 3.0f) {
            bounce = 0.0f;
        }
        radius = bouncing_shot_sweep_radius_l05;
        if (shot->heavy != 0) {
            radius = bouncing_shot_heavy_sweep_radius_l05;
        }
        move.start = old;
        move.end = moby->position;
        move.velocity = shot->velocity;
        move.moby = moby;
        move.options = &options;
        move.mode = 2;
        move.radius = radius;
        move.f40 = D_00222028;
        move.f44 = bounce;
        move.f48 = 0;
        move.f4C = 0;
        move.f58 = 0;
        hit = projectile_collide_bounce(&move, 0);
        material = surface_bounce_group(move.material);
        if (hit > 0 && (material == 1 || material == 2)) {
            canister_burst_l05(moby);
            moby_delete(moby);
            return;
        }
        moby->position = move.end;
        shot->velocity = move.velocity;
        turn_axes(moby->basis, &shot->turn);
        record.moby = moby;
        record.flags = 0x81800;
        record.damage = weapon_level_stats_get(4, 0)->damage;
        record.f20 = 1;
        record.direction = shot->velocity;
        record.direction = unit_of(record.direction);
        record.direction = vu0_set_w(record.direction, vu0_w_bits(0x45AFDF66));
        record.f18 = 3;
        record.f19 = 1;
        record.cls = moby->cls;
        if (coll_test_sphere(&moby->position, radius + 0.5f, 1, current_hero[0]->moby, &record)) {
            canister_burst_l05(moby);
            moby_delete(moby);
            return;
        }
        if (hit > 0) {
            f32 low;
            vu0_q axis;
            vu0_q flat = shot->velocity;

            flat = vu0_set_z(flat, vu0_lit_x(0.0f));
            axis = side_of(&flat, normal);
            low = 0.052359883f;
            shot->turn = turn_of(&axis, rand_range(low, 0.104719765f));
            sound_play_moby(1, 0, moby);
            if (++shot->bounces >= 4) {
                f32 rate = 0.052359883f;
                f32 speed;
                vu0_q up;

                moby->position = coll_hit_pushed_position[0];
                moby->state = 1;
                shot->timer = bouncing_shot_roll_frames_l05.value;
                speed = bouncing_shot_roll_radius_l05.value * rate;
                if (shot->heavy != 0) {
                    speed *= bouncing_shot_heavy_scale_l05;
                }
                up = moby_get_gravity_direction(moby, 1);
                remove_part(&shot->velocity, up);
                set_length(&shot->velocity, speed);
                shot->turn = axis;
                shot->turn = vu0_set_w(shot->turn, vu0_w_float(rate));
            }
        }
        break;
    }
    case 1:
        moby->position = vu0_add_xyz(moby->position, shot->velocity);
        turn = turn_of(&shot->turn, vec_w(shot->turn));
        turn_axes(moby->basis, &turn);
        shot->turn = scale_w(shot->turn, vu0_load_x(bouncing_shot_roll_damping_l05.value));
        shot->velocity = vu0_scale_xyz(shot->velocity, vu0_load_x(bouncing_shot_roll_damping_l05.value));
        if (timer_tick(&shot->timer)) {
            canister_burst_l05(moby);
            moby_delete(moby);
            return;
        }
        break;
    case 2:
        moby_delete(moby);
        return;
    }
    size = bouncing_shot_roll_radius_l05.value;
    if (shot->heavy != 0) {
        size *= bouncing_shot_heavy_scale_l05;
    }
    if (D_0021E6E8[0] == 0 && D_0021E6EC[0] == 0) {
        shadow_blob_add(moby, size, 0.0f);
    }
}
