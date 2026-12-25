/* cflags: -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "names/pal/resident_data.h"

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

extern s32 current_view;
f32 D_0021E334 = 10.0f;
f32 D_0021E338 = 10.0f;
f32 D_0021E33C = 4.0f;
extern Params D_L02_0021E340;
extern s32 D_00223220;
extern View D_00230380[];
extern u8 *D_00298A58[];
extern void *func_00422C48(vu0_q *, vu0_q *, s32, s32, s32, s32, Params *, s32, s16, s16, f32, f32);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern Particle *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);

/* Joins two halves of a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* True except once in n times. */
static __inline__ s32 mostly(s32 n) {
    return func_00472E40(n) != 0;
}

/* Breaks an object: throws three chunks of debris from a point towards the camera and gives off thirty sparks. */
void func_L02_004E5388(Moby *moby, vu0_q pos) {
    s32 i, n;
    vu0_q velocity, *step, *place;
    u32 pale;

    for (i = 0; i < 3; i++) {
        f32 heading, speed, pitch;
        s32 color, life;

        {
            vu0_q velocity;
            Params params;

            heading = func_00454208(vec_x(D_00230380[current_view].pos) - vec_x(moby->pos), vec_y(D_00230380[current_view].pos) - vec_y(moby->pos));
            speed = func_00472EB8(D_0021E334 * 0.3f, D_0021E334) * 0.020000001f;
            pitch = func_00472F10(0.0f, 1.3962634f);
            velocity = func_004FF8C0(&D_00223220, speed, func_00454328(heading, func_00472F10(0.0f, 1.5707964f)), pitch);
            color = 0x7F3F81A3;
            if (func_00472E40(3)) {
                color = 0x7F519DC5;
            }
            params = D_L02_0021E340;
            life = (func_00472E70(100, 250) * 5 + 2) / 6;
            func_00422C48(&pos, &velocity, life, 1, 0, color, &params, 0, func_00472E70(250, 300), 400, D_0021E33C,
                          D_0021E338);
        }
    }
    step = &velocity;
    velocity = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0, 0));
    place = &moby->pos;
    pale = 0x302A5C68;
    for (n = 0; n < 30; n++) {
        f32 x = func_00472F10(0.0f, 0.05f);
        f32 y = func_00472F10(0.0f, 0.05f);
        s32 mode;
        u32 color;
        Particle *part;

        velocity = vu0_set_xy(velocity, vu0_from_quad(join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0))));
        mode = func_00472E70(-1, 1);
        color = 0x133E49;
        if (mostly(2)) {
            color = pale;
        }
        part = func_00495C00(place, step, 25, mode, color, 0x133E49, 189000.0f, 66150.0f, func_00472EB8(0.6f, 1.0f), 0);
        if (part) {
            part->f9 = 0xF2;
            part->f3 = 0x44;
            part->sprite = mostly(6) ? D_00298A58[4][0] : D_00298A58[97][3];
        }
    }
}
