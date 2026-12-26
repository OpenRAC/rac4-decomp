/* cflags: -G16 -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x78];
    f32 f78;
    u8 pad7C[0xCC - 0x7C];
    f32 landing_impact;
    u8 padD0[0xE4 - 0xD0];
    f32 ground_z;
} Data;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Times;

Times moby_landing_dust_min_times = { 2, 10, 2 };
Times moby_landing_dust_max_times = { 8, 10, 30 };
s32 moby_landing_dust_texture = 0x17;

extern s32 lerp_int(s32, s32, f32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_angle_pal(void);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern void particle_spawn_blended(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

static __inline__ void flat_direction(vu0_q *direction, f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    *direction = vu0_set_xyz(*direction, vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0)));
}

static __inline__ void set_z(vu0_q *v, vu0_q z) {
    *v = vu0_set_z(*v, z);
}

static __inline__ void set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_w_float(w));
}

/* Spawns particles in a ring around a moby at ground height, probably landing dust; their number
   and speed grow with the landing impact, which is clamped first. position and velocity are read
   before they are set: only the w of position is left over, and the w of velocity is set last. */
void func_00487448(Moby *moby, Data *motion) {
    vu0_q position;
    vu0_q velocity;
    vu0_q change;
    f32 impact;
    f32 speed;
    s32 count;
    s32 i;

    motion->landing_impact = motion->landing_impact > 0.50000006f ? 0.50000006f : motion->landing_impact;
    motion->landing_impact = motion->landing_impact < 0.120000005f ? 0.120000005f : motion->landing_impact;
    impact = (motion->landing_impact - 0.120000005f) * 50.333332f;
    speed = impact * motion->f78;
    count = lerp_int(0, 6, speed);
    for (i = 0; i < count; i++) {
        s32 a = (rand_int_pal(moby_landing_dust_min_times.f0, moby_landing_dust_max_times.f0) * 5 + 2) / 6;
        s32 b = (rand_int_pal(moby_landing_dust_min_times.f4, moby_landing_dust_max_times.f4) * 5 + 2) / 6;
        s32 c = (rand_int_pal(moby_landing_dust_min_times.f8, moby_landing_dust_max_times.f8) * 5 + 2) / 6;
        f32 angle = rand_angle_pal();
        f32 rate;

        flat_direction(&position, angle, rand_range_pal(0.0f, motion->f78 * 0.5f));
        position = vu0_add_xyz(position, moby->position);
        position = vu0_set_z(position, vu0_load_x(motion->ground_z));
        rate = (rand_range_signed_pal(-0.15f, 0.15f) + 0.5f) * 0.020000001f;
        flat_direction(&velocity, angle, rate * speed);
        set_z(&velocity, vu0_float_x(rand_range_pal(0.0f, motion->landing_impact * 0.1f)));
        set_w(&velocity, rand_range_pal(-0.05f, 0.05f) + 0.1f);
        change = vu0_scale_xyz(velocity, vu0_lit_x(0.1f));
        set_z(&change, vu0_lit_x(0.0f));
        set_w(&change, rand_range_pal(-0.05f, 0.05f) + 0.35f);
        particle_spawn_blended(&position, &velocity, &change, 0x80505860, 0x20708080, a, b, c, moby_landing_dust_texture);
    }
}
