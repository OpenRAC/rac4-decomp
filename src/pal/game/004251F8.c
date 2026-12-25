/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x54];
    s32 f54;
    f32 f58;
    s32 f5C;
    s32 f60;
    u8 pad64[8];
    f32 f6C;
    u8 pad70[4];
    f32 f74;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *fAC;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Object;

typedef struct {
    f32 value;
} Rate;

Rate D_0021E6E0 = { 0.0f };
Rate D_0021E6E4 = { 0.0f };
extern s32 D_00221318;
extern void func_00424690(Object *);
extern void func_00424778(Object *);
extern void func_00424908(void *);
extern void func_00424990(Object *);
extern void func_00424BD8(Object *);
extern void func_00424E88(void *);
extern void func_00424FE0(Object *);
extern void func_00425150(Object *);
extern void func_004254D0(Object *);
extern void func_00449A28(void *, void (*)(void *), void *);
extern s32 func_00453CE8(s32 *);
extern s32 func_004544C8(vu0_q *, f32);
extern void func_0046C6B0(Object *);
extern void func_00474368(Object *, s32, s32);
extern void func_004EEDC8__pal(vu0_q *, vu0_q *, s32);
extern s16 func_004EEE78(s32);

/* Says once, on the first call, that the object starts its last part. */
static __inline__ s32 first_time(Object *self) {
    if ((self->fBE ^ 1) & 1) {
        self->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Runs the object's states: it closes in, bursts, throws sparks while it is in view, swells and goes away. */
void func_004251F8(Object *self) {
    Vars *vars = self->fAC;
    vu0_q place;

    if (func_004EEE78(0) != 0) {
        func_004EEDC8__pal(&self->f10, &self->f10, 0);
    }
    switch (self->f20) {
    case 0:
        vars->f58 -= 0.13f;
        func_00453CE8(&vars->f54);
        if (vars->f54 >= 0x4C) {
            vars->f74 += 0.1f;
            func_00449A28(&D_00221318, func_00424908, self);
        } else {
            func_00474368(self, 1, -1);
        }
        func_00424690(self);
        break;
    case 1:
        func_00453CE8(&vars->f54);
        if (vars->f54 >= 0x49) {
            func_00424990(self);
        } else {
            func_00424BD8(self);
            func_00474368(self, 2, -1);
        }
        break;
    case 2:
        vars->f58 += 0.4f;
        D_0021E6E0.value += 0.5f;
        D_0021E6E4.value += 0.7f;
        vars->f58 = vars->f58 < 1.6f ? vars->f58 : 1.6f;
        func_00424778(self);
        func_00453CE8(&vars->f5C);
        if (vars->f5C > 0) {
            place = self->f10;
            place = vu0_set_w(place, vu0_w_const(0x4000));
            if (func_004544C8(&place, 100.0f) != -1) {
                vars->f60 -= 4;
                if (vars->f60 < 0) {
                    vars->f60 = 0;
                }
                func_00449A28(&D_00221318, func_00424E88, self);
            }
            func_004254D0(self);
        } else {
            func_00474368(self, 3, -1);
        }
        break;
    case 3:
        if (first_time(self)) {
            func_00424FE0(self);
            vars->f6C = 0.3f;
        }
        if (vars->f6C > 20.0f) {
            func_00474368(self, 4, -1);
        }
        func_00425150(self);
        vars->f6C += 0.5f;
        break;
    case 4:
        func_0046C6B0(self);
        break;
    }
}
