/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Hero *, s32, s32, s32, s32);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *f14;
    u8 pad18[8];
    vu0_q f20;
    u8 pad30[0x3EC - 0x30];
    f32 f3EC;
    u8 pad3F0[0x5F0 - 0x3F0];
    Moby *f5F0;
    u8 pad5F4[0x1848 - 0x5F4];
    Moby *f1848;
    u8 pad184C[0x25CC - 0x184C];
    s32 f25CC;
    u8 pad25D0[0x265A - 0x25D0];
    u8 f265A;
    u8 pad265B[0x266D - 0x265B];
    u8 f266D;
    u8 pad266E[0x26E4 - 0x266E];
    void *f26E4;
    u8 pad26E8[0x2F00 - 0x26E8];
    void *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
};

typedef struct {
    vu0_q f0[6];
    vu0_q f60;
    vu0_q f70;
    f32 f80;
    u8 pad84[4];
    Hero *f88;
    u8 pad8C[4];
    s32 f90;
    u8 pad94[4];
    s16 f98;
    s16 f9A;
    u8 pad9C[4];
    s32 fA0;
    s32 fA4;
    s32 fA8;
    u8 fAC;
    u8 fAD;
    u8 padAE;
    u8 fAF;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x55 - 0x21];
    u8 f55;
    u8 pad56[0x74 - 0x56];
    u16 f74;
    u8 pad76[0xAC - 0x76];
    Vars *fAC;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
};

typedef struct {
    u8 pad0[0x210];
    u16 f210[8][9];
} Counts;

extern Counts match_stats;
extern u8 D_003CEEB0[];
extern void hero_find_moby_owner(Moby *, Hero **);
extern s32 func_004312A8(Moby *);
extern void func_0054AEA0(Hero *);
extern void func_00431730(Moby *);
extern s32 weapon_get_level(void *, s32);
extern void func_00549840(Moby *, s32, s32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 func_005229E0(Hero *, s32, s32, u8 *);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern s32 func_004535A0(f32 *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_00438F58(s32, void *);
extern s32 func_00431568(Moby *, vu0_q, vu0_q *);
extern void weapon_add_ammo(void *, s32, s32);
extern s32 func_00546940(s32);
extern f32 func_00548580(s32);
extern s32 func_00438D38(void *, void *);
extern void func_005165F8(Hero *, s32);
extern void func_004319A8(vu0_q, vu0_q);
extern s32 func_00453568(u8 *);
extern void func_004315B0(Moby *, u8 *);

static __inline__ s32 first_frame(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ vu0_q upward(void) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return up[0];
}

static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* Runs a hero's six-barrel launcher: shows the loaded barrels, waits for the fire button, fires them one after the other and loads again. */
void multi_launcher_update(Moby *moby) {
    u8 shot[0x50];
    vu0_q axes[3];
    vu0_q muzzle;
    Vars *vars = moby->fAC;
    s32 action;
    s32 i;

    if (moby->f20 == 0) {
        hero_find_moby_owner(moby, &vars->f88);
    }
    if (!func_004312A8(moby)) {
        return;
    }
    if (vars->f88->f266D == 0) {
        func_0054AEA0(vars->f88);
    }
    func_00431730(moby);
    func_00549840(moby, 10, weapon_get_level(vars->f88->f26E4, 10));
    moby->f74 = 0;
    for (i = 0; i < vars->fAD; i++) {
        moby->f74 |= 1 << i;
    }
    moby_joint_world_position(moby, 0, &muzzle);
    action = func_005229E0(vars->f88, 0, 1, shot);
    switch (moby->f20) {
    case 0:
        moby_set_state(moby, 1, -1);
        vars->f98 = -1;
        vars->fA0 = 5;
        vars->fAD = 6;
        vars->fA8 = -1;
        vars->f9A = 0;
        vars->f90 = 0;
        vars->f80 = 0.0f;
        vars->fA4 = 0;
    case 1:
        if (moby->f55 & 2) {
            moby_set_anim(moby, 1, 4, 0.0f);
        }
        func_004535A0(&vars->f80);
        if (vars->f88->f25CC == 1) {
            vars->f88->f14->f3C(vars->f88, 0x1D, 0, 0, 1);
        }
        if (vars->f88->f5F0 != 0) {
            vars->f88->f1848 = vars->f88->f5F0;
        }
        if (action == 8) {
            moby_set_state(moby, 2, -1);
        } else if (action == 4) {
            sound_play_moby(2, 0, moby);
        }
        if (action != 8 || vars->f88->f265A == 0) {
            if (vars->fA8 >= 0) {
                func_00438F58(vars->fA8, vars->f88->f2F00);
                vars->fA8 = -1;
            }
        }
        if (moby->f20 != 2) {
            break;
        }
    case 2:
        if (first_frame(moby)) {
            u8 blocked;

            axes[2] = upward();
            axes[0] = vars->f88->f20;
            axes[1] = cross(axes[2], axes[0]);
            axes[0] = cross(axes[1], axes[2]);
            blocked = func_00431568(moby, muzzle, axes) ^ 1;
            if (blocked) {
                weapon_add_ammo(vars->f88->f26E4, 10, 1);
                moby_set_state(moby, 1, -1);
                sound_play_moby(3, 0, moby);
                break;
            }
            sound_play_moby(0, 0, moby);
            match_stats.f210[vars->f88->f2F10][func_00546940(10)]++;
            vars->f80 = func_00548580(10);
            vars->f9A = 15;
            vars->fA8 = func_00438D38(D_003CEEB0, vars->f88->f2F00);
            vars->f60 = axes[0];
            moby_set_anim(moby, 2, 0, 0.0f);
            func_005165F8(vars->f88, -1);
            func_004319A8(moby->f10, axes[0]);
        }
        if (func_00453568(&vars->fAF)) {
            vars->fAF = 6;
            func_004315B0(moby, shot);
            if (func_00453568(&vars->fAD)) {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (first_frame(moby) && vars->f88 != 0) {
            vars->fAC = vars->f88->f3EC * 0.7f;
        }
        if (func_00453568(&vars->fAC)) {
            moby_set_anim(moby, 1, 15, 0.0f);
            if (vars->fAD == 0) {
                vars->fAD = 6;
            }
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby->f55 & 2) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
