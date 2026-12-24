/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf11 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x2C];
    u8 *f2C;
} Textures;

extern Textures D_00270918;
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern int func_0047BDC0(vu0_q, f32, f32 *);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern void *func_004934F8(void *, void *, s32, f32, f32, f32, u32, u32, s32);
extern u32 func_00474DB0(u32, u32, f32);
extern u32 func_00476518(u32, s32);
extern s32 func_00472590(s32, s32);
extern void func_00491FC8(void *, void *, u32, u32, f32, s32, s32, s32, s32, s32);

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
    return func_004725D8(low, high) * 0.016666668f;
}

/* The size of one puff. */
static __inline__ f32 random_size(void) {
    return func_004725D8(31500.002f, 52500.0f);
}

/* The water burst of a shot: droplets and puffs at the water height, fewer when it is far away and none when it is
 * out of view. pos and vel2 are read before they are set, as on the disc: only their w is left. */
void func_0041AFC0(u8 *moby) {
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

    water = func_00473FE8(vu0_add_z(*(vu0_q *)(moby + 0x10), vu0_scalar(0x40600000)), 0, 0, 0.5f, 32.0f);
    if (func_0047BDC0(vu0_set_w(*(vu0_q *)(moby + 0x10), vu0_unit_r()), 64.0f, (f32 *)&hit) < 0) {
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
        f32 x = func_004725D8(-0.012500001f, 0.012500001f);
        f32 y = func_004725D8(-0.012500001f, 0.012500001f);
        f32 z = func_004725D8(0.06666667f, 0.26666668f);

        set_velocity(&vel, x, y, z);
        radius = func_004725D8(0.0f, 0.35f);
        angle = func_00472690();
        lanes = vu0_call_c60(angle, vf15);
        sc[0] = vec_x(lanes);
        sc[1] = vec_x(__builtin_prot3w(lanes));
        pos = vu0_set_xyz(pos, vu0_join(vu0_quad_floats(sc[1] * radius, sc[0] * radius), vu0_pair_const(0, 0)));
        pos = vu0_add_xyz(pos, *(vu0_q *)(moby + 0x10));
        pos = vu0_set_z(pos, vu0_float_x(water + 0.5f));
        vel = vu0_sub_z(vel, vu0_float_x(radius * 0.016666668f * 8.0f));
        func_004934F8(&pos, &vel, 0, func_004725D8(0.35f, 1.25f), water, 0.0055555557f,
                      (0x16 << 24) | (cb << 16) | (cg << 8) | cr, (cb << 16) | (cg << 8) | cr, 1);
    }
    for (j = 0; j < puffs; j++) {
        f32 x, y, z, size;
        s32 t;

        c1 = func_00474DB0(0x7F000000, (0x7F << 24) | (cb << 16) | (cg << 8) | cr, func_004725D8(0.25f, 1.0f));
        c2 = func_00474DB0(0, ((cb / 2) << 16) | ((cg / 2) << 8) | (cr / 2), func_004725D8(0.5f, 1.0f));
        x = func_004725D8(-3.0f, 3.0f);
        y = func_004725D8(-3.0f, 3.0f);
        z = func_004725D8(0.06666667f, 0.23333335f);
        set_velocity_xyz(&vel2, x, y, z);
        vel2 = vu0_resize_copy_in(vel2, random_step(1.5f, 3.0f), saved);
        z = random_step(3.0f, 6.0f);
        pos2 = *(vu0_q *)(moby + 0x10);
        put_z(&vel2, z);
        put_z(&pos2, water);
        c1 = func_00476518(c1, 0);
        c2 = func_00476518(c2, 0);
        size = random_size();
        t = func_00472590(0x5A, 0x96);
        func_00491FC8(&pos2, &vel2, c1, c2, size, t, 1, D_00270918.f2C[0], -1, 0);
    }
}
