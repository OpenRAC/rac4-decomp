/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    void (*setState)(Hero *, s32, s32, s32, s32);
} HeroOps;

struct Hero {
    u8 pad0[0x14];
    HeroOps *ops;
    u8 pad18[0x38C - 0x18];
    s32 heldTime;
    u8 pad390[0x3BA - 0x390];
    s16 f3BA;
    u8 pad3BC[0x22F8 - 0x3BC];
    u8 f22F8;
    u8 pad22F9[0x2310 - 0x22F9];
    s32 f2310;
    u8 pad2314[0x25CC - 0x2314];
    s32 state;
    u8 pad25D0[0x265A - 0x25D0];
    u8 f265A;
    u8 pad265B[0x266D - 0x265B];
    u8 f266D;
    u8 pad266E[0x2F00 - 0x266E];
    s32 f2F00;
};

typedef struct {
    vu0_q muzzle;
    u8 pad10[0x30];
    s16 wait;
    u16 shots;
    s32 icon;
    Hero *hero;
    u8 pad4C[0xA];
    s16 ready;
    u8 pad58[4];
    s32 idle;
    u8 pad60[4];
    Moby *shot;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31[0x17];
    s32 f48;
    u8 pad4C[8];
    u8 anim;
    u8 f55;
    u8 pad56[0x11];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
};

typedef struct {
    u8 pad0[0x50];
} Aim;

extern s32 D_0021E824;
extern u8 D_00220640;
extern u8 D_00220648[4];
extern vu0_q D_00220DB0;
vu0_q *D_00220DC0 = &D_00220DB0;

extern void func_00438F58(s32, s32);
extern void moby_set_anim_flags(Moby *, s32, s32, s32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void hero_find_moby_owner(Moby *, Hero **);
extern void func_005168E0(Hero *);
extern void func_00522928(Hero *, u8, s32, s16, s32, void *);
extern s32 func_005229A0(Hero *, s32, s32, s32);
extern s32 func_005229E0(Hero *, s32, s32, Aim *);
extern s32 func_L00_006CB920(Hero *, s32);
extern void func_L01_003EA770(Moby *, Hero *, Aim *);
extern void hero_gun_aim_update(Moby *, Hero *);
extern s32 func_L01_005337D0(s32, s32);

/* Updates a hand-held weapon: places its muzzle, fires on the button and drives its icon.
 * input is read before it is set where f67 is not 1, as on the disc. */
void func_L01_003EB940(Moby *moby) {
    Aim aim;
    Vars *vars = moby->vars;
    Hero *hero;
    s32 input;

    if (moby->state == 0) {
        moby->f30 = 0xFF;
        vars->shots = 0;
        vars->icon = -1;
        hero_find_moby_owner(moby, &vars->hero);
        vars->ready = 1;
        moby_set_state(moby, 1, -1);
    }
    hero = vars->hero;
    if (hero->state == 1) {
        hero->ops->setState(hero, 0x1D, 1, 0, 1);
    }
    if (D_00220640 != 0 && hero != 0 && hero->f266D == 0 && func_005229A0(hero, 0, 1, 0) == 0 &&
        func_L00_006CB920(hero, 0) == 0) {
        D_00220648[3] = 1;
        return;
    }
    if (moby->f55 & 2) {
        if (moby->anim != 1) {
            moby_set_anim_flags(moby, 1, 2, 0, 0.0f);
        } else if (D_0021E824 == 1) {
            moby->f48 = 0;
        }
    }
    vars->muzzle = vu0_add_xyz(vu0_turn(*D_00220DC0, moby->basis), moby->pos);
    hero_gun_aim_update(moby, hero);
    if (moby->f67 == 1) {
        input = func_005229E0(hero, 0, 1, &aim);
    }
    if (moby->f67 != 0 &&
        (((func_L00_006CB920(hero, 0) != 0 || hero->f3BA != 0) && hero->f2310 >= 0x17) || input == 8 || input == 4)) {
        vars->wait = 20;
        vars->shots++;
        vars->idle = 0;
        if (input == 8) {
            func_L01_003EA770(moby, hero, &aim);
            moby->f67 = 0;
            vars->shot->f67 = 1;
        } else if (input == 4 && vars->ready == 1) {
            sound_play_moby(4, 0, moby);
            vars->ready = 0;
        }
    } else {
        if (hero->f3BA != 0 && hero->f22F8 == 1) {
            hero->f22F8 = 0;
            func_00522928(hero, 2, -1, -1, 0, 0);
        }
        if (func_L00_006CB920(hero, 0) == 0 || hero->heldTime == 0) {
            vars->idle++;
        }
        if (hero->heldTime >= 16 && vars->idle >= 9) {
            func_005168E0(hero);
        }
        if (vars->idle >= 21) {
            vars->ready = 1;
        }
        if (vars->wait <= 0) {
            vars->shots = 0;
        }
    }
    if (input != 8 || hero->f265A == 0) {
        if (vars->icon >= 0) {
            func_00438F58(vars->icon, hero->f2F00);
            vars->icon = -1;
        }
    }
    if (vars->icon > 0 && func_L01_005337D0(vars->icon - 1, hero->f2F00) == 0) {
        vars->icon = -1;
    }
}
