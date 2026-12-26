/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xBE - 0x20];
    u8 fBE;
} Moby;

typedef struct {
    u8 pad0000[0x2EF0];
    Moby *moby;
} Hero;

typedef struct {
    vu0_q vel;
    Moby *owner;
    f32 end_size;
    f32 start_size;
    u8 alpha;
    u8 damage;
    u8 spawn;
} Fire;

typedef struct {
    u8 type;
    u8 flags;
    u8 texture;
    u8 blend_mode;
    u32 color;
    u8 angle;
    u8 f9;
    s16 timer;
    f32 size;
    vu0_q pos;
    Fire fire;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern vu0_q vector_random_in_box(f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern Particle *particle_spawn_owner_puff(Moby *, vu0_q *, vu0_q *, u32, f32, s32, u8, u8, u8, f32, f32);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, void *);
extern void moby_damage_queue_hit_pal(Moby *, Moby *, s32, vu0_q, vu0_q, f32);
u8 flame_spin_step = 10;
s32 flame_smoke_chance = 7;
s32 flame_child_life_max = 0x14;
s32 flame_child_life_min = 10;
f32 flame_child_spread_degrees = 45.0f;
f32 flame_child_speed_scale = 0.4f;
f32 flame_child_size_scale = 0.5f;
extern s32 D_L00_00222390[2];
extern s32 D_00223220[2];
extern Moby *D_L01_00247900[];
extern Hero *hero_by_player[];

static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

/* 60 Hz frame count in 50 Hz frames, rounded. */
static __inline__ s32 frames(s32 n) {
    return (n * 5 + 2) / 6;
}

/* Moves and fades a flame: it bounces off its floor, sheds smoke and smaller flames, and burns the heroes it touches.
 * A smaller flame starts at a random offset: the position stored first is replaced by it. */
void particle_update_burning_flame(Particle *p) {
    Fire *fire;
    f32 rate, life_fraction, radius;
    u32 alpha;
    vu0_q vel;
    f32 floor_z, velocity_z;

    if (timer_tick_short(&p->timer)) {
        particle_free(p);
        return;
    }
    fire = &p->fire;
    p->angle += flame_spin_step;
    rate = vu0_lane_w(p->pos);
    life_fraction = p->timer * rate;
    alpha = (u8)(s32)(fire->alpha * life_fraction);
    p->color = (p->color & 0xFFFFFF) | (alpha << 24);
    p->size = fire->start_size + (fire->end_size - fire->start_size) * life_fraction;
    radius = p->size / 500000.0f;
    vel = fire->vel;
    floor_z = vec_w(vel);
    velocity_z = vec_z(vel);
    if (floor_z > 0.0f && velocity_z < 0.0f) {
        f32 floor = floor_z + radius;
        f32 rise = floor - velocity_z;

        if (velocity_z * 5.0f < rise) {
            fire->vel = vu0_set_z(vel, vu0_float_x(rise / 5.0f));
        }
        p->pos = vu0_add_xyz(p->pos, fire->vel);
        p->pos = max_z(p->pos, vu0_float_x(floor));
    } else {
        vu0_q step = fire->vel;

        p->pos = vu0_add_xyz(p->pos, step);
    }
    if (fire->spawn != 0 && rand_below_pal(fire->spawn) == 0) {
        Particle *child;

        if (rand_below_pal(flame_smoke_chance) == 0) {
            vu0_q up = vu0_join(vu0_pair_const_q(0, 0), vu0_z_and_zero(radius * 0.20000002f));

            child = particle_spawn_owner_puff(fire->owner, &p->pos, &up, ((s32)(life_fraction * 64.0f) << 24) | 0x202020, 0.0f, 0x21, 0, 0, 1, p->size, p->size * 0.8f);
            if (child != 0) {
                child->blend_mode = 0x44;
            }
        } else {
            vu0_q start, way;
            f32 speed, heading, yaw, pitch;
            s32 time;

            start = p->pos;
            start = vector_random_in_box(radius);
            speed = flame_child_speed_scale * 1.2f * radius;
            heading = math_atan2_pal(vec_x(fire->vel), vec_y(fire->vel));
            yaw = angle_add_pal(heading, rand_range_pal(-(flame_child_spread_degrees * 0.017453292f), flame_child_spread_degrees * 0.017453292f));
            pitch = math_atan2_pal(length_xy(fire->vel), vu0_lane_z(fire->vel));
            pitch = angle_add_pal(pitch, rand_range_pal(0.0f, flame_child_spread_degrees * 0.017453292f));
            way = vector_from_angles_pal(D_00223220, speed, yaw, pitch);
            time = rand_int_pal(frames(flame_child_life_min), frames(flame_child_life_max));
            child = particle_spawn_owner_puff(fire->owner, &start, &way, p->color, 0.0f, time, 0, 0, 0, p->size, p->size * flame_child_size_scale);
            if (child != 0) {
                child->texture = p->texture;
            }
        }
    }
    if (fire->damage != 0 && alpha >= 15) {
        s32 count = coll_test_sphere(&p->pos, radius, 1, fire->owner, 0);
        s32 i, j;

        for (i = 0; i < count; i++) {
            Hero *hero;
            Moby **hit = &D_L01_00247900[i];

            for (j = 0, hero = hero_by_player[0]; j < 10; j++, hero = hero_by_player[j]) {
                if (hero != 0 && *hit == hero->moby) {
                    moby_damage_queue_hit_pal(*hit, fire->owner, 1, (*hit)->pos, *(vu0_q *)D_L00_00222390, (f32)fire->damage);
                    fire->owner->fBE |= 4;
                }
            }
        }
    }
    p->pos = vu0_set_w(p->pos, vu0_w_float(rate));
}
