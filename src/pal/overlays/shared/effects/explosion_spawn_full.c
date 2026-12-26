/* cflags: @stackargs @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct { s32 v[6]; } ColourTable;
typedef struct {
    vu0_q v0;
    u8 pad10[8];
    u8 f18;
    u8 f19;
    u16 source_class;
    u8 pad1C[0x11];
} DamageEvent;
typedef struct {
    u8 pad0[0x20];
    f32 strength;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
} CameraShake;
typedef struct {
    u8 pad0[0x20];
    f32 f20;
    f32 f24;
    f32 f28;
    u8 pad2C[0x24];
} LightTemplate;
typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    vu0_q pos;
    u8 pad30[0x24];
    s32 f54;
} SoundInst;

extern f32 D_00222C88;
extern f32 D_00222C8C__pal;
extern s32 D_001721F4[];
extern vu0_q camera_position;
extern s32 D_00223AD0;
extern ColourTable D_003AD6B0;
extern ColourTable D_003AD6C8;
extern CameraShake D_00230380__pal;
extern LightTemplate explosion_sized_light_template;
extern LightTemplate D_003B7CB0;

extern void damage_record_init_level(void *, u8 *, s32, f32);
extern s32 coll_test_sphere(vu0_q *, s32, u8 *, DamageEvent *, f32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern s32 color_swap_channels_pal(s32, s32);
extern void particle_spawn_falling_spark(vu0_q *, vu0_q *, s32, s32, f32, s32, s32, s32, s32, s32);
extern u8 *particle_spawn_random_velocity(vu0_q *, vu0_q *, s32, s32, f32, s32, s32, f32, s32, s32);
extern void particle_spawn_animated_puff(vu0_q *, vu0_q *, s32, s32, s32, f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);
extern void explosion_dome_spawn(u8 *, vu0_q *, vu0_q *, f32, s32, u8, u8, u8, u8);
extern s32 view_classify_sphere(vu0_q *, f32);
extern s16 sound_play_moby_pal(s32, s32, u8 *);
extern SoundInst *sound_from_handle(s16);
extern u8 *explosion_light_spawn(LightTemplate *, vu0_q *, s32, vu0_q *);

/* The length of a vector. */
static __inline__ f32 length3(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt_r(vu0_reduce_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ void put(vu0_q *v, vu0_q from) {
    *v = from;
}

static __inline__ void raise(vu0_q *v, vu0_q by) {
    *v = vu0_add_z(*v, by);
}

void explosion_spawn_full(u8 *moby, vu0_q velocity, vu0_q *pos, s32 spark_count, s32 puff_count, s32 particle_count, s32 sound_id, s32 camera_effect, s32 debris_count, s32 reduced, u8 colour_swap, s32 damage_flags, f32 damage_radius, f32 damage, f32 dome_size, f32 white_dome_size, f32 inner_dome_min_distance, f32 scale, f32 light_size) STACK_ARGS;

/* Spawns an explosion at pos (or at the moby; velocity is not read): area damage, sparks,
   debris, puffs, particles, domes, a camera shake, a sound and a light. Detail is reduced under
   load. */
void explosion_spawn_full(u8 *moby, vu0_q velocity, vu0_q *pos, s32 spark_count, s32 puff_count, s32 particle_count, s32 sound_id, s32 camera_effect,
                       s32 debris_count, s32 reduced, u8 colour_swap, s32 damage_flags, f32 damage_radius, f32 damage, f32 dome_size, f32 white_dome_size,
                       f32 inner_dome_min_distance, f32 scale, f32 light_size) {
    vu0_q zero;
    vu0_q gap;
    f32 camera_distance;
    f32 fade;
    f32 load;
    f32 puff_reach;
    s32 n;
    s32 spark, puff, particle;

    load = D_00222C8C__pal + D_00222C88;
    zero = vu0_join(vu0_pair_const_q(0, 0), vu0_z_and_zero(scale * 0.16000001f));
    if (reduced == -1) {
        if (1.7f < load) {
            reduced = 1;
        }
    }
    if (!(D_001721F4[0] < 3)) {
        reduced = 1;
    }
    if (pos == 0) {
        if (moby == 0) {
            return;
        }
        pos = (vu0_q *)(moby + 0x10);
    }

    if (0.0f < damage_radius) {
        { /* a block inside the block: only then do the loops get the stack slot of ev again */
            DamageEvent ev;

            damage_record_init_level(&ev, moby, damage_flags, damage);
            ev.f18 = 2;
            ev.f19 = 1;
            ev.source_class = *(u16 *)(moby + 0xBC);
            coll_test_sphere(pos, 0x1000, moby, &ev, damage_radius);
        }
    }

    for (spark = 0; spark < spark_count; spark++) {
        vu0_q vel;
        f32 a, b, c;
        s32 c0, c1, life;
        a = rand_range_pal(0.2617994f, 1.3962634f);
        b = rand_angle_pal();
        c = rand_range_pal(7.0f, 10.5f) * 0.020000001f;
        put(&vel, vector_from_angles_pal(&D_00223AD0, scale * c, b, a));
        raise(&vel, vu0_lit_x(0.060000002f));
        c0 = color_swap_channels_pal(0x4F007FFF, colour_swap);
        c1 = color_swap_channels_pal(0x1F00007F, colour_swap);
        life = rand_int_pal(0x32, 0x64) - reduced * 10;
        particle_spawn_falling_spark(pos, &vel, c0, c1, scale * 40000.0f, life, 1, -1, -1, 0);
    }
    puff_reach = puff_count;

    put(&gap, vu0_sub_xyz(camera_position, *pos));
    camera_distance = length3(gap);

    if (debris_count != 0) {
        vu0_q v;
        vu0_q rnd;
        f32 rx, ry, rz;
        s32 j;
        rx = rand_range_pal(-1.0f, 1.0f);
        ry = rand_range_pal(-1.0f, 1.0f);
        rz = rand_range_pal(-1.0f, 1.0f);
        v = vu0_join(vu0_quad_floats(rx, ry), vu0_z_and_zero(rz));
        if (camera_distance < 14.0f) {
            gap = vu0_add_z(gap, vu0_float_x(camera_distance * 0.5f));
            v = vu0_resize_copy(v, camera_distance / 5.0f * 0.020000001f);
            gap = vu0_resize_copy(gap, (camera_distance + camera_distance) * 0.020000001f);
            v = vu0_add_xyz(v, gap);
            v = vector_limit_length(v, 0.20000002f);
            func_00414308(pos, &v, rand_int_pal(0x32, 0x4b), 0, 0, 0);
        }
        debris_count--;
        for (j = 0; j < debris_count; j++) {
            f32 a, b, c;
            s32 k;
            k = 0;
            a = rand_range_pal(0.2617994f, 1.3089969f);
            b = rand_angle_pal();
            c = rand_range_pal(7.0f, 10.5f) * 0.020000001f;
            put(&rnd, vector_from_angles_pal(&D_00223AD0, scale * c, b, a));
            raise(&rnd, vu0_lit_x(0.040000003f));
            if (j % 3 == 0) {
                k = 1;
            }
            func_00414308(pos, &rnd, rand_int_pal(0x32, 0x4b), k, 0, 0);
        }
    }

    n = puff_count;
    if (camera_distance < puff_reach * 2.0f) {
        n = (s32)camera_distance / 2;
    }
    fade = 0.0f;
    if (camera_distance < 7.0f) {
        fade = 7.0f - camera_distance;
    }
    for (puff = 0; puff < n; puff++) {
        ColourTable tabA;
        ColourTable tabB;
        f32 a, b;
        f32 size;
        s32 c0, c1, life, life2;
        a = rand_range_pal(8.0f, 10.0f) * 0.020000001f;
        size = 400000.0f;
        tabA = D_003AD6B0;
        tabB = D_003AD6C8;
        b = scale * size;
        a -= fade * 0.020000001f;
        c0 = color_swap_channels_pal(tabA.v[rand_below_pal(6)], colour_swap);
        a *= scale;
        c1 = color_swap_channels_pal(tabB.v[rand_below_pal(6)], colour_swap);
        life = rand_int_pal(0xc, 0x11) - reduced * 3;
        particle_spawn_random_velocity(pos, &zero, c0, c1, b, life, rand_int_pal(0x19, 0x25) - reduced * 5, a, 0, 0);
        life2 = rand_int_pal(4, 0x8) - reduced * 2;
        particle_spawn_random_velocity(pos, &zero, 0x7FFFFFFF, 0xFFFFFF, b, life2, rand_int_pal(0xc, 0x11) - reduced * 3,
                      a * 0.5f, 0, 0);
    }

    for (particle = 0; particle < particle_count; particle++) {
        ColourTable tabA;
        ColourTable tabB;
        vu0_q vel;
        f32 rx, ry, rz, c;
        s32 c0, c1, life;
        tabA = D_003AD6B0;
        tabB = D_003AD6C8;
        rx = rand_range_pal(-1.0f, 1.0f);
        ry = rand_range_pal(-1.0f, 1.0f);
        rz = rand_range_pal(-1.0f, 1.0f);
        vel = vu0_join(vu0_quad_floats(rx, ry), vu0_z_and_zero(rz));
        c = rand_range_pal(0.0f, 3.0f) * 0.020000001f;
        put(&vel, vu0_resize_copy(vel, scale * c));
        c0 = color_swap_channels_pal(tabA.v[rand_below_pal(6)], colour_swap);
        c1 = color_swap_channels_pal(tabB.v[rand_below_pal(6)], colour_swap);
        life = rand_int_pal(0x19, 0x25) - reduced * 5;
        particle_spawn_animated_puff(pos, &vel, c0, c1, life, 200000.0f);
    }

    if (moby != 0 && 0.0f < dome_size) {
        u8 r0 = 0x96;
        u8 g0 = 0x96;
        u8 b0 = 0x96;
        s32 r1 = 0x7F;
        s32 g1 = 0x7F;
        u8 b1 = 0;
        if (colour_swap != 0) {
            if (!(colour_swap & 4)) {
                r0 = 0x46;
                b0 = 0x46;
                r1 = 0x3c;
            } else {
                r0 = 0x23;
                g0 = 0;
                b0 = 0xFA;
                r1 = 0x20;
                g1 = 0;
                b1 = 0x64;
            }
        }
        if (D_00222C88 < 0.95f && inner_dome_min_distance < camera_distance) {
            explosion_dome_spawn(moby, pos, &zero, dome_size, 0xd, r0, g0, b0, 0x20);
            explosion_dome_spawn(moby, pos, &zero, dome_size, 0x12, r1, g1, b1 + 0x50, 0x20);
        }
        explosion_dome_spawn(moby, pos, &zero, dome_size, 0x19, r1, g1, b1, 0x30);
    }
    if (moby != 0 && 0.0f < white_dome_size) {
        explosion_dome_spawn(moby, pos, &zero, white_dome_size, 0x16, 0xFF, 0xFF, 0xFF, 0x20);
    }

    if (camera_effect != 0) {
        vu0_q p;
        p = *pos;
        p = vu0_set_w(p, vu0_w_const(0x4000));
        if (view_classify_sphere(&p, 10.0f) != -1) {
            CameraShake *cam = &D_00230380__pal;
            if (camera_distance < 20.0f) {
                cam->strength = 0.4f - camera_distance * 0.0175f;
            } else {
                cam->strength = 0.050000012f;
            }
            D_00230380__pal.f28 = 0x15;
            D_00230380__pal.f2C = 0;
        }
    }

    if (moby != 0 && sound_id != -1) {
        SoundInst *inst = sound_from_handle(sound_play_moby_pal(sound_id, 0, moby));
        if (inst != 0) {
            inst->pos = *pos;
            inst->f54 = 0;
            inst->f1C = 0;
        }
    }

    if (light_size != 0.0f && reduced == 0) {
        vu0_q p;
        p = *pos;
        p = vu0_set_w(p, vu0_w_float(light_size));
        if (view_classify_sphere(&p, 100.0f) != -1) {
            if (0.0f < light_size) {
                explosion_sized_light_template.f24 = light_size;
                explosion_sized_light_template.f28 = light_size;
                explosion_sized_light_template.f20 = light_size;
            } else {
                explosion_sized_light_template.f24 = 15.0f;
                explosion_sized_light_template.f28 = 15.0f;
                explosion_sized_light_template.f20 = 15.0f;
            }
            if (colour_swap != 0) {
                explosion_light_spawn(&D_003B7CB0, pos, 0, 0);
            } else {
                explosion_light_spawn(&explosion_sized_light_template, pos, 0, 0);
            }
        }
    }
}
