/* cflags: @divpad -mvu0-use-vf0-vf5 -G16 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Hero *);
} HeroTable;

typedef struct {
    u8 pad0[0x100];
    s32 f100[4];
    u8 pad110[0x90];
    s32 f1A0;
} Pad;

struct Hero {
    u8 pad0[0x14];
    HeroTable *f14;
    u8 pad18[0x3BA - 0x18];
    s16 f3BA;
    u8 pad3BC[0x1A52 - 0x3BC];
    u16 f1A52;
    u8 pad1A54[0x266D - 0x1A54];
    u8 f266D;
    u8 pad266E[0x2EFC - 0x266E];
    vu0_q *f2EFC;
    Pad *f2F00;
    u8 pad2F04[0xC];
    s32 f2F10;
    u8 pad2F14[0x2FEA - 0x2F14];
    u8 f2FEA;
};

typedef struct {
    u8 pad0[0x230];
    union {
        vu0_q q;
        f32 f[4];
    } f230, f240;
    u8 pad250[0x2B0 - 0x250];
    void *f2B0;
    u8 pad2B4[8];
    Hero *f2BC;
    u8 pad2C0[0x2E8 - 0x2C0];
    f32 f2E8;
} Vehicle;

typedef struct {
    u8 pad0[0x170];
    vu0_q f170;
    u8 pad180[0x30];
    f32 f1B0;
    u8 pad1B4[4];
    f32 f1B8, f1BC, f1C0, f1C4;
    u8 pad1C8[4];
    f32 f1CC;
    f32 f1D0;
    u8 pad1D4[4];
    f32 f1D8, f1DC;
    u8 pad1E0[0xC];
    f32 f1EC;
    u8 pad1F0[0xC];
    s32 f1FC;
    u8 pad200[0x10];
    vu0_q f210;
    f32 f220, f224, f228;
    u8 pad22C[4];
    vu0_q f230;
    union {
        vu0_q q;
        f32 f[4];
    } f240;
    u16 f250;
    u16 f252;
    void *f254;
    u8 pad258[0x28];
    vu0_q f280;
    f32 f290;
    s32 f294;
    u8 pad298[4];
    s32 f29C;
    Hero *f2A0;
    u8 pad2A4[4];
    s32 f2A8;
    u8 pad2AC[0x317 - 0x2AC];
    u8 f317;
    u8 pad318[0xC];
    f32 f324, f328;
    u8 f32C;
    u8 pad32D;
    u8 f32E;
    u8 pad32F[0x11];
    f32 f340, f344;
    u8 pad348[0x28];
    vu0_q f370;
    u8 pad380[0x430 - 0x380];
    vu0_q joints[16][4];
} VehicleVars;

typedef struct {
    u8 pad0[0x67];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    struct {
        VehicleVars v;
    } *vars;
    u8 padB0[0xF8 - 0xB0];
    f32 fF8;
} Moby;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[8];
} Options;

extern vu0_q D_L04_00221BC0[1];
vu0_q *D_L04_00221BD0[1] = {D_L04_00221BC0};
extern s32 D_0021E714[1];
extern Options D_00171DB8;
extern vu0_q D_L00_00222390;
extern void aim_search_update(void);
extern void func_00420B10(s32, s32);
extern s32 func_00453D80(void *);
extern s32 fill_words(void *, s32, s32);
extern f32 func_00454370(f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern void func_00458270(void *, vu0_q *, f32, f32, Moby *);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern f32 angle_spring_step(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void camera_first_person_update(void *, void *, vu0_q *, void *, vu0_q *, s32, f32, s32);
extern void func_L00_005F4188(s32, vu0_q *, s32);
extern void func_L01_00522D40(s32, vu0_q, void *, s32, s32, s32);
extern void func_L01_0053C428(s32, void *, u32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_L01_005668D0(void *, s32);
extern s32 func_L01_006BA920(Hero *, s32, u8, s32, vu0_q *, s32);
extern void func_L04_0049F7B8(Moby *, vu0_q *);

/* The length of a vector. */
static __inline__ vu0_q length_x(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved);
}

/* The length of a vector, where the root goes into the register of the squares. */
static __inline__ vu0_q length_into(vu0_q v) {
    vu0_q saved[2];
    vu0_q square = vu0_square(v);

    return vu0_sqrt_into(vu0_sum_xyz(square, vu0_ones()), saved, square);
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q b, vu0_q a) {
    return vu0_read_x(length_x(vu0_sub_xyz(a, b)));
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Turns the turret and its barrel. */
static __inline__ void turn_turret(VehicleVars *vars, f32 yaw, f32 pitch) {
    vars->joints[8][0] = vu0_axis_quat_read(2, yaw);
    vars->joints[9][0] = vu0_axis_quat_read(1, pitch);
}

/* Marks a target on the screen of the hero's player. */
static __inline__ void mark(Hero *hero, void *target, u32 color, vu0_q *place, s32 sprite, f32 alpha) {
    if (hero->f266D != 0) {
        func_L01_0053C428(hero->f14->f4C(hero), target, color, alpha, place, sprite, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

/* The turret of a vehicle's passenger: aims it with the passenger's camera, marks the target and fires;
 * without a passenger it goes back to rest. */
void func_L04_0049F7F0(Moby *moby) {
    VehicleVars *vars = &moby->vars->v;
    Vehicle *vehicle = *(Vehicle **)((u8 *)vars + 0x2D0);
    Hero *hero = vehicle->f2BC;

    if (hero->f266D != 0 && vehicle->f2E8 > 0.0f && moby->f67 != 10 && moby->f67 != 11 && moby->f67 != 7 && moby->f67 != 8) {
        vu0_q aim;
        vu0_q muzzle;
        vu0_q target;
        vu0_q shot;
        f32 lock;
        s32 kind;

        if (vars->f32C == 0x40 || vars->f32C == 0x7F) {
            vu0_q seat;

            if (vars->f324 == -999.0f) {
                vars->f324 = moby->fF8;
            }
            vehicle->f240.f[0] = 0.0f;
            vehicle->f240.f[1] = vars->f328;
            vehicle->f240.f[2] = vars->f324;
            vehicle->f230.q = vehicle->f240.q;
            vars->f32C = hero->f2FEA;
            func_L01_00522D40(hero->f2FEA, *hero->f2EFC, hero->f2EFC + 1, 3, 60, 0);
            vars->f32E = 0;
            func_L04_0049F7B8(moby, &seat);
            func_00458270(&vars->f170, &seat, moby->fF8, 0.0f, moby);
            vars->f250 = 1;
            if (D_00171DB8.fA8[hero->f2F10] != 2) {
                vars->f250 = 9;
            }
            vars->f224 = 0.05235988f;
            vars->f228 = -1.0471976f;
            vars->f290 = 75.0f;
            vu0_store_x((f32 *)&vars->f294, length_into(*D_L04_00221BD0[0]));
            vars->f1D8 *= 0.6f; vars->f1DC *= 0.6f;
            vars->f1B8 *= 0.75f; vars->f1C0 *= 0.75f; vars->f1BC *= 0.75f; vars->f1C4 *= 0.75f;
            vars->f1EC = 0.06981317f;
            vars->f1CC = 0.0f;
            vars->f252 = hero->f1A52;
            if (D_0021E714[0] == 1) {
                vars->f254 = aim_search_update;
            }
            vars->f29C = hero->f14->f4C(hero);
            vars->f2A8 = hero->f2F10;
            vars->f2A0 = hero;
            vars->f230 = *D_L04_00221BD0[0];
            vars->f240.q = D_L00_00222390;
            vars->f240.f[1] = 0.2617994f;
            vars->f317 = 50;
            return;
        }
        func_L04_0049F7B8(moby, &aim);
        kind = -1;
        if (D_00171DB8.fA8[hero->f2F10] == 2) {
            kind = 2;
        }
        if (kind == 0) {
            vars->f250 |= 8;
        } else {
            vars->f250 &= 0xFFF7;
        }
        if (hero->f3BA == 0) {
            camera_first_person_update(&vars->f170, hero->f2F00, &aim, &vars->f370, &aim, D_00171DB8.fA8[hero->f2F10], 1.0f, 0);
        } else {
            u8 empty[0x5C0];

            fill_words(empty, 0, sizeof(empty));
            camera_first_person_update(&vars->f170, empty, &aim, &vars->f370, &aim, D_00171DB8.fA8[hero->f2F10], 1.0f, 0);
        }
        func_L01_005668D0(&vars->f170, vars->f32C);
        lock = 0.0f;
        vars->f324 = vars->f1B0;
        vars->f328 = vars->f1D0;
        turn_turret(vars, func_00454370(vars->f324, moby->fF8), vars->f328 + 0.2617994f);
        func_0046D258(moby, 12, &muzzle);
        if (vars->f220 >= 0.75f) {
            lock = (vars->f220 - 0.75f) / (1.0f - 0.75f);
        }
        if (lock != 0.0f) {
            u32 color;
            f32 gap;
            f32 lead;
            f32 alpha;

            func_L00_005F4188(vars->f1FC, &target, 0);
            mark(hero, moby, 0xFF0F0FFF, 0, 0x57, 0.7f);
            color = func_00454480(0xFF0FFFFF, 0xFF0F0FFF, lock);
            gap = distance(target, muzzle);
            alpha = fabs_asm(0.9f - gap * 0.65f / 150.0f);
            mark(hero, vehicle->f2B0, color, &target, 0x26, alpha);
            lead = gap / 1.8000001f * lock;
            target = vu0_add_xyz(target, vu0_scale_xyz(vars->f210, vu0_float_x(lead)));
            shot = vu0_sub_xyz(target, muzzle);
        } else {
            mark(hero, moby, 0x800FFF0F, 0, 0x57, 0.7f);
            shot = vu0_sub_xyz(vars->f280, muzzle);
        }
        if (dot(shot, vars->f170) > 0.0f) {
            shot = vu0_resize_at(&shot, 1.8000001f);
        } else {
            shot = vu0_resize_at(&vars->f170, 1.8000001f);
        }
        if (hero->f3BA == 0 && (hero->f2F00->f1A0 & 0x28) && vars->f317 == 0) {
            func_L01_006BA920(hero, 8, 0, vars->f1FC, &shot, 1);
            vars->f317 = 50;
        }
        func_00453D80(&vars->f317);
        vehicle->f230.f[1] = vars->f328;
        vehicle->f230.f[2] = vars->f324;
        return;
    }
    if (vars->f32C == 0x40) {
        if (vars->f324 == -999.0f) {
            vars->f324 = moby->fF8;
        }
        vehicle->f240.f[0] = 0.0f;
        vehicle->f240.f[1] = vars->f328;
        vehicle->f240.f[2] = vars->f324;
        vars->f32C = 0x7F;
        vars->f32E = 0;
        vars->f317 = 50;
        return;
    }
    if (vars->f32C != 0x7F && moby->f67 == 9) {
        vu0_q rest;

        func_L04_0049F7B8(moby, &rest);
        hero->f2F00->f100[2] = 0;
        hero->f2F00->f100[3] = 0;
        hero->f2F00->f100[0] = 0;
        hero->f2F00->f100[1] = 0;
        camera_first_person_update(&vars->f170, hero->f2F00, &rest, &vars->f370, &rest, -1, 1.0f, 0);
        func_L01_005668D0(&vars->f170, vars->f32C);
    }
    if (moby->f67 == 11 && vars->f32C != 0x7F) {
        func_00420B10(vars->f32C, 0);
    }
    angle_spring_step(&vars->f324, vehicle->f240.f[2], &vars->f340, 0.020943953f, 0.0034906587f, 0.10471976f, 0);
    angle_spring_step(&vars->f328, vehicle->f240.f[1], &vars->f344, 0.020943953f, 0.0034906587f, 0.06981318f, 0);
    turn_turret(vars, func_00454370(vars->f324, moby->fF8), vars->f328 + 0.2617994f);
    func_00453D80(&vars->f317);
}
