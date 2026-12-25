/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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
    u8 pad0[0x2BC];
    Hero *f2BC;
    u8 pad2C0[0x2DF - 0x2C0];
    u8 f2DF;
    u8 pad2E0[8];
    f32 f2E8;
} Vehicle;

typedef struct {
    u8 pad0[0x170];
    Vehicle *f170;
    u8 pad174[0x1F6 - 0x174];
    u8 f1F6;
    u8 f1F7;
    u8 f1F8;
    u8 f1F9;
    u8 f1FA;
    u8 pad1FB[0x230 - 0x1FB];
    s32 f230[12];
    s32 f260;
    u8 f264;
    u8 f265;
    u8 f266;
    u8 f267;
    u8 f268;
    u8 pad269[7];
    f32 f270;
    f32 f274;
    f32 f278;
    f32 f27C;
    vu0_q f280;
    vu0_q f290;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x67 - 0x20];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
    vu0_q fF0;
};

extern vu0_q D_L05_003A2C70[];
vu0_q *D_L05_00221848 = D_L05_003A2C70;
s32 D_L05_0022187C = 1;
extern s32 D_L05_00221878;
extern s32 D_L05_00222ABC;
extern s32 D_L05_00222AC4;
extern s32 D_L05_00222AC8;
extern s32 D_00223220[2];
extern s32 D_0021E714;
extern u8 *match_rules;
extern void func_L05_00469940(Moby *, Vars *);
extern void func_L01_00522D40(s32, vu0_q, vu0_q *, s32, s32, s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern void func_L05_00469700(Moby *, Vars *, vu0_q);
extern Pad *vehicle_turret_aim_from_pad(Moby *, Vars *, Hero *, f32 *, f32 *, f32 *, f32 *);
extern void func_L05_00468C60(Moby *, Vars *);
extern s32 func_L05_00469C48(Moby *, Vars *, vu0_q, Hero *, s32, s32);
extern vu0_q lock_on_draw_marks(Moby *, Vars *, Hero *, vu0_q, s32 *, s32, s32);
extern s32 func_00453D80(u8 *);
extern s32 lock_on_take_target(Moby *, Vars *, vu0_q *);
extern s32 func_L01_006BA920(Hero *, s32, u8, s32, vu0_q *, s32);

/* Runs the gun of a vehicle's second seat: the local gunner turns it, marks targets and fires at them; without one it rests. */
void func_L05_00469ED0(Moby *moby) {
    vu0_q place;
    Vars *vars = moby->fAC;
    Vehicle *vehicle = vars->f170;
    Hero *hero = vehicle->f2BC;

    if (hero->f266D != 0) {
        if (D_L05_00222ABC != 0) {
            if (D_L05_00221878 != 0) {
                D_L05_00222AC8 = 2;
            } else if (D_L05_0022187C != 0) {
                D_L05_00222AC8 = 2;
                D_L05_00222AC4 = 2;
            } else {
                D_L05_00222AC8 = 0;
            }
        }
        if (vars->f264 == 0x40 || vars->f264 == 0x7F) {
            vars->f270 = ((f32 *)&moby->fF0)[2];
            vars->f274 = 0.0f;
            vars->f278 = 0.0f;
            vars->f27C = 0.0f;
            vars->f267 = 0;
            vars->f268 = 0;
            vars->f265 = 0;
            vars->f1FA = 0;
            vars->f266 = 3;
            func_L05_00469940(moby, vars);
            vars->f264 = hero->f14->f4C(hero);
            func_L01_00522D40(hero->f14->f4C(hero), hero->f2EFC[0], &hero->f2EFC[1], 1, 0, 0);
            vars->f280 = vu0_sub_xyz(hero->f2EFC[0], moby->f10);
            vars->f290 = hero->f2EFC[1];
        } else {
            s32 fire = 0;
            vu0_q facing = func_004FF8C0(D_00223220, 1.0f, vars->f270, -vars->f274);
            Pad *pad;

            func_L05_00469700(moby, vars, facing);
            pad = vehicle_turret_aim_from_pad(moby, vars, hero, &vars->f270, &vars->f278, &vars->f274, &vars->f27C);
            if (hero->f3BA == 0) {
                if (pad->f1A0 & 0x28) {
                    fire = 1;
                }
            } else {
                vars->f1FA = 0;
            }
            func_L05_00468C60(moby, vars);
            if (vehicle->f2E8 > 0.0f) {
                s32 found = func_L05_00469C48(moby, vars, facing, hero, fire, 0);

                place = lock_on_draw_marks(moby, vars, hero, facing, &vars->f260, found, 0);
                func_00453D80(&vars->f268);
                if (func_00453D80(&vars->f1F7) && vars->f1F6 < 6) {
                    vars->f1F7 = 50;
                    vars->f1F6++;
                }
                if (vars->f1F6 != 0) {
                    s32 count = vars->f1F9 + 1;

                    if (count > 10) {
                        count = 10;
                    }
                    vars->f1F9 = count;
                } else {
                    vars->f1F9 = 0;
                }
                if (!fire && vars->f268 == 0 && vars->f1F6 != 0 && vars->f1F9 >= 3) {
                    s32 target = lock_on_take_target(moby, vars, &place);

                    if (target != 0 || (vars->f1FA != 0 && vars->f266 == 0)) {
                        if (D_0021E714 == 1 && match_rules != 0 && match_rules[0x20] == 0) {
                            vars->f1F6--;
                        }
                        vars->f1F7 = 50;
                        func_L01_006BA920(hero, 10, vehicle->f2DF, target, &place, 0);
                        vehicle->f2DF = (vehicle->f2DF + 1) % 6;
                        vars->f268 = 7;
                        vars->f266 = 12;
                        vars->f267 = 12;
                    }
                }
            }
            vars->f1FA = fire;
        }
    } else if (vars->f264 == 0x40) {
        s32 count = D_0021E714 == 1 ? 6 : 12;
        s32 i;

        vars->f266 = 0;
        vars->f267 = 0;
        vars->f268 = 0;
        vars->f265 = 0;
        vars->f1FA = 0;
        for (i = 0; i < count; i++) {
            vars->f230[i] = 0;
        }
        vars->f264 = 0x7F;
        vars->f280 = vu0_turn(D_L05_00221848[1], moby->fC0);
        vars->f290 = moby->fF0;
    } else if (vars->f264 != 0x7F && moby->f67 == 9) {
        Pad *pad = hero->f2F00;

        pad->f108 = 0.0f;
        pad->f10C = 0.0f;
        pad->f100 = 0.0f;
        pad->f104 = 0.0f;
    }
}
