/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    f32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[0x34 - 0x24];
    f32 f34;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
} Object;

typedef struct {
    f32 value;
} Rate;

Rate D_L01_002214B0 = { 0.0f };
Rate D_L01_002214B4 = { 0.0f };
extern s32 D_L01_00222B98;
extern void func_L01_00435988(Object *);
extern void func_L01_00434C20(Object *);
extern void func_L01_00435C00(void *);
extern void func_L01_00435C88(Object *);
extern void func_L00_00582E68(Object *);
extern void func_L01_00436188(void *);
extern void func_L00_00583760(Object *);
extern Object *sphere_hit_mobys[];
extern s32 coll_test_sphere(vu0_q *, f32, s32, Object *, void *);
extern void func_L01_005A5140(Object *, s32);
extern void func_00449A28(void *, void (*)(void *), void *);
extern s32 func_00453CE8(s32 *);
extern s32 func_004544C8(vu0_q *, f32);
extern void func_0046C6B0(Object *);
extern void func_00474368(Object *, s32, s32);
extern void func_004EEDC8__pal(vu0_q *, vu0_q *, s32);
extern s16 func_004EEE78(s32);

/* A time as a share of the whole. */
static __inline__ f32 share_of(f32 time, f32 whole) {
    return time / whole;
}

/* Tells whether the object is of one of the four classes that the last blow hits. */
static __inline__ s32 is_target(Object *object) {
    s32 result;

    if (object == NULL) {
        return 0;
    }
    result = 0;
    if (object->fBC == 0x202A || object->fBC == 0x20EC || object->fBC == 0x2408 || object->fBC == 0x2722) {
        result = 1;
    }
    return result;
}

/* Runs the object's states: it closes in, bursts, throws sparks while it is in view, strikes what is near and goes away. */
void func_L01_004362E0(Object *self) {
    Vars *vars = self->fAC;
    vu0_q place;
    s32 count;
    s32 i;

    if (func_004EEE78(0) != 0) {
        func_004EEDC8__pal(&self->f10, &self->f10, 0);
    }
    switch (self->f20) {
    case 0:
        vars->f18 -= 0.13f;
        func_00453CE8(&vars->f14);
        if (vars->f14 >= 0x4C) {
            vars->f34 += 0.1f;
            func_00449A28(&D_L01_00222B98, func_L01_00435C00, self);
        } else {
            func_00474368(self, 1, -1);
        }
        func_L01_00435988(self);
        break;
    case 1:
        func_00453CE8(&vars->f14);
        if (vars->f14 >= 0x49) {
            func_L01_00435C88(self);
        } else {
            func_L00_00582E68(self);
            func_00474368(self, 2, -1);
        }
        break;
    case 2:
        vars->f18 += 0.4f;
        D_L01_002214B0.value += 0.5f;
        D_L01_002214B4.value += 0.7f;
        vars->f18 = vars->f18 < 1.6f ? vars->f18 : 1.6f;
        func_L01_00434C20(self);
        func_00453CE8(&vars->f1C);
        if (vars->f1C > 0) {
            place = self->f10;
            place = vu0_set_w(place, vu0_w_const(0x4000));
            if (func_004544C8(&place, 100.0f) != -1) {
                vars->f20 -= 4;
                if (vars->f20 < 0) {
                    vars->f20 = 0;
                }
                func_00449A28(&D_L01_00222B98, func_L01_00436188, self);
            }
            func_L00_00583760(self);
        } else {
            func_00474368(self, 3, -1);
        }
        break;
    case 3:
        count = coll_test_sphere(&self->f10, (1.0f - share_of(vars->f1C, 17.0f)) * 6.0f + 2.0f, 0, self, NULL);
        for (i = 0; i < count; i++) {
            if (is_target(sphere_hit_mobys[i])) {
                func_L01_005A5140(sphere_hit_mobys[i], 500);
            }
        }
        func_0046C6B0(self);
        break;
    }
}
