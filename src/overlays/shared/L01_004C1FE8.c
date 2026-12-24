/* cflags: @divpad -mvu0-use-vf0-vf3 -malign-loops=2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0x50];
    vu0_q home;
    u8 pad060[0x123 - 0x60];
    u8 kind;
    u8 pad124[0x1C0 - 0x124];
    f32 heading;
    u8 pad1C4[0x498 - 0x1C4];
    f32 rate;
    u8 pad49C[0x500 - 0x49C];
    vu0_q goal;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Object;

extern f32 func_004539F0(f32, f32);
extern void func_L01_005ABD28(void *, f32, f32);
extern f32 func_0046C060(void *);
extern void func_00480EC8(void *, vu0_q, f32);
extern void func_L01_005ABDE8(void *, f32, f32, f32);
extern void func_00481100(void *, s32, s32);
extern void func_00473A88(void *, s32, s32);

static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    a = vu0_mul(a, a);
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(a), saved));
}

/* Handles the object's messages: face its goal, run its approach steps, or change its state. */
s32 func_L01_004C1FE8(Object *self, s32 message) {
    Vars *vars = self->vars;

    switch (message) {
    case 0: {
        vu0_q goal = vars->goal;
        vu0_q position = self->position;

        vars->heading = func_004539F0(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position));
        func_L01_005ABD28(self, 0.20000002f, 0.116666675f);
        break;
    }
    case 1:
        if (func_0046C060(self) < 16.0f) {
            func_00480EC8(self, vars->goal, vars->rate * 0.016666668f);
        }
        func_L01_005ABDE8(self, 16.0f, 21.0f, 25.0f);
        if (flat_distance(self->position, vars->home) < 0.5f) {
            func_00481100(self, vars->kind, 0);
        }
        break;
    case 4:
        func_00473A88(self, 13, -1);
        break;
    }
    return 1;
}
