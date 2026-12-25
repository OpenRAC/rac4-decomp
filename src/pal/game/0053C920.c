#include "common.h"
#include "vu0.h"

typedef struct Hero Hero;

typedef struct Methods {
    u8 pad0[0x3C];
    void (*change)(Hero *, s32, s32, s32, s32);
} Methods;

typedef struct Moby {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x33];
    u8 f54;
} Moby;

typedef struct Pad {
    u8 pad0[0x1A0];
    union {
        s32 held;
        u64 both;
    } u;
} Pad;

typedef struct PadWords {
    u8 pad0[0x1A4];
    s32 f1A4;
} PadWords;

struct Hero {
    u8 pad0[0x14];
    Methods *f14;
    u8 pad18[0xD8];
    vu0_q fF0;
    u8 pad100[0x1CC];
    f32 f2CC;
    u8 pad2D0[0x20];
    s32 f2F0;
    u8 pad2F4[4];
    s16 f2F8;
    u8 pad2FA[4];
    s16 f2FE;
    u8 pad300[0x70];
    s32 f370;
    u8 pad374[0x46];
    s16 f3BA;
    u8 pad3BC[6];
    s16 f3C2;
    u8 pad3C4[0xC];
    u64 f3D0;
    u8 pad3D8[0x60];
    u8 f438;
    u8 pad439[0x73];
    s32 f4AC;
    u8 pad4B0[0x19C];
    s32 f64C;
    u8 pad650[8];
    f32 f658;
    u8 pad65C[0xF4];
    vu0_q f750;
    u8 pad760[0x10EC];
    s16 f184C;
    u8 pad184E[0x292];
    s32 f1AE0;
    u8 pad1AE4[0x228];
    u8 f1D0C;
    u8 pad1D0D;
    u8 f1D0E;
    u8 pad1D0F[0x35];
    s32 f1D44;
    u8 pad1D48[0x160];
    s32 f1EA8;
    u8 pad1EAC[0x18];
    f32 f1EC4;
    u8 pad1EC8[0x10];
    f32 f1ED8;
    u8 pad1EDC[2];
    u8 f1EDE;
    u8 pad1EDF[0x35];
    s32 f1F14;
    u8 pad1F18[0x3D8];
    Moby *f22F0;
    u8 pad22F4[0xC];
    s32 f2300;
    u8 pad2304[6];
    u8 f230A;
    u8 pad230B[5];
    s32 f2310;
    s32 f2314;
    s32 f2318;
    u8 pad231C[0x1B4];
    vu0_q f24D0;
    u8 pad24E0[0xE4];
    f32 f25C4;
    u8 pad25C8[4];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x80];
    u8 f2658;
    u8 pad2659;
    u8 f265A;
    u8 pad265B[9];
    u8 f2664;
    u8 f2665;
    u8 pad2666[0x7E];
    u8 *f26E4;
    u8 pad26E8[0x6EC];
    s32 f2DD4;
    u8 pad2DD8[0x78];
    s16 f2E50;
    s16 f2E52;
    s16 f2E54;
    u8 pad2E56[0x78];
    u8 f2ECE;
    u8 f2ECF;
    u8 f2ED0;
    u8 pad2ED1[0x17];
    s32 f2EE8;
    u8 pad2EEC[4];
    Moby *f2EF0;
    u8 pad2EF4[0xC];
    Pad *f2F00;
    u8 pad2F04[0xC];
    s32 f2F10;
    u8 pad2F14[0xB4];
    u8 f2FC8;
};

typedef struct Attack {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x18];
} Attack;

typedef struct Options {
    u8 pad0[0xA8];
    u8 fA8[8];
} Options;

extern s32 func_00490330(s32, s32, s32 *, Pad *);
extern s32 func_004913B8(s32, s32);
extern s32 func_0051BF70(Hero *, Moby *);
extern void func_00523DF0(Hero *, s32);
extern void func_00524030(Hero *, s32, s32, s32, f32);
extern s32 func_004902C0(Pad *);
extern s32 func_00549430__pal(u8 *, s32);
extern void func_0053C868(Hero *);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00513728(Hero *, s32);
extern s32 func_00523B98(Hero *, s32, s32, s32);
extern void func_005176C8(Hero *, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern s32 func_0054A308(u8 *, s32);
extern s32 func_00453D20(s16 *);

extern Options D_00171DB8;
extern Attack D_003D3A68[];
extern s32 D_0021EE54;

static inline void change_state(Hero *hero, s32 state)
{
    hero->f14->change(hero, state, 1, 0, 1);
}

/* Whether the hero stands still, or as good as. */
static inline s32 standing(Hero *hero)
{
    s32 result = 0;

    if (hero->f25CC == 1 || hero->f25CC == 0x1D || hero->f2ECE != 0 || hero->f2ED0 != 0) {
        result = 1;
    }
    return result;
}

/* Checks the attack button against the held item and starts the matching attack state or throw. Returns 1 when
   the state timer dropped, which means that a new state began. */
s32 func_0053C920__pal(Hero *hero)
{
    s32 age;
    s32 age2;
    s32 item;
    s32 button;
    s32 old;
    f32 zero;

    if (hero->f2664 != 0 && (hero->f2318 != 1 || hero->f2F8 != 1)) return 0;
    if (hero->f22F0 == 0) return 0;
    if (hero->f230A != 0 || hero->f2314 != 2) return 0;
    item = hero->f2318;
    button = hero->f2300;
    if (D_00171DB8.fA8[hero->f2F10] != 0 && (button & 0x20)) {
        button |= 8;
    }
    old = hero->f370;
    switch (item) {
    case 1: {
        Attack *attack;
        s32 z, window, clamped;

        if (hero->f438 != 0) break;
        if (hero->f3BA != 0) break;
        if ((u32)hero->f25D4 < 2 || (hero->f25D4 == 4 && hero->f1D0C != 0)) {
            Moby *weapon;

            if (func_00490330(button, 8, &age, hero->f2F00) == 0) break;
            if (hero->f3BA != 0) break;
            if (hero->f2F00->u.held & func_004913B8(0x10, 0)) break;
            weapon = hero->f22F0;
            if (weapon == 0) break;
            if (func_0051BF70(hero, weapon) == 0) break;
            if (weapon->f20 != 0) break;
            if (hero->f2ECE != 0) break;
            func_004913B8(8, hero->f2F10);
            if ((D_00171DB8.fA8[hero->f2F10] == 1 && (hero->f2F00->u.held & 1))
                || (D_00171DB8.fA8[hero->f2F10] == 0 && (hero->f2F00->u.both & 0xC))
                || (D_00171DB8.fA8[hero->f2F10] == 2 && (hero->f2F00->u.held & 1))) {
                s32 thrown = 0;

                if ((u8)standing(hero) && (hero->f370 >= 0x12 || hero->f1AE0 == 1)) {
                    thrown = 1;
                }
                if (thrown == 0) {
                    if (hero->f2EE8 != 0) {
                        func_00523DF0(hero, 0);
                    } else if (D_00171DB8.fA8[hero->f2F10] != 2 || (hero->f2F00->u.held & 1)) {
                        change_state(hero, 0x15);
                    }
                } else {
                    func_00524030(hero, 0x2D, 0, 0, 2.0f);
                }
                hero->f2ECE = thrown;
                break;
            }
            if (hero->f4AC != 0) break;
            change_state(hero, 0x13);
            break;
        }
        if ((hero->f25CC == 7 || hero->f25CC == 9 || hero->f25CC == 0xF || hero->f25CC == 0xA || hero->f25CC == 0xD
             || hero->f25CC == 8 || hero->f25CC == 6 || (hero->f25CC == 0xE && 16.0f < hero->f658)
             || (hero->f25CC == 0xB && hero->f1D44 != -1 && 18.0f < hero->f658) || (hero->f25CC == 0xB && hero->f1D44 == -1 && 20.0f < hero->f658)
             || hero->f25CC == 0x2C || hero->f25CC == 0x11)
            && hero->f370 >= 9) {
            s32 frames = 0xC;
            if (hero->f25CC == 0xB || hero->f25CC == 0xE) {
                frames = 0xF;
            }
            if (func_00490330(button, frames, 0, hero->f2F00) == 0) break;
            if (hero->f2F00->u.held & 2) break;
            if ((hero->f1D0E == 0 ? 0.1f < hero->f2CC : 0.57f < hero->f2CC) || (hero->f25CC == 8 && 0.57f < hero->f2CC)) {
                change_state(hero, 0x14);
            } else {
                if (hero->f4AC != 0) break;
                change_state(hero, 0x13);
            }
            break;
        }
        if (hero->f25D4 != 6) break;
        attack = &D_003D3A68[hero->f184C];
        if (hero->f25CC == 0x15 && hero->f370 >= 0x1A && hero->f230A == 0) {
            if (hero->f64C != 0) break;
            if ((f32)attack->f10 <= hero->f658) {
                func_004913B8(8, hero->f2F10);
            }
        }
        if (hero->f64C != 0) break;
        if ((z = hero->f230A) != 0) break;
        if (!((f32)attack->f10 <= hero->f658)) break;
        window = ((s32)hero->f658 - attack->fC) * 2;
        clamped = 1;
        if (window > z) clamped = window;
        if (clamped > 0xC) clamped = 0xC;
        if (func_00490330(button, clamped, 0, hero->f2F00) == 0) break;
        if (hero->f2F00->u.held & 2) break;
        func_004913B8(8, hero->f2F10);
        if (hero->f4AC != 0) break;
        change_state(hero, 0x13);
        break;
    }
    case 0xF: {
        Attack *attack;
        s32 z, window, clamped;

        if (hero->f438 != 0) break;
        if (hero->f3BA != 0) break;
        if ((func_004902C0(hero->f2F00) & hero->f2300) == 0) {
            hero->f2FC8 = 0;
        }
        if (hero->f25D4 == 0 || hero->f25D4 == 0x1C || hero->f25D4 == 1 || (hero->f25D4 == 4 && hero->f1D0C != 0)) {
            s32 frames = 8;
            if (hero->f2318 != 0xF) frames = 1;
            if (hero->f2310 < 0xE) break;
            if (func_00490330(button, frames, &age2, hero->f2F00) == 0) break;
            if (hero->f3BA != 0) break;
            func_0053C868(hero);
            break;
        }
        if ((hero->f25CC == 7 || hero->f25CC == 9 || hero->f25CC == 0xF || hero->f25CC == 0xA || hero->f25CC == 0xD
             || hero->f25CC == 8 || hero->f25CC == 6 || (hero->f25CC == 0xE && 16.0f < hero->f658)
             || (hero->f25CC == 0xB && hero->f1D44 != -1 && 18.0f < hero->f658) || (hero->f25CC == 0xB && hero->f1D44 == -1 && 20.0f < hero->f658)
             || hero->f25CC == 0x2C || hero->f25CC == 0x11)
            && hero->f370 >= 9) {
            s32 frames = 0xC;
            if (hero->f25CC == 0xB || hero->f25CC == 0xE) {
                frames = 0xF;
            }
            if (hero->f2318 != 0xF) frames = 1;
            if (func_00490330(button, frames, 0, hero->f2F00) == 0) break;
            if (func_00549430__pal(hero->f26E4, hero->f2318) != 0) {
                if ((hero->f1D0E == 0 ? 0.1f < hero->f2CC : 0.57f < hero->f2CC) || (hero->f25CC == 8 && 0.57f < hero->f2CC)) {
                    change_state(hero, 0x14);
                    break;
                }
            }
            func_0053C868(hero);
            break;
        }
        if (hero->f25D4 != 6) break;
        attack = &D_003D3A68[hero->f184C];
        if (hero->f2EF0->f54 == 0x32) {
            if (hero->f230A != 0) break;
            if (hero->f2F00->u.held & button) break;
            func_0053C868(hero);
            break;
        }
        if (attack->f4 != 1) break;
        if (hero->f64C != 0) break;
        if ((z = hero->f230A) != 0) break;
        if (!((f32)attack->fC <= hero->f658)) break;
        window = ((s32)hero->f658 - attack->fC) * 2;
        clamped = 1;
        if (window > z) clamped = window;
        if (clamped > 0xC) clamped = 0xC;
        if (hero->f2318 != 0xF) clamped = 1;
        if (func_00490330(button, clamped, 0, hero->f2F00) == 0 && (hero->f2F00->u.held & button) == 0) break;
        func_0053C868(hero);
        break;
    }
    case 0xE: {
        s32 frames;

        frames = 4;
        if (hero->f2FE != 0) frames = 7;
        if ((u32)hero->f25D4 < 2 || hero->f25D4 == 0xC || hero->f25D4 == 4 || hero->f25D4 == 2 || hero->f25D4 == 0x1E
            || hero->f25D4 == 5 || hero->f25CC == 0x1D || hero->f25CC == 0x7D || hero->f2ECE != 0) {
            if (func_00490330(button, frames, 0, hero->f2F00) == 0
                && ((hero->f2F00->u.held & button) == 0 || hero->f2310 < 0xD)) {
                break;
            }
            if (hero->f1EDE != 0) {
                if (hero->f1EA8 != 0) {
                    if (hero->f1ED8 < hero->f1EC4) {
                        hero->f1EA8 = 0;
                    } else {
                        hero->f1EDE = 0;
                    }
                }
                if (hero->f1EDE != 0 && hero->f3C2 == 0 && hero->f25CC != 0x2B) {
                    change_state(hero, 0x2B);
                    break;
                }
            }
            if (hero->f1EA8 != 0 && hero->f3C2 == 0) {
                change_state(hero, 0x23);
                break;
            }
            if (hero->f1F14 != 0) {
                change_state(hero, 0x8C);
            }
        }
        break;
    }
    case 8:
        if ((hero->f25CC == 0x22 || hero->f265A != 0) && hero->f2ECF == 0 && (zero = 0.0f, *(f32 *)&hero->f24D0 != zero)) {
            if (func_004416B0(&hero->f24D0, &hero->f750, 0x22, 0, 0) != 0
            && func_004416B0(&hero->fF0, &hero->f750, 2, 0, 0) != 0) {
            if (hero->f25CC == 0x22) {
                change_state(hero, 0);
            } else {
                if (hero->f25CC == 0 && hero->f2EF0->f54 == hero->f2DD4) {
                    func_00524030(hero, func_00513728(hero, 0), 0, 0, -2.0f);
                }
                hero->f265A = 0;
                hero->f2658 = 0;
            }
            hero->f2665 = 0;
            hero->f2ECF = 1;
            }
        } else {
            hero->f2ECF = 0;
        }
        if (hero->f25CC != 0x1D && hero->f2ECE == 0 && hero->f265A == 0 && hero->f25CC != 0x22) {
            s32 result = func_00523B98(hero, 0, 1, 0);

            if (result == 8) {
                func_005176C8(hero, -1);
            } else if (result == 4) {
                func_004E2EF0(1, 0, hero->f22F0);
            }
        }
        break;
    }
    if (hero->f370 == old && func_0054A308(hero->f26E4, 0x11) != 0 && (u8)standing(hero) == 0
        && (hero->f3D0 & 0x0000FFFF0000FFFFUL) == 0 && hero->f2E50 != 0 && hero->f3BA == 0 && hero->f2E54 == 0
        && hero->f438 == 0 && (func_0054A308(hero->f26E4, 0x12) == 0 || hero->f2F8 == 0)
        && ((u32)hero->f25D4 < 2 || hero->f25D4 == 0xC || ((hero->f25D4 == 2 || hero->f25D4 == 4) && hero->f2F0 != 0))) {
        if (((PadWords *)hero->f2F00)->f1A4 & func_004913B8(8, hero->f2F10)) {
            change_state(hero, 0x7D);
        }
    }
    {
        s32 extra = D_0021EE54 == 1 ? 5 : 0;

        func_00453D20(&hero->f2E50);
        if (((PadWords *)hero->f2F00)->f1A4 & func_004913B8(8, hero->f2F10)) {
            u16 left = hero->f2E52 - 12;

            hero->f2E50 = extra - left;
            hero->f2E52 = (f32)hero->f2E52 + hero->f25C4;
        } else {
            hero->f2E52 = 0;
        }
    }
    return hero->f370 < old;
}
