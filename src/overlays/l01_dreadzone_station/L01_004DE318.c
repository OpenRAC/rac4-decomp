/* cflags: -ffast-math  @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x6C];
    s32 group;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x20];
    s32 *cuboids;
    u8 pad24[0xC];
} Group;

typedef struct {
    u8 pad0[0x20];
    Group groups[1];
} GroupTable;

typedef struct {
    vu0_q axes[3];
    vu0_q position;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    f32 u, v;
} Place;

extern GroupTable *D_00222C18;
extern Cuboid *D_00222DA0;
extern s32 D_00222B28[2];
extern vu0_q D_002301C0[];
extern s32 D_0021DDB8;
extern vu0_q *D_00222B10;
extern s32 *D_00222B14;
extern f32 *D_00222B18;

f32 D_002222C8 = 3.0f;
f32 D_002222CC = 1.5f;
f32 D_002222D0 = 8.0f;
f32 D_002222D4 = -0.4f;
f32 D_002222D8 = 0.4f;
s32 D_002222DC = 0x78;
s32 D_002222E0 = 0x20;
s32 D_002222E4 = 0x40;
f32 D_002222E8 = 52.0f;
f32 D_002222EC = 64.0f;
extern vu0_q D_003AB760[];
vu0_q *D_002222F0 = D_003AB760;

extern s32 func_00452D98(void *, vu0_q *, f32, f32);
extern s32 func_004756A8(s32, s32, f32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);

/* A vector turned by three axes. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *axes) {
    s32 acc;

    return vu0_turn_acc(v, axes, acc);
}

/* A quadword from its two halves. */
static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The length of a vector; its root stands apart from the division behind it. */
static __inline__ f32 distance_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt_in_slot(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Puts a point of a cuboid, given in its own axes, in the world. */
static __inline__ void put_point(vu0_q *out, vu0_q p, Cuboid *cuboid) {
    *out = vu0_turn_point(p, cuboid->axes, cuboid->position);
}

/* The z axis, from the unit w. */
static __inline__ vu0_q up_axis(vu0_q unit) {
    vu0_q r[1];

    r[0] = vu0_rotate_lanes(unit);
    return r[0];
}

/* Draws a glow round the edge of a cuboid: a strip of four sides that fades out upwards and one that fades out downwards. It is
 * weaker far from the camera and its texture scrolls. */
void func_L01_004DE318(Moby *moby) {
    Cuboid *cuboid = &D_00222DA0[D_00222C18->groups[moby->vars->group].cuboids[0]];

    if (func_00452D98(D_00222B28, &cuboid->position, D_002222EC,
                      length(turned(pack(vu0_xy_const(0x3F800000, 0x3F800000), vu0_z_const(0x3F800000)), cuboid->axes))) != -1) {
        f32 scroll = (f32)(D_0021DDB8 % D_002222DC) / (f32)D_002222DC;
        f32 distance = distance_of(vu0_sub_xyz(D_002301C0[0], cuboid->position));
        f32 fade;
        s32 color;
        s32 i, n, count;
        f32 step;
        vu0_q unit;

        if (distance < D_002222E8) {
            fade = 1.0f;
        } else {
            fade = (distance - D_002222E8) / (D_002222EC - D_002222E8);
            fade = fade > 1.0f ? 1.0f : fade;
            fade = fade < 0.0f ? 0.0f : fade;
            fade = 1.0f - fade;
        }
        color = (func_004756A8(0, D_002222E4, fade) << 24) | 0x2020C0;
        func_0044D538(&D_00222B10, D_002222E0);
        func_0044D2B8(&D_00222B10, 0, 1, 1);
        n = 4;
        step = D_002222D0;
        for (i = 0; i < 4; i++) {
put_point(&D_00222B10[i * 2], D_002222F0[i], cuboid);
            D_00222B14[i * 2] = color;
            D_00222B18[i * 4] = step * (f32)i + -8.0f;
            D_00222B18[i * 4 + 1] = scroll;
        }
        count = (n + 1) * 2;
        D_00222B10[n * 2] = D_00222B10[0];
        D_00222B14[n * 2] = D_00222B14[0];
        *(Place *)&D_00222B18[n * 4] = *(Place *)&D_00222B18[n * 4 - 4];
        D_00222B18[n * 4] += step;
        unit = vu0_unit_r();
        for (i = 0; i < 4; i++) {
            vu0_q up = up_axis(unit);

            up = vu0_scale_xyz(up, vu0_load_x(D_002222C8));
            D_00222B10[i * 2 + 1] = vu0_add_xyz(D_00222B10[i * 2], up);
            D_00222B14[i * 2 + 1] = color & 0xFFFFFF;
            D_00222B18[i * 4 + 2] = D_00222B18[i * 4];
            D_00222B18[i * 4 + 3] = D_00222B18[i * 4 + 1] + D_002222D4;
        }
        D_00222B10[n * 2 + 1] = D_00222B10[1];
        D_00222B14[n * 2 + 1] = D_00222B14[1];
        *(Place *)&D_00222B18[n * 4 + 2] = *(Place *)&D_00222B18[n * 4 - 2];
        D_00222B18[n * 4 + 2] += step;
        func_0044D938(&D_00222B10, count, 1, 1);
        unit = vu0_unit_r();
        for (i = 0; i < 4; i++) {
            vu0_q up = up_axis(unit);

            up = vu0_scale_xyz(up, vu0_load_x(D_002222CC));
            D_00222B10[i * 2 + 1] = vu0_sub_xyz(D_00222B10[i * 2], up);
            D_00222B14[i * 2 + 1] = color & 0xFFFFFF;
            D_00222B18[i * 4 + 2] = D_00222B18[i * 4];
            D_00222B18[i * 4 + 3] = D_00222B18[i * 4 + 1] + D_002222D8;
        }
        D_00222B10[n * 2 + 1] = D_00222B10[1];
        D_00222B14[n * 2 + 1] = D_00222B14[1];
        *(Place *)&D_00222B18[n * 4 + 2] = *(Place *)&D_00222B18[n * 4 - 2];
        D_00222B18[n * 4 + 2] += step;
        func_0044D938(&D_00222B10, count, 1, 1);
    }
}
