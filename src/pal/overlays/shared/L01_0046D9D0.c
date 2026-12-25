/* cflags: -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Holder;

typedef struct {
    u8 pad0[0x18];
    Holder *holder;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Object;

typedef struct {
    vu0_q q;
} Vector;

extern s32 D_00223220[2];
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern s32 func_00472E70(s32, s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern u8 *func_00493E80(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);

/* Throws five pairs of sparks at random points round the object that is held. */
void func_L01_0046D9D0(Object *object)
{
    vu0_q position;
    Vector origin;
    vu0_q zero = vu0_zero_q();
    s32 inner = 0x20207F;
    s32 outer = 0x4040FF;
    s32 i;

    origin.q = object->vars->holder->position;
    for (i = 0; i < 5; i++) {
        f32 radius = func_00472EB8(0.01f, 0.8f);
        f32 yaw = func_00472F70();
        vu0_q offset;
        s32 alpha;
        u8 *spark;

        offset = func_004FF8C0(D_00223220, radius, yaw, func_00472EB8(0.0f, 3.1415927f));
        position = offset;
        position = vu0_add_xyz(position, origin.q);
        alpha = func_00472E70(0, 111);
        spark = func_00493E80(&position, (func_00472E70(12, 20) * 5 + 2) / 6, 0.13375f, 0.2675f, inner | (alpha << 24), 0, 1, zero, 0.0f, 0);
        if (spark != 0) {
            spark[9] = 0x74;
        }
        spark = func_00493E80(&position, (func_00472E70(12, 20) * 5 + 2) / 6, 0.0875f, 0.175f, outer | (alpha << 24), 1, 1, zero, 0.0f, 0);
        if (spark != 0) {
            spark[9] = 0x74;
        }
    }
}
