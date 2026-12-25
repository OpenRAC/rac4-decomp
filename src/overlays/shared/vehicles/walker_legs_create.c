/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x10];
    f32 f24;
} Class;

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x40];
    vu0_q *(*f40)(Moby *);
} Hook;

typedef struct {
    u8 pad000[0x14];
    f32 ground_height;
    f32 ride_height;
    s16 f1C;
    u8 f1E;
    u8 f1F;
    s32 f20;
    f32 height;
    u8 pad028[8];
    f32 f30;
    u8 pad034[6];
    u8 f3A;
    u8 f3B;
    u8 pad03C[4];
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;
    u8 pad044[4];
    s32 f48;
    Hook *vehicle_ops;
    u8 pad050[0x3A0];
    vu0_q f3F0;
    vu0_q f400;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[4];
    Class *f24;
    u8 pad28[8];
    u8 f30;
    u8 f31;
    u16 f32;
    u16 f34;
    u8 pad36[2];
    u64 f38;
    u8 pad40[0x30];
    f32 f70;
    u8 pad74[0x24];
    s32 f98;
    u8 pad9C[0x10];
    Vars *fAC;
    u8 padB0[8];
    Moby *fB8;
    s16 fBC;
    u8 padBE[2];
    vu0_q fC0[3];
    vu0_q fF0;
};

extern vu0_q coll_normal;

extern Moby *func_L01_00588BC0(s32);
extern void fill_words(void *, s32, s32);
extern Moby *moby_spawn(s32, s32);
extern Hook *class_vtable_get(s32, s32, s32);
extern void func_L01_005A8680(Moby *, Moby *);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 func_00445488(void);
extern void moby_update_bounds(Moby *);
extern s32 func_L01_004EEE78(Moby *, Vars *);
extern void walker_legs_update(Moby *, Vars *);
extern void moby_set_state(Moby *, s32, s32);
extern void func_L01_004EF8F8(Moby *, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* Creates or reuses the legs moby of a walker at its place and sets up its data; returns 0 if it
   has nothing to stand on. */
Moby *walker_legs_create(Moby *moby) {
    Moby *legs;
    Vars *vars;
    Hook *vehicle_ops;

    if (moby->fBC == 0x2722) {
        legs = func_L01_00588BC0(0x2736);
    } else {
        legs = func_L01_00588BC0(0x2039);
    }
    if (legs != 0) {
        fill_words(legs->fAC, 0, 0x440);
    } else if (moby->fBC == 0x2722) {
        legs = moby_spawn(0x2736, 0x440);
        if (legs == 0) {
            return 0;
        }
    } else {
        legs = moby_spawn(0x2039, 0x440);
        if (legs == 0) {
            return 0;
        }
    }
    vars = legs->fAC;
    vehicle_ops = class_vtable_get(moby->fBC, 0, 0x48);
    vars->vehicle_ops = vehicle_ops;
    legs->fB8 = moby;
    func_L01_005A8680(legs, moby);
    legs->f70 = legs->f24->f24 * (moby->f70 / moby->f24->f24);
    legs->f10 = moby->f10;
    legs->fF0 = moby->fF0;
    legs->fC0[0] = moby->fC0[0];
    legs->fC0[1] = moby->fC0[1];
    legs->fC0[2] = moby->fC0[2];
    legs->f30 = moby->f30;
    legs->f32 = moby->f32;
    legs->f31 = 1;
    legs->f38 = moby->f38;
    qzero_r(vehicle_ops->f40(moby));
    vars->f3F0 = 0;
    vars->ride_height = 0.3f;
    vars->f3B = 0;
    vars->f40 = 0;
    vars->f48 = 0;
    vars->ground_height = collision_ground_height(moby->f10, 0, 0, 1.0f, 64.0f);
    vars->f1C = func_00445488();
    vars->f400 = unit_of(coll_normal);
    vars->f30 = 1.0f;
    vars->f1E = 0;
    vars->f41 = 0;
    vars->f42 = 0;
    vars->f43 = 0;
    vars->f1F = 0;
    vars->f20 = 0;
    vars->f3A = 0;
    legs->f10 = vu0_set_z(legs->f10, vu0_float_x(vars->ground_height + vars->ride_height));
    vars->height = vec_z(legs->f10);
    legs->f98 = legs->f24->f10;
    moby_update_bounds(legs);
    if (!func_L01_004EEE78(legs, vars)) {
        func_L01_004EF8F8(legs, 0);
        return 0;
    }
    walker_legs_update(legs, vars);
    moby_set_state(legs, 2, -1);
    legs->f34 |= 2;
    return legs;
}
