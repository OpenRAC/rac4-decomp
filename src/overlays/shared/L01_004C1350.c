/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
    u8 p20[0x34 - 0x20];
    u16 flags;
    u8 p36[0xF8 - 0x36];
    f32 yaw;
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
f32 D_00221F60 = 10.0f;
f32 D_00221F64 = 10.0f;
f32 D_00221F68 = 4.0f;
extern Params D_00221F70;
extern f32 D_00222B8C[2];
extern s32 D_002239D0;
extern View D_00230280[];
extern u8 *D_00298958[];
extern void *func_00422A98(vu0_q *, vu0_q *, s32, s32, s32, s32, Params *, s32, s16, s16, f32, f32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_0046C060(Moby *);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern void func_00473A88(Moby *, s32, s32);
extern void func_00480EC8(Moby *, vu0_q, f32);
extern Particle *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern s32 func_004E1F90(s32, s32, void *);
extern vu0_q func_004FE850(void *, f32, f32, f32);

/* Joins two halves of a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Handles an event of a breakable object: 0 breaks it into three chunks, 1 gives off sparks near the camera and pushes it
 * ahead, 4 hides it. ahead is read before it is set, as on the disc: only its w is left. */
s32 func_L01_004C1350(Moby *moby, s32 event) {
    s32 i;

    switch (event) {
    case 0:
        func_004E1F90(13, 0, moby);
        for (i = 0; i < 3; i++) {
            f32 heading, speed, pitch;
            s32 color, small, life;

            {
                vu0_q pos = moby->pos;
                vu0_q velocity;
                Params params;

                heading = func_004539F0(vec_x(D_00230280[D_0021DD9C].pos) - vec_x(pos), vec_y(D_00230280[D_0021DD9C].pos) - vec_y(pos));
                speed = func_004725D8(D_00221F60 * 0.3f, D_00221F60) * 0.016666668f;
                pitch = func_00472630(0.0f, 1.3962634f);
                velocity = func_004FE850(&D_002239D0, speed, func_00453B10(heading, func_00472630(0.0f, 1.5707964f)), pitch);
                color = 0x7F3F81A3;
                if (func_00472560(3)) {
                    color = 0x7F519DC5;
                }
                params = D_00221F70;
                if (D_00222B8C[0] < 0.8f && func_00472560(4) == 0) {
                    small = 1;
                } else {
                    small = 0;
                }
                life = func_00472590(100, 250);
                func_00422A98(&pos, &velocity, life, small, 0, color, &params, 0, func_00472590(250, 300), 400, D_00221F68,
                              D_00221F64);
            }
        }
        break;
    case 1:
        if (func_0046C060(moby) < 34.0f) {
            vu0_q velocity, *step, *place;
            u32 pale;

            step = &velocity;
            velocity = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0, 0));
            place = &moby->pos;
            pale = 0x302A5C68;
            for (i = 0; i < 30; i++) {
                f32 x = func_00472630(0.0f, 0.05f);
                f32 y = func_00472630(0.0f, 0.05f);
                s32 mode;
                u32 color;
                Particle *part;

                velocity = vu0_set_xy(velocity, join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0)));
                mode = func_00472590(-1, 1);
                color = 0x133E49;
                if (func_00472560(2)) {
                    color = pale;
                }
                part = func_00494FC8(place, step, 30, mode, color, 0x133E49, 189000.0f, 66150.0f,
                                     func_004725D8(0.6f, 1.0f), 0);
                if (part) {
                    part->f9 = 0xF2;
                    part->f3 = 0x44;
                    part->sprite = func_00472560(6) ? D_00298958[4][0] : D_00298958[97][3];
                }
            }
        }
        {
            vu0_q ahead, lanes;
            f32 pair[2];
            s32 vf15;

            lanes = vu0_call_c60(moby->yaw, vf15);
            pair[0] = vec_x(lanes);
            pair[1] = vec_x(__builtin_prot3w(lanes));
            ahead = vu0_set_xyz(ahead, join(vu0_quad_floats(pair[1], pair[0]), vu0_pair_const_q(0, 0)));
            ahead = vu0_add_xyz(ahead, moby->pos);
            func_00480EC8(moby, ahead, 0.014460001f);
        }
        break;
    case 4:
        moby->flags |= 0x1000;
        func_00473A88(moby, 1, -1);
        break;
    }
    return 1;
}
