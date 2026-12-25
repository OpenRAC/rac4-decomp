/* cflags: @stackargs @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"

typedef struct {
    vu0_q normal;
    s32 f10;
    s32 f14;
    f32 f18;
    s32 f1C;
    s32 f20;
    f32 f24;
    s32 f28;
    u8 pad2C[8];
    s32 f34;
    s32 f38;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 alpha;
    u8 pad31;
    s16 range;
    u8 pad34[0x78];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q axes[3];
    vu0_q angles;
} Moby;

s32 D_L01_002214B0 = 0;
s32 D_L01_002214B4 = 0;
f32 D_L01_002214B8 = 1.0f;

extern vu0_q D_L00_0022CAC0[];
extern f32 D_L01_00223C90;
extern f32 D_L01_00223C94;
extern f32 D_L01_00223C98;
extern f32 D_L01_00223C9C;
extern f32 D_L01_00223CA0;
extern f32 D_L01_00223CA4;
extern Moby *func_0046C1F0(s32, s32);
extern f32 func_00472F70(void);
extern void func_00477680__pal(vu0_q *, vu0_q *);
extern void func_004EB0F8(vu0_q *, vu0_q *, s32);

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

Moby *func_L01_004355F8(s32 owner, const vu0_q *position, const vu0_q *normal, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 kind, f32 f12, f32 f13, f32 f14, f32 f15) STACK_ARGS;

/* Spawns an effect that faces the camera at a position, for one owner. */
Moby *func_L01_004355F8(s32 owner, const vu0_q *position, const vu0_q *normal, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                        s32 a8, s32 a9, s32 kind, f32 f12, f32 f13, f32 f14, f32 f15) {
    Moby *moby = func_0046C1F0(0x201D, 0x950);

    if (moby != 0) {
        Vars *vars = moby->vars;
        vu0_q *axes;
        vu0_q way, front, up;

        moby->position = *position;
        func_004EB0F8(&moby->position, &moby->axes[2], 0);
        way = vu0_sub_xyz(D_L00_0022CAC0[0], moby->position);
        vu0_normalize(&way);
        axes = moby->axes;
        front = axes[2];
        up = cross(way, front);
        way = cross(front, up);
        moby->axes[0] = way;
        axes[1] = up;
        axes[2] = front;
        func_00477680__pal(axes, &moby->angles);
        moby->alpha = 0xFF;
        moby->range = 0xFF;
        moby->state = 0;
        vars->f14 = 83;
        vars->f18 = 1.5f;
        vars->f1C = 17;
        vars->f10 = 0;
        D_L01_002214B0 = 0;
        D_L01_002214B4 = 0;
        vars->f20 = 60;
        vars->f28 = owner;
        vars->f24 = 1.0f;
        vars->normal = *normal;
        D_L01_002214B8 = 1.0f;
        vars->f34 = 0;
        vars->f38 = kind;
        D_L01_00223C90 = func_00472F70();
        D_L01_00223C94 = func_00472F70();
        D_L01_00223C98 = func_00472F70();
        D_L01_00223C9C = func_00472F70();
        D_L01_00223CA0 = func_00472F70();
        D_L01_00223CA4 = func_00472F70();
    }
    return moby;
}
