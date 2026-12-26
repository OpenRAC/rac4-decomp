/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0xC];
    f32 scale;
    u8 pad10[0xC];
    s16 show_dome;
    u8 pad1E[2];
    s32 n20;
    s32 n24;
    s32 n28;
    u8 pad2C[0x40 - 0x2C];
    s32 first_flame_color;
    s32 second_flame_color;
    s32 first_puff_color;
    s32 first_halo_color;
    s32 second_puff_color;
    s32 third_puff_color;
    u8 pad58[4];
    s32 dome_color;
    u8 pad60[0x6C - 0x60];
    f32 damage;
} ExplosionVars;

typedef struct {
    vu0_q pos;
    u8 pad10[0x460];
} Type2;

typedef struct {
    u8 pad0[0x20];
    f32 x, y, z, w;
} Type3;

extern u8 *particle_spawn_falling_flame(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *particle_spawn_falling_puff_pal(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern void func_00414128__pal(f32, u8 *, vu0_q *, vu0_q *, s32, u8, u8, u8, u8);
extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern void explosion_light_spawn(Type3 *, vu0_q *, s32, s32);
extern void explosion_apply_area_damage(u8 *, f32);
typedef struct {
    u8 *p[92];
    u8 *x170;
} ParticleTextureLists;
typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Type5;
extern ParticleTextureLists particle_texture_lists;
extern u8 *D_00270B88[];
extern Type2 cameras[];
extern s32 current_view;
typedef struct {
    s32 index;
} JitterState;
JitterState explosion_jitter_index = { 0 };
extern f32 explosion_jitter_offsets[];
extern Type3 explosion_light_settings;
extern u8 D_00221388;

static __inline__ vu0_q set_lane_x(vu0_q v, vu0_q x) {
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q set_lane_y(vu0_q v, vu0_q y) {
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(y));
    return v;
}

static __inline__ vu0_q copy_xyz(vu0_q v, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(s));
    return v;
}

static __inline__ f32 jitter(void) {
    explosion_jitter_index.index = (explosion_jitter_index.index + 1) % 44;
    return explosion_jitter_offsets[explosion_jitter_index.index];
}

static __inline__ void copy_xyz_to(vu0_q *v, vu0_q s) {
    *v = copy_xyz(*v, s);
}

static __inline__ void add_to(vu0_q *v, const vu0_q *by) {
    *v = vu0_add_xyz(*v, *by);
}

static __inline__ void set_vector(vu0_q *v, vu0_q value) {
    *v = value;
}

/* Spawns an explosion's first effects: flame and spark particles, a shockwave dome, a light and area damage. */
void explosion_spawn_effects(u8 *moby, void *up, vu0_q *drift, f32 light_size) {
    ExplosionVars *vars = *(ExplosionVars **)(moby + 0xAC);
    u8 *particle;
    f32 view_yaw;
    f32 size_small;
    f32 size_large;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 t;
    s32 vf15;
    f32 sc[2];

    size_small = vars->scale * 3.0f * 210000.0f;
    size_large = vars->scale * 4.5f * 210000.0f;
    particle = particle_spawn_falling_flame((vu0_q *)(moby + 0x10), drift, 0x19, vars->first_flame_color, 0, 0x64, 0, size_small, size_large, 0.0f, 0);
    if (particle != 0) {
        particle[2] = D_00270B88[0][0];
    }
    particle = particle_spawn_falling_flame((vu0_q *)(moby + 0x10), drift, 0x19, vars->second_flame_color, 0, 0x64, 0, size_small, size_large, 0.0f, 0);
    if (particle != 0) {
        particle[2] = D_00270B88[0][0];
    }
    for (i = 0; i < 2; i++) {
        particle = particle_spawn_falling_flame((vu0_q *)(moby + 0x10), drift, 0x19, vars->first_flame_color, 0, 0x7F, 0, size_small, size_large, 0.0f, 0);
        if (particle != 0) {
            particle[2] = particle_texture_lists.x170[5];
        }
    }
    for (j = 0; j < 2; j++) {
        particle = particle_spawn_falling_flame((vu0_q *)(moby + 0x10), drift, 0x19, vars->first_flame_color, 0, 0x7F, 0, size_small, size_large, 0.0f, 0);
        if (particle != 0) {
            particle[2] = particle_texture_lists.x170[6];
        }
    }
    {
        vu0_q self = *(vu0_q *)(moby + 0x10);
        vu0_q camera = cameras[current_view].pos;
        view_yaw = math_atan2_pal(vec_x(camera) - vec_x(self), vec_y(camera) - vec_y(self));
    }
    for (k = 0; k < vars->n20; k++) {
        vu0_q velocity;
        vu0_q position;
        vu0_q offset;
        s32 n;
        f32 a;
        f32 b;
        f32 c;
        f32 len;

        n = (s32)rand_range_signed_pal(2.0f, 5.0f);
        offset = set_lane_x(offset, vu0_float_x(jitter() * 0.1f * vars->scale));
        offset = set_lane_y(offset, vu0_float_x(jitter() * 0.1f * vars->scale));
        offset = vu0_set_z(offset, vu0_float_x(jitter() * 0.1f * vars->scale));
        position = vu0_add_xyz(((Type5 *)moby)->pos, offset);
        a = rand_range_pal(0.6f, 1.0f) * vars->scale;
        b = rand_range_pal(9.0f, 12.0f) * vars->scale;
        c = angle_add_pal(view_yaw, rand_range_signed_pal(0.0f, 1.3962634f));
        {
            len = b * 0.020000001f;
            vu0_sin_cos(c, sc, vf15);
            copy_xyz_to(&velocity, vu0_pack(vu0_pair_floats(sc[1] * len, sc[0] * len), vu0_pair_const(0, 0)));
        }
        b = rand_range_pal(0.0f, 12.0f) * vars->scale;
        velocity = vu0_set_z(velocity, vu0_float_x(b * 0.020000001f));
        velocity = vu0_add_xyz(velocity, *drift);
        particle_spawn_falling_puff_pal(&position, &velocity, (rand_int_pal(30, 50) * 5 + 2) / 6, vars->first_puff_color, n, 0x7F, 0x7F,
                      a * 210000.0f, vars->scale * 0.01f * 210000.0f, 0.00584f, 1);
        {
            u8 *q;
            n *= -2;
            q = particle_spawn_falling_puff_pal(&position, &velocity, (rand_int_pal(30, 50) * 5 + 2) / 6, vars->first_halo_color, n, 0x30, 0x30,
                              (a *= 6.0f) * 210000.0f, vars->scale * 0.02f * 210000.0f, 0.00584f, 0);
            if (q != 0) {
                q[2] = particle_texture_lists.p[53][0];
            }
        }
    }
    for (m = 0; m < vars->n24; m++) {
        vu0_q velocity;
        vu0_q position;
        vu0_q offset;
        s32 n;
        f32 a;
        f32 b;
        f32 c;
        f32 len;

        n = (s32)rand_range_signed_pal(2.0f, 5.0f);
        offset = set_lane_x(offset, vu0_float_x(jitter() * 0.1f * vars->scale));
        offset = set_lane_y(offset, vu0_float_x(jitter() * 0.1f * vars->scale));
        offset = vu0_set_z(offset, vu0_float_x(jitter() * 0.1f * vars->scale));
        position = vu0_add_xyz(((Type5 *)moby)->pos, offset);
        a = rand_range_pal(0.75f, 1.5f) * vars->scale;
        b = rand_range_pal(9.0f, 12.0f) * vars->scale;
        c = angle_add_pal(view_yaw, rand_range_signed_pal(0.0f, 1.3962634f));
        {
            len = b * 0.020000001f;
            vu0_sin_cos(c, sc, vf15);
            copy_xyz_to(&velocity, vu0_pack(vu0_pair_floats(sc[1] * len, sc[0] * len), vu0_pair_const(0, 0)));
        }
        b = rand_range_pal(0.0f, 12.0f) * vars->scale;
        velocity = vu0_set_z(velocity, vu0_float_x(b * 0.020000001f));
        velocity = vu0_add_xyz(velocity, *drift);
        particle_spawn_falling_puff_pal(&position, &velocity, (rand_int_pal(30, 50) * 5 + 2) / 6, vars->second_puff_color, n, 0x7F, 0x7F,
                      a * 210000.0f, vars->scale * 0.01f * 210000.0f, 0.00584f, 5);
    }
    for (t = 0; t < vars->n28; t++) {
        vu0_q velocity;
        vu0_q position;
        vu0_q offset;
        s32 n;
        f32 a;
        f32 b;
        f32 c;
        f32 len;

        n = (s32)rand_range_signed_pal(2.0f, 5.0f);
        offset = set_lane_x(offset, vu0_float_x(jitter() * 0.1f * vars->scale));
        offset = set_lane_y(offset, vu0_float_x(jitter() * 0.1f * vars->scale));
        offset = vu0_set_z(offset, vu0_float_x(jitter() * 0.1f * vars->scale));
        position = vu0_add_xyz(((Type5 *)moby)->pos, offset);
        a = rand_range_pal(0.6f, 1.0f) * vars->scale;
        b = rand_range_pal(9.0f, 12.0f) * vars->scale;
        c = angle_add_pal(view_yaw, rand_range_signed_pal(0.0f, 1.3962634f));
        {
            len = b * 0.020000001f;
            vu0_sin_cos(c, sc, vf15);
            copy_xyz_to(&velocity, vu0_pack(vu0_pair_floats(sc[1] * len, sc[0] * len), vu0_pair_const(0, 0)));
        }
        b = rand_range_pal(0.0f, 12.0f) * vars->scale;
        velocity = vu0_set_z(velocity, vu0_float_x(b * 0.020000001f));
        velocity = vu0_add_xyz(velocity, *drift);
        particle_spawn_falling_puff_pal(&position, &velocity, (rand_int_pal(30, 50) * 5 + 2) / 6, vars->third_puff_color, n, 0x7F, 0x7F,
                      a * 210000.0f, vars->scale * 2100.0f, 0.00584f, 3);
    }
    if (vars->show_dome != 0) {
        vu0_q dome;
        s32 color;
        s32 c1;
        s32 c2;
        s32 c3;

        set_vector(&dome, vu0_join(vu0_pair_const(0, 0), vu0_z_and_zero(vars->scale * 8.0f * 0.020000001f)));
        add_to(&dome, drift);
        color = vars->dome_color;
        c2 = color >> 16;
        c1 = color >> 8;
        c3 = color >> 24;
        func_00414128__pal(vars->scale * 3.5f, moby, (vu0_q *)(moby + 0x10), &dome, 0xD, color & 0xFF, c1 & 0xFF, c2 & 0xFF, c3 & 0xFF);
    }
    if (0.0f < light_size) {
        if (effect_sphere_is_visible(&D_00221388, (vu0_q *)(moby + 0x10), 64.0f, light_size) != -1) {
            Type3 *light = &explosion_light_settings;
            light->y = light_size;
            light->z = light_size;
            light->x = light_size;
            explosion_light_spawn(&explosion_light_settings, (vu0_q *)(moby + 0x10), 0, 0);
        }
    }
    if (0.0f < vars->damage) {
        explosion_apply_area_damage(moby, vars->damage);
    }
}
