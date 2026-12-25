/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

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

Rate D_00221400 = { 0.0f };
Rate D_00221404 = { 0.0f };
extern s32 D_00222A98;
extern void func_L01_00434B38(Object *);
extern void func_L01_00434C20(Object *);
extern void func_L01_00434DB0(void *);
extern void func_L01_00434E38(Object *);
extern void func_L00_00582558(Object *);
extern void func_L01_00435320(void *);
extern void func_L00_00582E50(Object *);
extern Object *sphere_hit_mobys[];
extern s32 coll_test_sphere(vu0_q *, f32, s32, Object *, void *);
extern void func_L01_005A0DC0(Object *, s32);
extern void callback_list_append(void *, void (*)(void *), void *);
extern s32 timer_tick(s32 *);
extern s32 func_00453CB0(vu0_q *, f32);
extern void moby_delete(Object *);
extern void moby_set_state(Object *, s32, s32);
extern void func_004EDD90(vu0_q *, vu0_q *, s32);
extern s16 func_004EDE40(s32);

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
void func_L01_00435478(Object *self) {
    Vars *vars = self->fAC;
    vu0_q place;
    s32 count;
    s32 i;

    if (func_004EDE40(0) != 0) {
        func_004EDD90(&self->f10, &self->f10, 0);
    }
    switch (self->f20) {
    case 0:
        vars->f18 -= 0.13f;
        timer_tick(&vars->f14);
        if (vars->f14 >= 0x5B) {
            vars->f34 += 0.1f;
            callback_list_append(&D_00222A98, func_L01_00434DB0, self);
        } else {
            moby_set_state(self, 1, -1);
        }
        func_L01_00434B38(self);
        break;
    case 1:
        timer_tick(&vars->f14);
        if (vars->f14 >= 0x58) {
            func_L01_00434E38(self);
        } else {
            func_L00_00582558(self);
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        vars->f18 += 0.4f;
        D_00221400.value += 0.5f;
        D_00221404.value += 0.7f;
        vars->f18 = vars->f18 < 1.6f ? vars->f18 : 1.6f;
        func_L01_00434C20(self);
        timer_tick(&vars->f1C);
        if (vars->f1C > 0) {
            place = self->f10;
            place = vu0_set_w(place, vu0_w_const(0x4000));
            if (func_00453CB0(&place, 100.0f) != -1) {
                vars->f20 -= 4;
                if (vars->f20 < 0) {
                    vars->f20 = 0;
                }
                callback_list_append(&D_00222A98, func_L01_00435320, self);
            }
            func_L00_00582E50(self);
        } else {
            moby_set_state(self, 3, -1);
        }
        break;
    case 3:
        count = coll_test_sphere(&self->f10, (1.0f - share_of(vars->f1C, 20.0f)) * 6.0f + 2.0f, 0, self, NULL);
        for (i = 0; i < count; i++) {
            if (is_target(sphere_hit_mobys[i])) {
                func_L01_005A0DC0(sphere_hit_mobys[i], 600);
            }
        }
        moby_delete(self);
        break;
    }
}
