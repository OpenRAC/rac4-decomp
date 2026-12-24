/* cflags: -G16 -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Moby;

typedef struct {
    u8 pad0[0x78];
    f32 f78;
    u8 pad7C[0xCC - 0x7C];
    f32 fCC;
    u8 padD0[0xE4 - 0xD0];
    f32 fE4;
} Data;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Times;

Times D_0021F320 = { 2, 10, 2 };
Times D_0021F330 = { 8, 10, 30 };
s32 D_0021F33C = 0x17;

extern s32 func_004756A8(s32, s32, f32);
extern s32 func_00472590(s32, s32);
extern f32 func_00472690(void);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern void func_00491AC0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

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

/* Throws up spray round a moby in the water; its speed, and the number of drops, grow with the depth value of the data.
 * position and velocity are read before they are set, as on the disc: only the w of position is left, and the w of velocity
 * is set last. */
void func_004869E0(Moby *moby, Data *data) {
    vu0_q position;
    vu0_q velocity;
    vu0_q change;
    f32 rise;
    f32 speed;
    s32 count;
    s32 i;

    data->fCC = data->fCC > 0.41666669f ? 0.41666669f : data->fCC;
    data->fCC = data->fCC < 0.10000001f ? 0.10000001f : data->fCC;
    rise = (data->fCC - 0.10000001f) * 60.0f;
    speed = rise * data->f78;
    count = func_004756A8(0, 6, speed);
    for (i = 0; i < count; i++) {
        s32 a = func_00472590(D_0021F320.f0, D_0021F330.f0);
        s32 b = func_00472590(D_0021F320.f4, D_0021F330.f4);
        s32 c = func_00472590(D_0021F320.f8, D_0021F330.f8);
        f32 angle = func_00472690();
        f32 rate;

        flat_direction(&position, angle, func_004725D8(0.0f, data->f78 * 0.5f));
        position = vu0_add_xyz(position, moby->f10);
        position = vu0_set_z(position, vu0_load_x(data->fE4));
        rate = (func_00472630(-0.15f, 0.15f) + 0.5f) * 0.016666668f;
        flat_direction(&velocity, angle, rate * speed);
        set_z(&velocity, vu0_float_x(func_004725D8(0.0f, data->fCC * 0.1f)));
        set_w(&velocity, func_004725D8(-0.05f, 0.05f) + 0.1f);
        change = vu0_scale_xyz(velocity, vu0_lit_x(0.1f));
        set_z(&change, vu0_lit_x(0.0f));
        set_w(&change, func_004725D8(-0.05f, 0.05f) + 0.35f);
        func_00491AC0(&position, &velocity, &change, 0x80505860, 0x20708080, a, b, c, D_0021F33C);
    }
}
