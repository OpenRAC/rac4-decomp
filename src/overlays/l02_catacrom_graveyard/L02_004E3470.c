/* cflags: -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
} Moby;

typedef struct {
    s32 a, b, c, d;
} Params;

typedef struct {
    vu0_q pos;
    u8 p10[0x470 - 0x10];
} View;

typedef struct {
    u8 p0[2];
    u8 sprite;
    u8 f3;
    u8 p4[5];
    u8 f9;
} Particle;

extern s32 D_0021DD9C;
f32 D_0021E2B4 = 10.0f;
f32 D_0021E2B8 = 10.0f;
f32 D_0021E2BC = 4.0f;
extern Params D_0021E2C0;
extern s32 D_00223450;
extern View D_0022CE00[];
extern u8 *D_002954D8[];
extern void *func_00422A98(vu0_q *, vu0_q *, s32, s32, s32, s32, Params *, s32, s16, s16, f32, f32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern Particle *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern vu0_q func_004FE850(void *, f32, f32, f32);

/* Joins two halves of a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* True except once in n times. */
static __inline__ s32 mostly(s32 n) {
    return func_00472560(n) != 0;
}

/* Breaks an object: throws three chunks of debris from a point towards the camera and gives off thirty sparks. */
void func_L02_004E3470(Moby *moby, vu0_q pos) {
    s32 i, n;
    vu0_q velocity, *step, *place;
    u32 pale;

    for (i = 0; i < 3; i++) {
        f32 heading, speed, pitch;
        s32 color, life;

        {
            vu0_q velocity;
            Params params;

            heading = func_004539F0(vec_x(D_0022CE00[D_0021DD9C].pos) - vec_x(moby->pos), vec_y(D_0022CE00[D_0021DD9C].pos) - vec_y(moby->pos));
            speed = func_004725D8(D_0021E2B4 * 0.3f, D_0021E2B4) * 0.016666668f;
            pitch = func_00472630(0.0f, 1.3962634f);
            velocity = func_004FE850(&D_00223450, speed, func_00453B10(heading, func_00472630(0.0f, 1.5707964f)), pitch);
            color = 0x7F3F81A3;
            if (func_00472560(3)) {
                color = 0x7F519DC5;
            }
            params = D_0021E2C0;
            life = func_00472590(100, 250);
            func_00422A98(&pos, &velocity, life, 1, 0, color, &params, 0, func_00472590(250, 300), 400, D_0021E2BC,
                          D_0021E2B8);
        }
    }
    step = &velocity;
    velocity = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0, 0));
    place = &moby->pos;
    pale = 0x302A5C68;
    for (n = 0; n < 30; n++) {
        f32 x = func_00472630(0.0f, 0.05f);
        f32 y = func_00472630(0.0f, 0.05f);
        s32 mode;
        u32 color;
        Particle *part;

        velocity = vu0_set_xy(velocity, vu0_from_quad(join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0))));
        mode = func_00472590(-1, 1);
        color = 0x133E49;
        if (mostly(2)) {
            color = pale;
        }
        part = func_00494FC8(place, step, 30, mode, color, 0x133E49, 189000.0f, 66150.0f, func_004725D8(0.6f, 1.0f), 0);
        if (part) {
            part->f9 = 0xF2;
            part->f3 = 0x44;
            part->sprite = mostly(6) ? D_002954D8[4][0] : D_002954D8[97][3];
        }
    }
}
