/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf11 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x2C];
    u8 *f2C;
} Textures;

extern Textures particle_texture_lists;
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern int camera_test_sphere(vu0_q, f32, f32 *);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void *particle_type_64_spawn(void *, void *, s32, f32, f32, f32, u32, u32, s32);
extern u32 func_00475688(u32, u32, f32);
extern u32 color_swap_channels_pal(u32, s32);
extern s32 rand_int_pal(s32, s32);
extern void particle_spawn_falling_spark(void *, void *, u32, u32, f32, s32, s32, s32, s32, s32);

/* Two ways to set a velocity: all four lanes, or without w. */
static __inline__ void set_velocity(vu0_q *v, f32 x, f32 y, f32 z) {
    *v = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void set_velocity_xyz(vu0_q *v, f32 x, f32 y, f32 z) {
    *v = vu0_set_xyz(*v, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
}

/* The new height of a point, stored through its address. */
static __inline__ void put_z(vu0_q *place, f32 z) {
    *place = vu0_set_z(*place, vu0_float_x(z));
}

/* A random speed, given per second, as a step of one tick. */
static __inline__ f32 random_step(f32 low, f32 high) {
    return rand_range_pal(low, high) * 0.020000001f;
}

/* The size of one puff. */
static __inline__ f32 random_size(void) {
    return rand_range_pal(31500.002f, 52500.0f);
}

/* Makes the water burst of a mine: droplets and puffs at the water height, fewer when it is far
   away and none when it is out of view. */
void mine_water_burst(u8 *moby) {
    f32 sc[2];
    vu0_q saved[2];
    vu0_q hit;
    vu0_q vel, pos, vel2, pos2;
    f32 water, radius, angle;
    vu0_q lanes;
    s32 vf15;
    s32 droplets, puffs;
    s32 i, j;
    u32 c1, c2;
    s32 cr, cg, cb;

    water = collision_ground_height(vu0_add_z(*(vu0_q *)(moby + 0x10), vu0_scalar(0x40600000)), 0, 0, 0.5f, 32.0f);
    if (camera_test_sphere(vu0_set_w(*(vu0_q *)(moby + 0x10), vu0_unit_r()), 64.0f, (f32 *)&hit) < 0) {
        return;
    }
    droplets = 100;
    puffs = 20;
    if (1024.0f <= ((f32 *)&hit)[0]) {
        droplets = 50;
        puffs = 5;
    }
    cr = 0x60;
    cg = 0x60;
    cb = 0x7F;
    for (i = 0; i < droplets; i++) {
        f32 x = rand_range_pal(-0.015000001f, 0.015000001f);
        f32 y = rand_range_pal(-0.015000001f, 0.015000001f);
        f32 z = rand_range_pal(0.080000006f, 0.32000002f);

        set_velocity(&vel, x, y, z);
        radius = rand_range_pal(0.0f, 0.35f);
        angle = rand_angle_pal();
        lanes = vu0_call_c60(angle, vf15);
        sc[0] = vec_x(lanes);
        sc[1] = vec_x(__builtin_prot3w(lanes));
        pos = vu0_set_xyz(pos, vu0_join(vu0_quad_floats(sc[1] * radius, sc[0] * radius), vu0_pair_const(0, 0)));
        pos = vu0_add_xyz(pos, *(vu0_q *)(moby + 0x10));
        pos = vu0_set_z(pos, vu0_float_x(water + 0.5f));
        vel = vu0_sub_z(vel, vu0_float_x(radius * 0.020000001f * 8.0f));
        particle_type_64_spawn(&pos, &vel, 0, rand_range_pal(0.35f, 1.25f), water, 0.008f,
                      (0x16 << 24) | (cb << 16) | (cg << 8) | cr, (cb << 16) | (cg << 8) | cr, 1);
    }
    for (j = 0; j < puffs; j++) {
        f32 x, y, z, size;
        s32 t;

        c1 = func_00475688(0x7F000000, (0x7F << 24) | (cb << 16) | (cg << 8) | cr, rand_range_pal(0.25f, 1.0f));
        c2 = func_00475688(0, ((cb / 2) << 16) | ((cg / 2) << 8) | (cr / 2), rand_range_pal(0.5f, 1.0f));
        x = rand_range_pal(-3.0f, 3.0f);
        y = rand_range_pal(-3.0f, 3.0f);
        z = rand_range_pal(0.080000006f, 0.28000003f);
        set_velocity_xyz(&vel2, x, y, z);
        vel2 = vu0_resize_copy_in(vel2, random_step(1.5f, 3.0f), saved);
        z = random_step(3.0f, 6.0f);
        pos2 = *(vu0_q *)(moby + 0x10);
        put_z(&vel2, z);
        put_z(&pos2, water);
        c1 = color_swap_channels_pal(c1, 0);
        c2 = color_swap_channels_pal(c2, 0);
        size = random_size();
        t = rand_int_pal(0x4B, 0x7D);
        particle_spawn_falling_spark(&pos2, &vel2, c1, c2, size, t, 1, particle_texture_lists.f2C[0], -1, 0);
    }
}
