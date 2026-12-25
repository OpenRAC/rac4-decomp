/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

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

Rate D_0021E660 = { 0.0f };
Rate D_0021E664 = { 0.0f };
extern s32 D_00221218;
extern void func_00424490(Object *);
extern void func_00424578(Object *);
extern void func_00424708(void *);
extern void func_00424790(Object *);
extern void func_004249C8(Object *);
extern void func_00424C78(void *);
extern void func_00424DD0(Object *);
extern void func_00424F40(Object *);
extern void func_004252C0(Object *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern s32 timer_tick(s32 *);
extern s32 func_00453CB0(vu0_q *, f32);
extern void moby_delete(Object *);
extern void moby_set_state(Object *, s32, s32);
extern void func_004EDD90(vu0_q *, vu0_q *, s32);
extern s16 func_004EDE40(s32);

/* Says once, on the first call, that the object starts its last part. */
static __inline__ s32 first_time(Object *self) {
    if ((self->fBE ^ 1) & 1) {
        self->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Runs the object's states: it closes in, bursts, throws sparks while it is in view, swells and goes away. */
void func_00424FE8(Object *self) {
    Vars *vars = self->fAC;
    vu0_q place;

    if (func_004EDE40(0) != 0) {
        func_004EDD90(&self->f10, &self->f10, 0);
    }
    switch (self->f20) {
    case 0:
        vars->f58 -= 0.13f;
        timer_tick(&vars->f54);
        if (vars->f54 >= 0x5B) {
            vars->f74 += 0.1f;
            callback_list_append(&D_00221218, func_00424708, self);
        } else {
            moby_set_state(self, 1, -1);
        }
        func_00424490(self);
        break;
    case 1:
        timer_tick(&vars->f54);
        if (vars->f54 >= 0x58) {
            func_00424790(self);
        } else {
            func_004249C8(self);
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        vars->f58 += 0.4f;
        D_0021E660.value += 0.5f;
        D_0021E664.value += 0.7f;
        vars->f58 = vars->f58 < 1.6f ? vars->f58 : 1.6f;
        func_00424578(self);
        timer_tick(&vars->f5C);
        if (vars->f5C > 0) {
            place = self->f10;
            place = vu0_set_w(place, vu0_w_const(0x4000));
            if (func_00453CB0(&place, 100.0f) != -1) {
                vars->f60 -= 4;
                if (vars->f60 < 0) {
                    vars->f60 = 0;
                }
                callback_list_append(&D_00221218, func_00424C78, self);
            }
            func_004252C0(self);
        } else {
            moby_set_state(self, 3, -1);
        }
        break;
    case 3:
        if (first_time(self)) {
            func_00424DD0(self);
            vars->f6C = 0.3f;
        }
        if (vars->f6C > 20.0f) {
            moby_set_state(self, 4, -1);
        }
        func_00424F40(self);
        vars->f6C += 0.5f;
        break;
    case 4:
        moby_delete(self);
        break;
    }
}
