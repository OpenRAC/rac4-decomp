/* cflags: -G16 -ffast-math @divpad -mvu0-use-vf0-vf4 -fno-thread-jumps */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*f4C)(Hero *);
} HeroMethods;

typedef struct {
    u8 pad0[0x10C];
    f32 f10C;
    u8 pad110[0x134 - 0x110];
    f32 f134;
    u8 pad138[0x13C - 0x138];
    f32 f13C;
} Pad;

typedef struct {
    u8 pad0[0x64];
    u8 f64;
    u8 f65;
} HeroMark;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *f14;
    u8 pad18[0x20 - 0x18];
    vu0_q f20;
    u8 pad30[0xA0 - 0x30];
    vu0_q fA0;
    u8 padB0[0x5F0 - 0xB0];
    Moby *f5F0;
    u8 pad5F4[0x1848 - 0x5F4];
    Moby *f1848;
    u8 pad184C[0x19FC - 0x184C];
    Moby *f19FC;
    u8 pad1A00[0x1A20 - 0x1A00];
    f32 f1A20;
    u8 pad1A24[0x1A50 - 0x1A24];
    u16 f1A50;
    u8 pad1A52[0x1A90 - 0x1A52];
    f32 f1A90;
    u8 pad1A94[0x1B08 - 0x1A94];
    f32 f1B08;
    s32 f1B0C;
    u8 pad1B10[0x2314 - 0x1B10];
    s32 f2314;
    u8 pad2318[0x25CC - 0x2318];
    s32 f25CC;
    u8 pad25D0[0x265A - 0x25D0];
    u8 f265A;
    u8 pad265B[0x2665 - 0x265B];
    u8 f2665;
    u8 pad2666[0x266D - 0x2666];
    u8 f266D;
    u8 pad266E[0x2ECE - 0x266E];
    u8 f2ECE;
    u8 pad2ECF;
    u8 f2ED0;
    u8 pad2ED1[0x2EF0 - 0x2ED1];
    HeroMark *f2EF0;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    Pad *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
};

typedef struct {
    s16 was_scoped;
    s16 f2;
    f32 f4;
    f32 wide_angle;
    f32 zoom_angle;
    u8 pad10[0x2D - 0x10];
    u8 f2D;
    s16 f2E;
    s32 f30;
    u8 pad34[0x37 - 0x34];
    u8 f37;
    u8 pad38[0x40 - 0x38];
    Hero *hero;
    u8 pad44[0x60 - 0x44];
    u8 shown;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[2];
    u8 f23;
    u8 pad24[0x31 - 0x24];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x48 - 0x36];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    u8 f54;
    u8 f55;
    u8 pad56[0xAC - 0x56];
    Vars *fAC;
};

typedef struct {
    u8 pad0[0x86];
    s16 f86;
} View;

typedef struct {
    u8 pad0[0x50];
    View *f50;
    u8 pad54[0x470 - 0x54];
} Slot;

f32 D_00220FC0[4] = {0.03f, 0.03f, 0.03f, 0.03f};
f32 D_00220FD0[4] = {0.4f, 0.4f, 0.4f, 0.4f};
f32 D_00220FF0[4] = {0.0261799395f, 0.0261799395f, 0.0261799395f, 0.0261799395f};
extern f32 D_00222880[4];
extern f32 D_00222890[4];
extern f32 D_002228A0[4];
extern s32 current_level;
extern s32 D_0021E824;
extern s32 D_0021EC14;
extern u16 D_001F6068[];
extern u8 D_00220643;
extern u8 D_00220648[4];
extern s32 D_0024AEF0[];
typedef struct {
    u8 pad0[0xA8];
    u8 fA8[4];
} Options;

extern Options D_00171D38;
extern Slot cameras[];
extern Hero *hero_pointers[];

extern s32 message_request_once_after_delay(s32, s32, s32, s32);
extern void moby_set_anim_flags(Moby *, s32, s32, s32, f32);
extern void func_L01_00413A98(Moby *, Hero *, Vars *);
extern void func_L01_00413AE8(Moby *, Hero *);
extern s32 func_00525190(Hero *);
extern u32 hud_pulse_color(f32 *, s32 *, s32, f32);
extern void func_L01_00539B70(s32, Moby *, u32, const vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void hero_find_moby_owner(Moby *, Hero **);
extern void func_L01_00413D30(Moby *, Hero *);
extern s32 func_005229A0(Hero *, s32, s32, s32);
extern s32 func_L00_006CB920(Hero *, s32);
extern s32 func_L00_0061E658(s32);
extern void water_start_ripple_patch(s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_004E1A58(Moby *, s32);
extern void func_0043A118(s32, s32, s32, f32, f32, f32, f32);
extern void func_004E2C88(s32);
extern void func_L01_00413990(Hero *, s32);
extern void func_L01_004116C0(Moby *);
extern s32 func_005229E0(Hero *, s32, s32, u8 *);
extern void func_L01_004131D8(Moby *, Hero *, u8 *);
extern void func_L01_00413928(Moby *);
extern void func_L01_00413950(Vars *, Pad *);
extern s32 func_004535A0(f32 *);
extern void func_L01_00412630(Moby *, Hero *);

/* Whether there is a hero and the word at +0x2314 is 3. */
static inline s32 is_out(Hero *hero) {
    s32 out = 0;

    if (hero != 0) {
        out = hero->f2314 == 3;
    }
    return out;
}

/* Whether there is a hero in state 0x1D. */
static inline s32 is_busy(Hero *hero) {
    s32 busy = 0;

    if (hero != 0) {
        busy = hero->f25CC == 0x1D;
    }
    return busy;
}

/* Whether the hero is in state 1 or 0x1D, or one of two aim bytes is set. */
static inline s32 is_aiming(Hero *hero) {
    s32 aiming = 0;

    if (hero->f25CC == 1 || hero->f25CC == 0x1D || hero->f2ECE != 0 || hero->f2ED0 != 0) {
        aiming = 1;
    }
    return aiming;
}

/* The zoom angle after a step of the pad's zoom, faster when the game mode is 1. */
static inline f32 turned(f32 angle, f32 zoom) {
    f32 rate = 0.15f;

    if (D_0021E824 != 1) {
        rate = 0.02f;
    }
    angle -= zoom * rate;
    return angle;
}

/* Updates the scoped rifle of a hero: the marker on its target, the zoom from the pad, the scope's sounds and spread, and firing. */
void scoped_rifle_update(Moby *moby) {
    vu0_q scratch[3];
    vu0_q delta;
    u8 shot[0x50];
    Vars *vars;
    Hero *hero;
    u8 shown;

    if (current_level != 1 && D_0021E824 != 1 && D_001F6068[0] == 0) {
        message_request_once_after_delay(0x2F88, 0x65E, 0x28, 2);
        message_request_once_after_delay(0x2F2C, 0x611, 0x28, 2);
    }
    vars = moby->fAC;
    hero = vars->hero;
    shown = 0;
    if (moby->f31 != 0 && (f32)moby->f23 > 20.0f) {
        shown = 1;
    }
    vars->shown = shown;
    if (moby->f55 & 2) {
        if (moby->f54 != 1) {
            moby_set_anim_flags(moby, 1, 2, 0, 0.0f);
        } else if (D_0021E824 == 1) {
            moby->f48 = 0;
        }
    }
    if ((u8)is_out(hero)) {
        func_L01_00413A98(moby, hero, vars);
        return;
    }
    if ((u8)is_busy(hero) && moby->f20 != 0) {
        func_L01_00413AE8(moby, hero);
    } else if (hero != 0) {
        if (func_00525190(hero) != 0) {
            Moby *target = hero->f19FC;
            s32 ahead = 0;
            u32 color;
            Slot *slots;

            if (target != 0 && target->f20 != 0xFE && target->f20 != 0xFD && (target->f34 & 0x1000) && hero->f1A20 >= 1.0f) {
                delta = vu0_sub_xyz(target->f10, hero->fA0);
                scratch[0] = vu0_dot_xyz(delta, hero->f20);
                ahead = 0.0f <= vu0_read_x(scratch[0]);
            }
            color = hud_pulse_color(&hero->f1B08, &hero->f1B0C, ahead, 150.0f);
            if (D_0021E824 != 1) {
                slots = cameras;
                if (slots[hero->f14->f4C(hero)].f50->f86 != 23 && slots[hero->f14->f4C(hero)].f50->f86 != 19 && slots[hero->f14->f4C(hero)].f50->f86 != 20 && hero->f266D != 0) {
                    func_L01_00539B70(hero->f14->f4C(hero), moby, color, 0, 3, -1, 4, 0.75f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                }
            }
        }
        if (hero != 0 && hero->f266D != 0) {
            D_0024AEF0[0] = 0;
        }
    }

    switch (moby->f20) {
    case 0:
        hero_find_moby_owner(moby, &vars->hero);
        hero = vars->hero;
        func_L01_00413D30(moby, hero);
        break;
    case 1: {
        f32 zoom, ratio;
        s32 i, action;

        if (D_00220643 != 0 && hero != 0 && hero->f266D == 0 && func_005229A0(hero, 0, 1, 0) == 0 && func_L00_006CB920(hero, 0) == 0) {
            D_00220648[3] = 1;
            return;
        }
        if (hero->f25CC == 1 && !(hero->f266D != 0 && (func_L00_0061E658(hero->f14->f4C(hero)) & 0x10))) {
            hero->f14->f3C(hero, 0x1D, 1, 0, 1);
        }
        if ((u8)is_aiming(hero)) {
            if (vars->was_scoped == 0 && hero->f266D != 0) {
                D_0021EC14 = 0;
            }
            vars->was_scoped = 1;
            vars->f37 = 1;
        } else {
            vars->f37 = 0;
        }
        if (hero->f5F0 != 0) {
            hero->f1848 = hero->f5F0;
        }
        if ((u8)is_aiming(hero)) {
            if (hero->f266D != 0) {
                water_start_ripple_patch(hero->f14->f4C(hero), 2);
            }
            if (D_00171D38.fA8[hero->f2F10] != 0) {
                zoom = -hero->f2F00->f10C;
            } else {
                zoom = hero->f2F00->f134;
                if (zoom < hero->f2F00->f13C) {
                    zoom = -hero->f2F00->f13C;
                }
                if (zoom > 0.66f) {
                    zoom = 1.0f;
                }
                if (zoom < -0.66f) {
                    zoom = -1.0f;
                }
            }
            if (fabs_asm(zoom) >= 1.0f) {
                zoom += zoom;
            }
            if (zoom > 0.0f && vars->zoom_angle > 0.17453292f) {
                if (hero->f266D != 0 && vars->f2D == 1) {
                    sound_play_moby(2, 4, moby);
                    vars->f2D = 2;
                }
                vars->zoom_angle = turned(vars->zoom_angle, zoom);
            } else if (zoom < 0.0f && vars->zoom_angle < vars->wide_angle) {
                if (hero->f266D != 0 && vars->f2D == 1) {
                    sound_play_moby(3, 4, moby);
                    vars->f2D = 3;
                }
                vars->zoom_angle = turned(vars->zoom_angle, zoom);
            } else {
                func_004E1A58(moby, 1);
                vars->f2D = 1;
            }
            zoom = vars->wide_angle < vars->zoom_angle ? vars->wide_angle : vars->zoom_angle;
            zoom = zoom < 0.17453292f ? 0.17453292f : zoom;
            vars->zoom_angle = zoom;
            if (hero->f266D != 0) {
                func_0043A118(hero->f14->f4C(hero), 0, 3, zoom, 0.02f, 0.2f, 0.0f);
            }
            if (hero->f266D != 0) {
                func_004E2C88(0);
                for (i = 0; i < 10; i++) {
                    if (hero_pointers[i] != 0 && hero_pointers[i] != hero && hero_pointers[i]->f2EF0 != 0) {
                        hero_pointers[i]->f2EF0->f64 = 0xFF;
                        hero_pointers[i]->f2EF0->f65 = 0xFF;
                    }
                }
            }
            vars->hero->f1A90 = 196.65f;
            vars->hero->f1A50 |= 0x20;
        } else {
            func_004E1A58(moby, 1);
            if (vars->was_scoped != 0) {
                if (D_0021E824 == 1) {
                    vars->zoom_angle = vars->wide_angle + (0.17453292f - vars->wide_angle) * 0.65f;
                } else {
                    vars->zoom_angle = vars->wide_angle + (0.17453292f - vars->wide_angle) * 0.25f;
                }
                func_L01_00413990(hero, 1);
            }
            vars->hero->f1A90 = 75.0f;
            vars->hero->f1A50 &= ~0x20;
        }
        func_L01_004116C0(moby);
        ratio = (vars->zoom_angle - 0.17453292f) / (vars->wide_angle - 0.17453292f);
        if (hero->f266D != 0) {
            i = hero->f14->f4C(hero);
            D_00222890[i] = (D_00220FC0[i] - 0.03f) * ratio + 0.03f;
            D_002228A0[i] = (D_00220FD0[i] - 0.4f) * ratio + 0.4f;
            D_00222880[i] = (D_00220FF0[i] - 0.010471975f) * ratio + 0.010471975f;
        }
        vars->f30 = 0;
        action = func_005229E0(hero, 0, 1, shot);
        if (action == 8) {
            func_L01_004131D8(moby, hero, shot);
        } else if (action == 4) {
            func_L01_00413928(moby);
        }
        if (action != 8 || hero->f265A == 0) {
            func_L01_00413950(vars, hero->f2F00);
        }
        break;
    }
    case 2:
        hero->f2665 = 1;
        if (func_004535A0(&vars->f4) != 0) {
            hero->f2665 = 0;
            moby->f20 = 1;
        }
        break;
    }
    func_L01_00412630(moby, hero);
}
