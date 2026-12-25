/* cflags: @divpad -mvu0-use-vf0-vf5 -fno-gcse -fno-rerun-cse-after-loop */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    s32 f0;
    u8 pad4[0x2669];
    u8 f266D;
    u8 pad266E[0x8A2];
    s32 index;
} Hero;

typedef struct {
    u8 pad0[0x2B8];
    Hero *first;
    Hero *second;
    u8 pad2C0[0x58];
    f32 f318;
} Vehicle;

typedef struct {
    u8 pad0[0x170];
    Vehicle *vehicle;
    u8 pad174[0x7C];
    u8 f1F0;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x90];
    s32 f90;
} Shot;

extern void func_L00_005F4188(void *, vu0_q *, s32);
extern void func_0046D160(Moby *, s32, vu0_q *);
extern s32 func_L01_006BA920(Hero *, s32, s32, void *, vu0_q *, s32);
extern Shot *func_L05_003EAF38(Vector *, Vector *, Moby *, s32, u32, f32, f32);
extern void func_L05_003EB1B8(Shot *, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern vu0_q D_00221830[1];
vu0_q *D_00221840 = D_00221830;
extern s32 D_0021E714;

/* Sets a vector to another one times a matrix. */
static __inline__ void transform(vu0_q *out, vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    *out = r[0];
}

/* Fires a shot from a vehicle's gun at a point for whoever sits in it, or reports the hit when it has no colour. */
void hover_ship_fire_gun(Moby *moby, vu0_q *target, void *hit, u32 color) {
    vu0_q m[4];
    Vector start, direction, delta;
    Vars *vars = moby->vars;
    Hero *hero;
    vu0_q step;
    s32 index;
    Hero *first;

    if (vars->vehicle->first == 0 && vars->vehicle->second == 0) {
        return;
    }
    hero = vars->vehicle->second;
    first = vars->vehicle->first;
    if (first != 0) {
        hero = first;
    }
    index = -1;
    if (hero != 0) {
        index = hero->index;
    }
    if (hit != 0) {
        func_L00_005F4188(hit, target, 0);
    }
    step = vu0_sub_xyz(*target, moby->position);
    delta.q = step;
    func_0046D160(moby, 8, m);
    transform(&start.q, *D_00221840, m);
    if (D_0021E714 == 1) {
        direction.q = vu0_resize_own(delta.q, 1.2f);
    } else {
        direction.q = vu0_resize_at(&step, 1.8000001f);
    }
    if (color == 0xFFFFFFFF) {
        func_L01_006BA920(hero, 9, 0, hit, target, 0);
        vars->f1F0 = 0xC;
    } else {
        Shot *shot = func_L05_003EAF38(&start, &direction, moby, index, color, 8.0f, vars->vehicle->f318);

        if (shot != 0) {
            func_L05_003EB1B8(shot, 0x32);
            shot->f90 = hero->f0;
            if (hero != 0 && hero->f266D == 0) {
                vars->f1F0 = 0xC;
            }
            func_004E2EF0(7, 0, moby);
        }
    }
}
