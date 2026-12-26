/* cflags: @stackargs @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 refraction_start_size, refraction_end_size, glow_fade_step, scale;
    s16 frames_left, total_frames, flash_frames, show_first_ring, show_refraction, show_screen_flash, show_dome, show_glow;
    s32 first_puff_count, second_puff_count, third_puff_count, smoke_puff_count;
    s16 spark_count, streak_count, pad34, h36;
    s32 parent;
    s16 show_second_ring, h3E;
    s32 first_flame_color, second_flame_color, first_puff_color, first_halo_color, second_puff_color, third_puff_color, smoke_color, dome_color, ring_color, damage_flags;
    f32 damage_radius, damage;
    void *owner;
    s32 ignored_moby;
    u8 pad78[8];
    vu0_q first_ring_direction, second_ring_direction;
} ExplosionVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xF];
    u8 b30;
    u8 pad31;
    u16 h32;
    u8 pad34[0x78];
    ExplosionVars *vars;
    u8 padB0[0x10];
    vu0_q m[3];
    u8 padF0[8];
    f32 yaw;
} Moby;

typedef struct {
    vu0_q pos;
    u8 pad10[0x380];
    u8 pad390[0xE0];
} Camera;

extern s32 current_view;
extern s32 D_00221388;
extern Camera cameras[];
extern Camera D_0022A110[];
extern vu0_q coll_hit_normal[];
extern Moby *moby_spawn_pal(s32, s32);
extern f32 rand_angle_pal(void);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern void platform_get_point_delta(Moby *, s32, vu0_q *, vu0_q *);
extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern void camera_shake_in_range(s32, f32, vu0_q, s32, f32, f32);
extern f32 fast_asin(f32);
extern s32 coll_sphere_push(vu0_q *, s32, s32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void explosion_spawn_effects(Moby *, vu0_q *, vu0_q *, f32);

/* A vector scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    r = v;
    vu0_normalize_r(&r);
    return r;
}

/* Stores a float through its address. */
static __inline__ void set_float(f32 *to, f32 value) {
    *to = value;
}

static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* The axes of an object from its front and an up direction. */
static __inline__ void look(vu0_q *axes, vu0_q front, vu0_q up) {
    vu0_q side = unit_of(cross(up, front));

    axes[0] = front;
    axes[1] = side;
    axes[2] = cross(front, side);
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Makes a color opaque that has no alpha. */
static __inline__ void make_opaque(ExplosionVars *vars) {
    if ((vars->ring_color & 0xFF000000) == 0) {
        vars->ring_color |= 0x80000000;
    }
}

/* The object that an effect belongs to: the given owner, or the effect itself. */
static __inline__ void *owner_of(void **owner, Moby *moby) {
    return *owner ? *owner : moby;
}

Moby *explosion_spawn(vu0_q pos, f32 scale, f32 light, s32 shake, s32 count0, s32 count1, s32 count2, s32 count3, s16 count4, s16 count5, f32 damage, f32 radius, s16 ring, s16 dome, s16 flash, s16 beam, s16 burst, s16 sparks, s32 flags, s32 platform, s32 color0, s32 color1, s32 color2, s32 color3, s32 color4, s32 color5, s32 color6, s32 color7, s32 color8, s16 variant, void *owner, s32 source, vu0_q drift) STACK_ARGS;

/* Spawns an explosion at a point and its first burst of effects. The arguments give particle counts, colors, damage and
 * which extras to show; near and in view it can also shake the camera. Returns the object, or 0 if none was free. */
Moby *explosion_spawn(vu0_q pos, f32 scale, f32 light, s32 shake, s32 count0, s32 count1, s32 count2, s32 count3, s16 count4,
                    s16 count5, f32 damage, f32 radius, s16 ring, s16 dome, s16 flash, s16 beam, s16 burst, s16 sparks,
                    s32 flags, s32 platform, s32 color0, s32 color1, s32 color2, s32 color3, s32 color4, s32 color5,
                    s32 color6, s32 color7, s32 color8, s16 variant, void *owner, s32 source, vu0_q drift) {
    Moby *moby;
    ExplosionVars *vars;
    vu0_q up, front, above;
    s32 visible;

    moby = moby_spawn_pal(0x13A1, 0xA0);
    if (moby != 0) {
        moby->state = 0;
        moby->b30 = 0xFF;
        moby->h32 = 0xFF;
        moby->pos = pos;
        vars = moby->vars;
        moby->pos = vu0_set_w_one(moby->pos);
        set_float(&moby->yaw, rand_angle_pal());
        front = vu0_sub_xyz(cameras[current_view].pos, moby->pos);
        front = unit_of(front);
        above = gravity_get_direction(moby->pos, 1);
        up = above;
        look(moby->m, front, above);
        vars->first_puff_count = count0;
        vars->second_puff_count = count1;
        vars->third_puff_count = count2;
        vars->smoke_puff_count = count3;
        vars->streak_count = count4;
        vars->show_dome = dome;
        vars->scale = scale;
        vars->spark_count = count5;
        vars->owner = owner_of(&owner, moby);
        vars->ignored_moby = source;
        vars->total_frames = vars->frames_left = 50;
        vars->refraction_start_size = scale * 2.0f;
        vars->refraction_end_size = scale * 4.0f;
        vars->parent = platform;
        vars->show_screen_flash = flash;
        vars->show_glow = beam;
        vars->show_refraction = ring;
        vars->show_first_ring = burst;
        vars->show_second_ring = sparks;
        vars->h3E = 7;
        vars->first_flame_color = color0;
        vars->second_flame_color = color1;
        vars->first_puff_color = color2;
        vars->first_halo_color = color3;
        vars->second_puff_color = color4;
        vars->third_puff_color = color5;
        vars->smoke_color = color6;
        vars->dome_color = color7;
        vars->ring_color = color8;
        vars->damage = damage;
        vars->damage_radius = radius;
        vars->damage_flags = flags;
        vars->h36 = variant;
        if (platform != 0) {
            platform_get_point_delta(moby, platform, &moby->pos, &drift);
        }
        visible = effect_sphere_is_visible(&D_00221388, &moby->pos, 128.0f, scale * 3.0f);
        if (visible != -1) {
            vars->flash_frames = 8;
            vars->glow_fade_step = 0.125f;
            if (shake != 0) {
                camera_shake_in_range(0x21, 0.075f, moby->pos, 0, 40.0f, 48.0f);
            }
            if (visible == 0) {
                vars->show_screen_flash = 0;
            }
            if (vars->show_refraction != 0) {
                vu0_q away = vu0_sub_xyz(moby->pos, cameras[current_view].pos);
                f32 angle;

                away = unit_of(away);
                angle = 1.5707964f - fast_asin(dot(away, D_0022A110[current_view].pos));

                vars->show_refraction = 0;
                if (angle < 0.4537856f) {
                    vars->show_refraction = 1;
                }
            }
        } else {
            vars->flash_frames = 0;
            vars->show_refraction = 0;
        }
        if (vars->show_first_ring != 0) {
            f32 one = 1.0f;

            if (coll_sphere_push(&moby->pos, 0x1004, 0, one)) {
                vars->first_ring_direction = coll_hit_normal[0];
                vars->first_ring_direction = unit_of(vars->first_ring_direction);
            } else {
                vector_random_speed_pal(&vars->first_ring_direction, one, 1.0f);
            }
            make_opaque(vars);
        }
        if (vars->show_second_ring != 0) {
            vector_random_speed_pal(&vars->second_ring_direction, 1.0f, 1.0f);
            make_opaque(vars);
        }
        explosion_spawn_effects(moby, &up, &drift, light);
    }
    return moby;
}
