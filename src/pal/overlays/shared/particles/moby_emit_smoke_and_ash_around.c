/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

extern s32 D_L00_00222390[2];
extern u8 *particle_texture_table[];
extern f32 rand_range_pal(f32, f32);
extern f64 func_00131918(f32);
extern s32 func_001313B8(f64, f64);
extern f64 func_00130E28(f64, f64);
extern f64 func_00130E90(f64, f64);
extern s32 func_001314C0(f64);
extern s32 rand_int_pal(s32, s32);
extern void particle_spawn_growing(vu0_q *, vu0_q *, s32, s32, s32, f32);
extern u8 *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);

static __inline__ void set_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

static __inline__ void set_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

static __inline__ void set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_w_float(w));
}

static __inline__ void add_to_x(vu0_q *v, f32 x) {
    *v = vu0_add_x(*v, vu0_float_x(x));
}

static __inline__ void add_to_y(vu0_q *v, f32 y) {
    *v = vu0_add_y(*v, vu0_float_x(y));
}

/* The vector (x, y, z, 0). */
static __inline__ vu0_q point(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_xy(x, y), vu0_z_float_q(z));
}

static __inline__ vu0_q copy_xyz(vu0_q v) {
    return point(vec_x(v), vec_y(v), vec_z(v));
}

/* Now and then gives off wisps of smoke from random points around a moby, which live longer the
   farther from its middle they start, and flakes of ash above it; chance (0 to 1) makes two of
   each more likely. The first velocity is read before it is set, as on the disc: its lanes are
   then replaced one by one. */
void moby_emit_smoke_and_ash_around(Moby *moby, f32 chance) {
    s32 count;
    s32 i;
    s32 j;

    chance = chance < 1.0f ? chance : 1.0f;
    chance = chance > 0.0f ? chance : 0.0f;
    count = rand_range_pal(0.0f, 1.0f) < chance ? 2 : 1;
    for (i = 0; i < count; i++) {
        vu0_q position = copy_xyz(moby->position);
        vu0_q velocity;
        f32 x = rand_range_pal(-0.7f, 0.7f);
        f32 y = rand_range_pal(-0.7f, 0.7f);
        f32 size;
        s32 life;
        s32 frames;
        f64 offset_product;

        add_to_x(&position, x);
        add_to_y(&position, y);
        position = vu0_add_z_lit(position, 1.0f);
        set_x(&velocity, rand_range_pal(-0.004f, 0.004f));
        set_y(&velocity, rand_range_pal(-0.004f, 0.004f));
        set_z(&velocity, rand_range_pal(0.004f, 0.016f));
        set_w(&velocity, rand_range_pal(0.075f, 0.125f));
        size = rand_range_pal(1.0f, 2.0f) * 210000.0f;
        life = rand_int_pal(40, 80);
        offset_product = func_00131918(x * y);
        if (func_001313B8(offset_product, 0.0) < 0) {
            offset_product = func_00130E28(0.0, offset_product);
        }
        frames = life + func_001314C0(func_00130E90(func_00130E28(0.5, offset_product), 100.0));
        particle_spawn_growing(&position, &velocity, 0x60202020, 0x101010, (frames * 5 + 2) / 6, size);
    }
    count = rand_range_pal(0.0f, 1.0f) < chance ? 2 : 1;
    for (j = 0; j < count; j++) {
        vu0_q position = copy_xyz(moby->position);
        vu0_q velocity;
        u8 *particle;

        add_to_x(&position, rand_range_pal(-0.7f, 0.7f));
        add_to_y(&position, rand_range_pal(-0.7f, 0.7f));
        position = vu0_add_z_lit(position, 0.85f);
        velocity = *(vu0_q *)D_L00_00222390;
        set_z(&velocity, rand_range_pal(0.02f, 0.04f));
        particle = particle_spawn_drifting_smoke(&position, 0.0f, 0.95f, 0.99f, 105000.0f, 1, &velocity, 0x307F7F7F, 0);
        if (particle != 0) {
            particle[2] = particle_texture_table[0x5B][0];
        }
    }
}
