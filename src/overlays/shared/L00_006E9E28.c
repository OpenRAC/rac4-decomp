/* cflags: @divpad */
#include "common.h"
#include "vu0.h"

typedef struct Hero Hero;

typedef union {
    vu0_q q[11];
    struct {
        u8 pad0[0x28];
        u8 f28;
        u8 pad29[0x2E - 0x29];
        s8 f2E;
    } f;
} Item;

typedef struct {
    u8 pad0[0x22F8];
    u8 f8;
    u8 pad9[7];
    s32 f10;
    u8 pad14[5];
    u8 f19;
    u8 pad1A[6];
    s32 f20;
    u8 pad24[4];
    s32 f28;
    u8 pad2C[0x24];
} Hand;

struct Hero {
    u8 pad0[0x3BA];
    s16 f3BA;
    u8 pad3BC[0x3EC - 0x3BC];
    f32 f3EC;
    u8 pad3F0[0x658 - 0x3F0];
    f32 f658;
    u8 pad65C[0x1D44 - 0x65C];
    s32 f1D44;
    u8 pad1D48[0x1D9C - 0x1D48];
    u8 f1D9C;
    u8 pad1D9D[0x2309 - 0x1D9D];
    u8 f2309;
    u8 pad230A[0x2310 - 0x230A];
    s32 f2310;
    u8 pad2314[0x25CC - 0x2314];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x265A - 0x25D8];
    u8 f265A;
    u8 pad265B[0x2664 - 0x265B];
    u8 f2664;
    u8 f2665;
    u8 f2666;
    u8 pad2667[0x266D - 0x2667];
    u8 f266D;
    u8 pad266E[0x26E4 - 0x266E];
    u8 *f26E4;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 f2E20;
    u8 pad2E24[0x2E34 - 0x2E24];
    s16 f2E34;
    u8 pad2E36[0x2EE0 - 0x2E36];
    s32 f2EE0;
    u8 pad2EE4[0x2EF0 - 0x2EE4];
    void *f2EF0;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    void *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
};

typedef struct {
    u8 pad0[0xB4];
    s32 fB4[89];
    s32 f218[34];
} Stats;

extern Stats D_0020B480[];
extern s32 D_0021DDB8;
extern f32 D_0021DE04;
extern s32 D_0021E6B4;
extern Item *func_00548D28(s32, s32);
extern s32 func_00547EC8(u8 *, s32);
extern s32 func_0048F808(void *);
extern void func_00522928(Hero *, u8, s32, s16, s32, void *);
extern s32 func_L00_006CB920(Hero *, s32);
extern void func_L00_006FF458(u8 *, u8);
extern s32 func_L00_00606718(void *);
extern s32 func_L00_006CE468(Hero *);
extern s32 func_L00_006CE3C0(Hero *, s32, s32);
extern s32 func_004E2038(s32, s32, void *, s32);
extern s32 func_004E1F90(s32, s32, void *);
extern s32 func_0054A788(u8 *, s32, s32);
extern f32 func_00548580(s32);
extern s32 func_0054A7E0(u8 *, s32);
extern void func_L00_006FFE18(u8 *, s32, s32);

static inline f32 noise(s32 seed) {
    s32 h = seed ^ (seed << 13);

    return 1.0f - (f32)((h * (h * h * 0x3D73 + 0xC0AE5) + 0x5208DD0D) & 0x7FFFFFFF) * 9.31322575e-10f;
}

/* A time in whole frames, rounded up or down at random. */
static inline f32 whole_frames(f32 time) {
    f32 count = time / D_0021DE04;
    s32 frames = count;

    if (fabs_asm(noise(D_0021DDB8)) < count - frames) {
        frames++;
    }
    return frames * D_0021DE04;
}

static inline Hand *hand_of(Hero *hero, s32 hand) {
    return (Hand *)((u8 *)hero + hand * 0x50);
}

/* Fires the item in hand 0 of a hero when its button is down: starts and stops its use, clicks when it is empty, and sets the time to the next shot. */
void func_L00_006E9E28(Hero *hero, s32 hand) {
    s32 id = hand_of(hero, hand)->f28;
    Item item;
    s32 pressed;
    s32 blocked;

    if (hand != 0) {
        return;
    }
    item = *func_00548D28(id, 0);
    pressed = 0;
    blocked = 0;
    if (id != 13 && (hand != 0 || id == 14 || id == 1 || id == 15 || hero->f3BA != 0 || hero->f2310 < 5)) {
        return;
    }
    if (hero->f2664 != 0 || (hero->f2665 != 0 && func_00547EC8(hero->f26E4, id)) || hero->f2666 != 0 || hero->f25D4 == 0x14 || hero->f25CC == 0x66 || hero->f25CC == 0x64 || hero->f2E34 != 0) {
        blocked = 1;
    }
    if (blocked == 0 && (func_0048F808(hero->f2F00) & hand_of(hero, hand)->f10)) {
        pressed = 1;
        if (func_00547EC8(hero->f26E4, id) || item.f.f28 == 0) {
            if (hand_of(hero, hand)->f8 == 0) {
                hand_of(hero, hand)->f8 = 1;
                func_00522928(hero, 1, -1, -1, 0, 0);
            }
        } else if (hand_of(hero, hand)->f8 == 1) {
            hand_of(hero, hand)->f8 = 0;
            func_00522928(hero, 2, -1, -1, 0, 0);
        }
    } else if (hand_of(hero, hand)->f8 == 1 || func_L00_006CB920(hero, 0)) {
        hand_of(hero, hand)->f8 = 0;
        func_00522928(hero, 2, -1, -1, 0, 0);
        func_L00_006FF458(hero->f26E4, hero->f2F10);
    }
    if (blocked != 0) {
        return;
    }
    if (hand_of(hero, hand)->f20 < 0x17) {
        return;
    }
    if ((func_L00_00606718(hero->f2F00) & hand_of(hero, hand)->f10) && !(item.f.f2E == 0 && func_L00_006CE468(hero)) && !func_L00_006CE3C0(hero, id, 1) && item.f.f28 != 0) {
        if (D_0021E6B4 == 1) {
            func_004E2038(0x39, 0, hero->f2EF0, 0x251C);
        } else {
            func_004E1F90(0x28, 0, hero->f2EF0);
        }
        return;
    }
    if (hero->f3EC != 0.0f) {
        return;
    }
    if (hero->f25CC == 14 && hero->f658 > 25.0f && hero->f658 < 35.0f) {
        return;
    }
    if (hero->f25CC == 11 && hero->f1D44 == -1 && hero->f658 > 10.0f && hero->f658 < 20.0f) {
        return;
    }
    if (pressed == 0) {
        return;
    }
    if (item.f.f2E != 0 || ((hero->f25D4 == 0 || hero->f25D4 == 1 || hero->f25D4 == 12 || hero->f25D4 == 5 || hero->f25D4 == 15 || (hero->f25D4 == 4 && hero->f1D9C != 0)) && hero->f265A == 0) || (hero->f25CC == 0x22 && hero->f658 > 20.0f)) {
        if (hero->f2EE0 == 0 && hero->f25D4 != 0x19 && ((item.f.f2E == 0 && func_L00_006CE468(hero)) || func_L00_006CE3C0(hero, id, 1) || item.f.f28 == 0)) {
            if (hero->f266D != 0 && hero->f2E20 > 0.0f) {
                s32 bonus;

                func_00522928(hero, 8, -1, -1, 0, 0);
                bonus = func_0054A788(hero->f26E4, id, 1);
                if (id == 9) {
                    hero->f3EC = func_00548580(7);
                } else {
                    hero->f3EC = func_00548580(id);
                }
                if (bonus != 0) {
                    if (id == 2) {
                        hero->f3EC = whole_frames(hero->f3EC - hero->f3EC / 20.0f * bonus);
                    } else {
                        hero->f3EC -= hero->f3EC / 20.0f * bonus;
                    }
                }
                if (D_0021E6B4 != 1) {
                    if (hero->f2F10 < 2) {
                        D_0020B480[hero->f2F10].fB4[id]++;
                    }
                    if (func_0054A7E0(hero->f26E4, id)) {
                        s32 mod = func_0054A7E0(hero->f26E4, id);

                        if (hero->f2F10 < 2) {
                            D_0020B480[hero->f2F10].f218[mod]++;
                        }
                    }
                }
            }
            if (item.f.f2E == 0) {
                hero->f2309 = 0x14;
            }
        }
        func_L00_006FFE18(hero->f26E4, id, D_0021DDB8);
    }
}
