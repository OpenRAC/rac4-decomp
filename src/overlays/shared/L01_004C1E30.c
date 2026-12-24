/* cflags: @divpad -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x351];
    u8 f351;
    u8 pad352[0x4BE - 0x352];
    u8 f4BE;
    u8 pad4BF;
    void *f4C0;
    void *f4C4;
    void * f4C8;
    u8 pad4CC[0x500 - 0x4CC];
    vu0_q f500;
} Vars;

typedef struct Moby {
    u8 pad0[0xAC];
    Vars *fAC;
    u8 padB0[0xF8 - 0xB0];
    f32 fF8;
} Moby;

extern s32 D_002239D0;
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453B58(f32, f32);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern void func_0046F220(void *, void *, s32);
extern f32 func_00474E20(vu0_q, vu0_q, f32 *, f32, f32);
extern vu0_q func_004FE8D8(void *, f32, f32);
extern s32 func_L00_005EE1D8(void *, f32);
extern void func_L01_004C66A0(void *, vu0_q *, vu0_q *, s32, f32);

/* Handles an animation event: 0 frees the two held objects, 1 throws the third at the target, turned at most 30 degrees
   from the way it faces, 4 clears a flag. */
s32 func_L01_004C1E30(Moby *self, s32 event) {
    Vars *vars = self->fAC;

    switch (event) {
    case 0:
        func_0046F220(self, vars->f4C0, 5);
        func_0046F220(self, vars->f4C4, 5);
        break;
    case 1:
        if (func_L00_005EE1D8(self, 17.0f) != 0) {
            vu0_q from;
            vu0_q velocity;
            f32 rise;
            f32 turn;

            func_0046C978(self, 3, &from);
            rise = func_00474E20(from, vars->f500, NULL, 0.25f, 1.0f / 360.0f);
            turn = func_004539F0(vec_x(vars->f500) - vec_x(from), vec_y(vars->f500) - vec_y(from));
            turn = func_00453B58(turn, self->fF8);
            turn = turn < 0.5235988f ? turn : 0.5235988f;
            turn = turn > -0.5235988f ? turn : -0.5235988f;
            velocity = func_004FE8D8(&D_002239D0, 0.25f, func_00453B10(self->fF8, turn));
            velocity = vu0_set_z(velocity, vu0_float_x(rise));
            func_L01_004C66A0(*(void **)((u8 *)vars + 0x4C8), &from, &velocity, 0, vars->f351);
            *(void **)((u8 *)vars + 0x4C8) = NULL;
        }
        break;
    case 4:
        vars->f4BE &= ~2;
        break;
    }
    return 1;
}
