/* Not matching yet: BYTES 33/1136 (15 words differ) (tools/try_func.py func_L01_004A6398 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x6AE];
    s16 f6AE;
} Vars;

typedef struct {
    f32 x, y, z, w;
    u8 pad10[0xAC - 0x10];
    Vars *fAC;
} Moby;

extern vu0_q D_00221CF0;
extern s32 D_00222A9C;
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern void func_00476F88(void *, s32, s32, s32);
extern s32 func_0047E4C8(void *, vu0_q *, s32, s32);
extern s32 func_L00_006093E8(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern void func_L01_004A5E38(Moby *);
extern vu0_q func_L01_004A88F8(Moby *, s32);

/* The distance of two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q weight, d;

    d = vu0_sub_xyz(a, b);
    weight = vu0_ones();
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(d, d), weight), saved));
}

static __inline__ void set_weight(vu0_q *out, const vu0_q *v, vu0_q w) {
    *out = vu0_set_w(*v, w);
}

/* Sparks where an object is hit: all over the target when it bursts, else four that fly from the muzzle to it. */
void func_L01_004A6398(Moby *moby, Moby *target) {
    Vars *vars = moby->fAC;
    vu0_q spots[60];
    s32 i;
    s32 n;
    s32 j;

    for (n = 59; n != -1; n--)
        ;
    if (vars->f6AE == 1) {
        vu0_q way, slowing, origin;

        func_00476F88(target, 1, 0x80808080, 0);
        origin = vu0_pack(vu0_xy_floats(moby->x * 0.0009765625f, moby->y * 0.0009765625f), vu0_z_float(moby->z * 0.0009765625f));
        func_0047E4C8(target, spots, 60, -1);
        for (j = 0; j < 60; j++) {
            s32 rise = func_00472590(1, 1);
            s32 stay = func_00472590(0x28, 0x50) >> 1;
            s32 fall = func_00472590(0x1E, 0x3C) >> 1;
            f32 speed = func_004725D8(2.0f, 4.0f) * 0.016666668f;
            s32 color;

            way = vu0_resize_copy(vu0_sub_xyz(spots[j], origin), speed);
            way = vu0_set_w(way, vu0_w_bits(0x3DCCCCCD));
            slowing = way;
            slowing = vu0_set_w(slowing, vu0_w_bits(0x3E99999A));
            color = func_00453C68(0x80800000, 0x80806060, func_004725D8(0.0f, 1.0f));
            func_L00_006093E8(&spots[j], &way, &slowing, color, color, rise, stay, fall, 0x1003E);
        }
    } else {
        vu0_q center;

        func_0047E4C8(target, spots, 4, -1);
        center = func_L01_004A88F8(moby, 0);
        for (i = 0; i < 4; i++) {
            vu0_q way, slowing, t;
            vu0_q *velocity = &way;
            vu0_q *drag = &slowing;
            s32 rise = func_00472590(1, 1);
            s32 stay = func_00472590(0x28, 0x50);
            s32 fall = func_00472590(0x1E, 0x3C);
            f32 length = distance(spots[i], center);
            f32 speed = length / (rise + (stay >> 1) + 1);
            f32 inverse = 1.0f / length;
            s32 color;

            way = vu0_scale_xyz(vu0_scale_xyz(vu0_sub_xyz(spots[i], center), vu0_float_x(speed)), vu0_float_x(inverse));
            way = vu0_set_w(way, vu0_from_quad(vu0_w_bits(0x3DCCCCCD)));
            slowing = 0;
            set_weight(&slowing, &D_00221CF0, vu0_w_bits(0x3E99999A));
            color = func_00453C68(0x80800000, 0x80806060, func_004725D8(0.0f, 1.0f));
            func_L00_006093E8(&center, velocity, drag, color, color, rise, stay, fall, 0x1003E);
        }
        func_004493E8(&D_00222A9C, func_L01_004A5E38, moby);
    }
}
