/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q f0[4];
} Hit;

typedef struct Object {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x2C - 0x21];
    u8 f2C;
    u8 pad2D[0xAC - 0x2D];
    struct Vars *fAC;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
} Object;

typedef struct Vars {
    u8 pad0[0x50];
    vu0_q f50;
    Object *f60;
    u8 pad64[0x74 - 0x64];
    s32 f74;
    u8 pad78[0xA0 - 0x78];
    Object *fA0[32];
    u8 pad120[3];
    u8 f123;
    u8 pad124[0x38F - 0x124];
    u8 f38F;
    u8 pad390[0x48A - 0x390];
    u8 f48A;
    u8 pad48B[0x4B0 - 0x48B];
    s32 f4B0;
    u8 pad4B4[0x4BC - 0x4B4];
    u8 f4BC;
    u8 pad4BD[0x4D4 - 0x4BD];
    s32 f4D4;
    u8 pad4D8[0x4DD - 0x4D8];
    u8 f4DD;
    u8 pad4DE[0x500 - 0x4DE];
    vu0_q f500;
    vu0_q f510;
} Vars;

typedef struct {
    u8 pad0[0x3C];
    Object *f3C;
} Slot;

typedef struct {
    void (*f0)(Object *, s32, Object *);
} Hook;

extern Slot hit_records[];
extern s32 timer_tick(s32 *);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(Object *, s32, s32);
extern Hit *moby_damage_get(Object *, s32, s32);
extern void func_0047BC80(Object *);
extern s32 func_00483368(Object *);
extern s32 sound_play_moby(s32, s32, Object *);
extern void func_L00_005F15B8(Object *);
extern s32 func_L01_004C0838(Object *);
extern s32 func_L01_0056CDB0(Object *);
extern Object *func_L01_00588BC0(s32);
extern s32 func_L01_00593D50(Object *, f32, f32, f32);
extern s32 func_L01_005A1B38(Object *);
extern s32 moby_handle_hit(Object *);

/* The object's own hit record, or NULL. */
static __inline__ Hit *own_hit(Object *self) {
    if (self->f2C == 0xFF || (&hit_records[0] + self->f2C)->f3C != self) {
        return NULL;
    }
    return moby_damage_get(self, 0x800, 1);
}

/* Makes an object of the given class and lets its class set it up for its owner. */
static __inline__ Object *spawn(s32 type, Object *owner) {
    Object *object = func_L01_00588BC0(type);

    if (object != NULL) {
        Hook *hook = class_vtable_get(type, 0xD, 4);

        if (hook != NULL && hook->f0 != NULL) {
            hook->f0(object, 0, owner);
        }
    }
    return object;
}

/* The distance between two places seen from above. */
static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* Updates a walker before its states run: takes its hit, which may split it in two (then it returns 1), sends it on its
   way when its goal is too far off, and keeps the place and heading of its goal. */
s32 func_L01_004C0B70(Object *self) {
    Vars *vars = self->fAC;
    Hit hit;
    Hit *record;
    s32 was_hit;
    s32 status;
    struct { u8 on; } leave;

    vars->f48A = 0;
    if (self->f20 == 0x10 || self->f20 == 0xE || self->f20 == 0xD || self->f20 == 0x11) {
        return 0;
    }
    vars->f4BC = 0;
    record = own_hit(self);
    was_hit = 0;
    if (record != NULL) {
        was_hit = 1;
        hit = *record;
    }
    status = moby_handle_hit(self);
    if (status == 2) {
        sound_play_moby(0xE, 0, self);
    } else if (status >= 2) {
        sound_play_moby(0, 0, self);
    }
    if (func_00483368(self) == 0 && was_hit && vars->f4DD != 0 && rand_range(0.0f, 1.0f) < 0.1f) {
        Object *first = spawn(0x213A, self);
        Object *second = spawn(0x213B, self);

        if (first != NULL || second != NULL) {
            func_L01_004C0838(self);
            return 1;
        }
    }
    leave.on = 0;
    func_L00_005F15B8(self);
    func_L01_00593D50(self, 32.0f, -1.0f, 0.0f);
    if ((self->f20 == 5 || self->f20 == 3) && vars->f123 == 0 && vars->f4BC != 0 &&
        flat_distance(self->f10, vars->f500) > 7.0f && timer_tick(&vars->f4D4) != 0) {
        leave.on = 1;
    }
    if (leave.on) {
        func_0047BC80(self);
        vars->f4D4 = rand_int(140, 320);
        func_L01_0056CDB0(self);
        moby_set_state(self, 3, -1);
    }
    func_L01_005A1B38(self);
    if (vars->f60 != NULL) {
        vars->f500 = vars->f50;
        vars->f510 = vars->f60->fF0;
        vars->f4BC = 1;
    } else if (vars->f74 >= 0 && vars->fA0[vars->f74] != NULL) {
        vars->f500 = vars->fA0[vars->f74]->f10;
        vars->f510 = vars->fA0[vars->f74]->fF0;
        vars->f4BC = 1;
    }
    if (vars->f4B0 >= 0 && timer_tick(&vars->f4B0) != 0) {
        vars->f38F = 0;
        vars->f4B0 = -1;
    }
    return 0;
}
