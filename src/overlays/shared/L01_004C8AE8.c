/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} Info;

typedef struct {
    u8 pad0[0x60];
    vu0_q f60;
    s32 f70;
    f32 f74;
    s32 f78;
    void *f7C;
    u8 pad80[0x8C - 0x80];
    f32 f8C;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Info *f24;
    u8 pad28[0xAC - 0x28];
    Vars *fAC;
    u8 padB0[0xF0 - 0xB0];
    f32 fF0;
    f32 fF4;
} Object;

typedef struct {
    u8 pad0[0x18];
    Object *f18;
} Hit;

extern Hit D_00242340;
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_004420A0(vu0_q *, f32, s32, void *);
extern s32 func_004534D0(s32 *);
extern f32 func_00453B10(f32, f32);
extern void func_0046BDD0(Object *);
extern void func_004771B0(Object *, s32);
extern s32 func_004776D8(Object *);
extern s32 func_004E1F90(s32, s32, Object *);
extern void func_L01_004C8AC8(Object *, s32);
extern void *func_L01_004C8CC8(vu0_q *, vu0_q *, s32, s32, f32, vu0_q *, s32, s32);

/* Updates a falling charge: it tumbles and falls until it meets something, a target or its time limit, then sends out its shot. */
void func_L01_004C8AE8(Object *self) {
    Vars *vars = self->fAC;

    func_004771B0(self, 0);
    switch (self->f20) {
    case 0: {
        vu0_q from[1];
        vu0_q *place = &self->f10;

        self->fF0 = func_00453B10(self->fF0, 0.06981318f);
        self->fF4 = func_00453B10(self->fF4, 0.18907733f);
        from[0] = self->f10;
        self->f10 = vu0_add_xyz(self->f10, vars->f60);
        vars->f60 = vu0_add_z(vars->f60, vu0_float_x(-vars->f74));
        if (func_00441088(from, &self->f10, 2, self, 0) != 0) {
            func_L01_004C8AC8(self, 1);
        } else {
            if (vars->f70 == 0 && func_004420A0(&self->f10, 1.5f, 0, vars->f7C) != 0 && D_00242340.f18 != NULL &&
                func_004776D8(D_00242340.f18) == 0 && D_00242340.f18 != NULL && D_00242340.f18->f24 != NULL &&
                D_00242340.f18->f24->f46 == 5) {
                func_L01_004C8AC8(self, 1);
            }
            if (func_004534D0(&vars->f78) != 0) {
                func_L01_004C8AC8(self, 1);
            }
        }
        break;
    }
    case 1: {
        struct {
            vu0_q direction;
            vu0_q start;
        } shot;

        shot.start = shot.direction = vu0_pack(vu0_xy_zero(), vu0_zw_const(0x3F800000));
        func_L01_004C8CC8(&self->f10, &shot.start, 0, 0, vars->f8C, &shot.direction, 1, 1);
        func_004E1F90(0, 0, self);
        func_0046BDD0(self);
        break;
    }
    }
}
