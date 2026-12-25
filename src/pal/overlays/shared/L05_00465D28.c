/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Hero *);
} HeroMethods;

typedef struct {
    u8 pad0[0x100];
    f32 f100;
    f32 f104;
    f32 f108;
    f32 f10C;
    u8 pad110[0x90];
    s32 f1A0;
} Pad;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *f14;
    u8 pad18[0x3BA - 0x18];
    s16 f3BA;
    u8 pad3BC[0x266D - 0x3BC];
    u8 f266D;
    u8 pad266E[0x2EFC - 0x266E];
    vu0_q *f2EFC;
    Pad *f2F00;
};

typedef struct {
    u8 pad0[0x2B8];
    Hero *f2B8;
    u8 pad2BC[0x2DF - 0x2BC];
    u8 f2DF;
} Vehicle;

typedef struct {
    u8 pad0[0x170];
    Vehicle *f170;
    f32 f174;
    f32 f178;
    u8 pad17C[0x1F0 - 0x17C];
    u8 f1F0;
    u8 pad1F1[3];
    u8 f1F4;
    u8 f1F5;
    u8 pad1F6[2];
    u8 f1F8;
    u8 f1F9;
    u8 f1FA;
    u8 pad1FB[0x266 - 0x1FB];
    u8 f266;
    u8 f267;
    u8 f268;
} Vars;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Model;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    Model *f24;
    u8 pad28[0x98 - 0x28];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *fAC;
    u8 padB0[0x48];
    f32 fF8;
};

extern s32 D_00223220[2];
extern vu0_q D_00239860;
extern s32 D_0021E714;
extern s32 D_0021E718;
extern u8 *D_0021E078;
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern Moby *func_L01_00693958(Hero *, vu0_q *, vu0_q *, s32, s32, f32, f32, f32, f32, f32);
extern void func_L00_005F4188(void *, void *, s32);
extern void func_L01_0053C428(s32, Moby *, s32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 func_00475FB0(f32, f32, f32);
extern s32 func_00453D80(u8 *);
extern void func_L05_00468570(Moby *, vu0_q *, Moby *, u32);
extern void func_L05_00469700(Moby *, Vars *, vu0_q);
extern s32 func_L05_00469C48(Moby *, Vars *, vu0_q, Hero *, s32, s32);
extern vu0_q func_L05_00469018(Moby *, Vars *, Hero *, vu0_q, s32 *, s32, s32);
extern s32 func_L05_00469868(Moby *, Vars *, vu0_q *);
extern s32 func_L01_006BA920(Hero *, s32, u8, s32, vu0_q *, s32);

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Runs the guns of a vehicle's driver: draws a mark on the target in front and one on the point aimed at, reloads, and
 * fires the main gun and, in one mode of the game, the second weapon at its marked targets. */
void func_L05_00465D28(Moby *moby) {
    Vars *vars = moby->fAC;
    Vehicle *vehicle = vars->f170;
    Hero *hero = vehicle->f2B8;
    Pad *pad = NULL;
    vu0_q facing;
    vu0_q place;
    vu0_q way;
    vu0_q reach;
    Moby *target;
    f32 far;
    f32 part;
    u32 color;
    s32 kind;

    if (hero->f3BA == 0) {
        pad = hero->f2F00;
    }
    moby->f98 = 0;
    facing = func_004FF8C0(D_00223220, 1.0f, moby->fF8, -vars->f174);
    target = func_L01_00693958(hero, &moby->f10, &facing, 0, 0, 0.04363323f, 0.08726646f, 70.0f, 0.6981317f, 0.2617994f);
    if (target != NULL) {
        func_L00_005F4188(target, &place, 0);
        color = 0xFF0F0FFF;
        kind = 0x26;
        part = distance(hero->f2EFC[0], place) / 150.0f;
        func_L01_0053C428(hero->f14->f4C(hero), moby, color, &place, kind, -1, 4, fabs_asm(1.0f - part * 0.6f), 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
    reach = vu0_const_x(0x42200000);
    way = vu0_scale_xyz(facing, reach);
    place = vu0_add_xyz(moby->f10, way);
    if (func_004416B0(&moby->f10, &place, 0, moby, 0)) {
        far = distance(moby->f10, D_00239860) / 40.0f;
    } else {
        far = 1.0f;
    }
    if (far < vars->f178) {
        vars->f178 = func_00475FB0(vars->f178, far, 0.23861672f);
    } else {
        vars->f178 = func_00475FB0(vars->f178, far, 0.034792762f);
    }
    place = vu0_add_xyz(moby->f10, vu0_scale_xyz(way, vu0_load_x(vars->f178)));
    color = 0xFF0FFF0F;
    kind = 0x26;
    part = distance(hero->f2EFC[0], place) / 150.0f;
    func_L01_0053C428(hero->f14->f4C(hero), moby, color, &place, kind, -1, 4, fabs_asm(0.9f - part * 0.65f), 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    if (func_00453D80(&vars->f1F5) && vars->f1F4 < 8) {
        vars->f1F5 = 25;
        vars->f1F4++;
    }
    if (vars->f1F4 != 0) {
        s32 count = vars->f1F8 + 1;

        if (count > 10) {
            count = 10;
        }
        vars->f1F8 = count;
    } else {
        vars->f1F8 = 0;
    }
    if (pad != NULL && (pad->f1A0 & 0x28) && vars->f1F0 == 0 && vars->f1F4 != 0 && vars->f1F8 >= 3) {
        if (D_0021E714 == 1 && D_0021E078 != 0 && D_0021E078[0x20] == 0) {
            vars->f1F4--;
        }
        vars->f1F5 = 25;
        func_L05_00468570(moby, &place, target, 0xFFFFFFFF);
    }
    if (D_0021E714 == 0 && D_0021E718 == 0) {
        s32 fire = 0;
        s32 found;

        func_L05_00469700(moby, vars, facing);
        if (hero->f3BA == 0) {
            if (pad->f1A0 & 4) {
                fire = 1;
            }
        } else {
            vars->f1FA = 0;
        }
        found = func_L05_00469C48(moby, vars, facing, hero, fire, 1);
        func_L05_00469018(moby, vars, hero, facing, NULL, found, 1);
        func_00453D80(&vars->f268);
        if (!fire && vars->f268 == 0) {
            s32 other = func_L05_00469868(moby, vars, &place);

            if (other != 0 || (vars->f1FA != 0 && vars->f266 == 0)) {
                func_L01_006BA920(hero, 10, vehicle->f2DF, other, &place, 0);
                vehicle->f2DF = (vehicle->f2DF + 1) % 6;
                vars->f268 = 7;
                vars->f266 = 12;
                vars->f267 = 12;
            }
        }
        vars->f1FA = fire;
    }
    moby->f98 = moby->f24->f10;
}
