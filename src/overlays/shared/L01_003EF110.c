/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xC];
    f32 size;
    s16 delay;
    u8 pad12[0x14 - 0x12];
    s16 timer;
    u8 pad16[0x2C - 0x16];
    s32 puffs;
    s16 sparks;
    s16 streaks;
    u8 pad34[0x38 - 0x34];
    s32 parent;
    u8 pad3C[0x58 - 0x3C];
    u32 color;
} Burst;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Burst *vars;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad00[0x4];
    s32 f4;
    u8 pad08[0x2];
    u8 fA;
    u8 fB;
    u8 pad0C[0x4];
    vu0_q f10;
} SmokeData;

typedef struct {
    u8 pad00[0x9];
    u8 kind;
    s16 life;
    u8 pad0C[0x14];
    SmokeData data;
} Smoke;

typedef struct {
    vu0_q position;
    u8 pad10[0x470 - 0x10];
} View;

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

extern View D_00230280[];
extern s32 D_0021DD9C;
/* The offset that was used last. */
struct { s32 next; } D_00220E68 = { 0 };
extern f32 D_003A4CA0[44];
extern s32 D_002239D0[2];
extern s32 D_00222A9C[2];

extern void func_00478018(Moby *, s32, vu0_q, vu0_q *, vu0_q *, vu0_q *);
extern s32 func_00453508(s16 *);
extern f32 func_004539F0(f32, f32);
extern void func_00478568(Moby *, s32, vu0_q *, vu0_q *);
extern void func_00472798(vu0_q *, f32, f32);
extern s32 func_00472590(s32, s32);
extern void *func_L01_005CE538(vu0_q *, vu0_q *, s32, f32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_00453B10(f32, f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern Smoke *func_00492368(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, u32, s32);
extern f32 func_00472690(void);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);
extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern void func_L01_003F02F0(Moby *);
extern void func_0046BDD0(Moby *);

static __inline__ f32 yaw_to(vu0_q from, vu0_q to) {
    return func_004539F0(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* The next of 44 stored offsets, which are used in turn. */
static __inline__ f32 next_offset(void) {
    D_00220E68.next = (D_00220E68.next + 1) % 44;
    return D_003A4CA0[D_00220E68.next];
}

/* Every frame of an explosion's particles: follows its parent, and throws streaks, puffs of smoke or sparks, by the frames
 * it has left. Removes the moby when its time is over. */
void func_L01_003EF110(Moby *moby) {
    Burst *vars = moby->vars;
    Vector offset; Vector streak; Vector place; Vector drift, velocity; vu0_q jitter;
    f32 yaw;

    if (vars->parent != 0) {
        func_00478018(moby, vars->parent, moby->position, &moby->fF0, &moby->position, &moby->fF0);
    }
    if (func_00453508(&vars->delay) == 0) {
        yaw = yaw_to(moby->position, D_00230280[D_0021DD9C].position);
        offset.q = 0;
        if (vars->parent != 0) func_00478568(moby, vars->parent, &moby->position, &offset.q);
        if (vars->delay == 58) {
            s32 i;

            for (i = 0; i < vars->streaks; i++) {
                func_00472798(&streak.q, vars->size * 0.25f, vars->size * 0.33333334f);
                streak.q = vu0_add_xyz(streak.q, offset.q);
                func_L01_005CE538(&moby->position, &streak.q, func_00472590(25, 40), 0.0040555559f);
            }
        } else if (vars->delay == 57) {
            s32 turn = 1;
            s32 i;

            for (i = 0; i < vars->puffs; i++) {
                f32 speed, pitch, fade;
                Smoke *puff;

                turn = -turn;
                jitter = vu0_set_x(jitter, vu0_float_x(next_offset() * vars->size));
                jitter = vu0_set_y(jitter, vu0_float_x(next_offset() * vars->size));
                jitter = vu0_set_z(jitter, vu0_float_x(next_offset() * vars->size));
                place.q = vu0_add_xyz(moby->position, jitter);
                speed = func_004725D8(0.016666668f, 0.033333335f) * vars->size;
                pitch = func_00472630(0.0f, 1.3962634f);
                drift.q = func_004FE850(D_002239D0, speed, func_00453B10(yaw, func_00472630(0.0f, 1.5707964f)), pitch);
                drift.q = vu0_add_xyz(drift.q, offset.q);
                puff = func_00492368(&place.q, 0.0f, 1.0f, 1.01f, vars->size * 1.5f * 210000.0f, turn, &drift.q, vars->color, 0);
                if (puff != 0) {
                    SmokeData *data;

                    puff->life = func_00472590(40, 70);
                    data = &puff->data;
                    puff->kind = 0x44;
                    data->f4 = 3;
                    fade = func_00472590(1, 10); puff->data.f10 = vu0_set_w(puff->data.f10, vu0_w_float(fade));
                    data->fA = 0x40;
                    data->fB = puff->life;
                }
            }
        } else if (vars->delay == 56) {
            s32 i;

            for (i = 0; i < vars->sparks; i++) {
                f32 pitch = func_004725D8(0.43633232f, 0.7853982f);
                f32 turn = func_00472690();

                velocity.q = func_004FE850(D_002239D0, func_004725D8(10.0f, 20.0f) * 0.016666668f * vars->size, turn, pitch);
                velocity.q = vu0_add_xyz(velocity.q, offset.q);
                func_00414308(&moby->position, &velocity.q, func_00472590(120, 150), 2, 0, 1);
            }
        }
        func_00453508(&vars->timer);
        func_004493E8(D_00222A9C, func_L01_003F02F0, moby);
    } else {
        func_0046BDD0(moby);
    }
}
