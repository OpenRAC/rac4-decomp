/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
} Table;

struct Hero {
    u8 pad0[0x14];
    Table *f14;
    u8 pad18[0x38C - 0x18];
    s32 f38C;
    u8 pad390[0x3BA - 0x390];
    s16 f3BA;
    u8 pad3BC[0x22F8 - 0x3BC];
    u8 f22F8;
    u8 pad22F9[0x2310 - 0x22F9];
    s32 f2310;
    u8 pad2314[0x25CC - 0x2314];
    s32 f25CC;
    u8 pad25D0[0x265A - 0x25D0];
    u8 f265A;
    u8 pad265B[0x266D - 0x265B];
    u8 f266D;
    u8 pad266E[0x2F00 - 0x266E];
    void *f2F00;
};

typedef struct {
    vu0_q muzzle;
    u8 pad10[0x30];
    s16 f40;
    s16 f42;
    s32 rumble;
    Hero *hero;
    u8 pad4C[0x56 - 0x4C];
    s16 f56;
    u8 pad58[4];
    s32 f5C;
    u8 pad60[4];
    Moby *f64;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0x48 - 0x31];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    u8 f54;
    u8 f55;
    u8 pad56[0x67 - 0x56];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q fC0[3];
};

extern vu0_q D_L01_00220E60; /* 0.25, -0.7, -0.05, 1 */
vu0_q *D_L01_00220E70 = &D_L01_00220E60;

extern u8 D_L01_002206F0;
extern u8 D_00220648[4];
extern s32 D_0021EE54;

extern void func_00439550(s32, void *);
extern void func_00474260(Moby *, s32, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void hero_find_moby_owner(Moby *, Hero **);
extern void func_005179B0(Hero *);
extern void func_00523B20(Hero *, u8, s32, s16, s32, void *);
extern s32 func_00523B98(Hero *, s32, s32, s32);
extern s32 func_00523BD8(Hero *, s32, s32, u8 *);
extern s32 func_L00_006CF328(Hero *, s32);
extern void func_L01_003EB020(Moby *, Hero *, u8 *);
extern void hero_gun_aim_update(Moby *, Hero *);
extern s32 func_L01_00535D10(s32, void *);

/* Updates a gun that a hero holds: aims it, counts and fires its shots, and runs its sounds and the pad's rumble. */
void func_L01_003EC1F0__pal(Moby *moby) {
    u8 event[0x50];
    Vars *vars = moby->vars;
    Hero *hero;
    s32 kind;

    if (moby->f20 == 0) {
        moby->f30 = 0xFF;
        vars->f42 = 0;
        vars->rumble = -1;
        hero_find_moby_owner(moby, &vars->hero);
        vars->f56 = 1;
        func_00474368(moby, 1, -1);
    }
    hero = vars->hero;
    if (hero->f25CC == 1) {
        hero->f14->f3C(hero, 0x1D, 1, 0, 1);
    }
    if (D_L01_002206F0 != 0 && hero != 0 && hero->f266D == 0 && func_00523B98(hero, 0, 1, 0) == 0
        && func_L00_006CF328(hero, 0) == 0) {
        D_00220648[3] = 1;
        return;
    }
    if (moby->f55 & 2) {
        if (moby->f54 != 1) {
            func_00474260(moby, 1, 2, 0, 0.0f);
        } else if (D_0021EE54 == 1) {
            moby->f48 = 0;
        }
    }
    vars->muzzle = vu0_add_xyz(vu0_turn(*D_L01_00220E70, moby->fC0), moby->position);
    hero_gun_aim_update(moby, hero);
    if (moby->f67 == 1) {
        kind = func_00523BD8(hero, 0, 1, event);
    }
    if (moby->f67 != 0 && (((func_L00_006CF328(hero, 0) != 0 || hero->f3BA != 0) && hero->f2310 >= 0x13)
        || kind == 8 || kind == 4)) {
        vars->f42++;
        vars->f40 = 0x11;
        vars->f5C = 0;
        if (kind == 8) {
            func_L01_003EB020(moby, hero, event);
            moby->f67 = 0;
            vars->f64->f67 = 1;
        } else if (kind == 4 && vars->f56 == 1) {
            func_004E2EF0(4, 0, moby);
            vars->f56 = 0;
        }
    } else {
        if (hero->f3BA != 0 && hero->f22F8 == 1) {
            hero->f22F8 = 0;
            func_00523B20(hero, 2, -1, -1, 0, 0);
        }
        if (func_L00_006CF328(hero, 0) == 0 || hero->f38C == 0) {
            vars->f5C++;
        }
        if (hero->f38C >= 0xD && vars->f5C >= 8) {
            func_005179B0(hero);
        }
        if (vars->f5C >= 0x12) {
            vars->f56 = 1;
        }
        if (vars->f40 <= 0) {
            vars->f42 = 0;
        }
    }
    if (kind != 8 || hero->f265A == 0) {
        if (vars->rumble >= 0) {
            func_00439550(vars->rumble, hero->f2F00);
            vars->rumble = -1;
        }
    }
    if (vars->rumble > 0 && func_L01_00535D10(vars->rumble - 1, hero->f2F00) == 0) {
        vars->rumble = -1;
    }
}
