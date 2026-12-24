#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    u8 pad0[0x10];
    Vec f10;
    u8 pad20[3];
    u8 f23;
    u8 pad24[0x10];
    u16 f34;
    u16 f36;
    u8 pad38[0x86];
    u8 fBE;
} Moby;

typedef struct {
    s32 pad0;
    s32 *f4;
} Holder;

typedef struct {
    u8 pad0[0x408];
    s16 f408;
    s16 f40A;
    u8 pad40C[4];
    s16 f410;
    u8 pad412[0x1FCA - 0x412];
    u16 f1FCA;
    u8 pad1FCC[0x22F0 - 0x1FCC];
    s32 f22F0;
    u8 pad22F4[0x2318 - 0x22F4];
    s32 f2318;
    u8 pad231C[0x266D - 0x231C];
    u8 f266D;
    u8 pad266E[0x26E4 - 0x266E];
    s32 f26E4;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 f2E20;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *f2EF0;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x2F24 - 0x2F18];
    f32 f2F24;
    Holder *f2F28;
    u8 pad2F2C[0x2FB0 - 0x2F2C];
    f32 f2FB0;
    s32 f2FB4;
} Hero;

typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    void *(*f4C)(Player *);
} PlayerVt;

struct Player {
    u8 pad0[0x14];
    PlayerVt *vt;
    u8 pad18[0x31F0 - 0x18];
};

typedef struct {
    u8 pad0[0xFA];
    u8 fFA[1];
} Account;

typedef struct {
    u8 pad0[0x34];
    s8 f34;
} Mode;

extern Hero *D_003367B8[];
extern char D_00220C30[];
extern char D_00220C38[];
extern char D_003392B0[];
typedef struct {
    s32 v;
} Accounts;

extern Accounts D_0021DFE8;
extern s32 *D_0021DDA4;
extern Player D_00339500[];
typedef struct {
    Moby *moby;
} Marker;

Marker D_00220BB0 = { 0 };
extern Mode *D_0021DFF0;

extern void func_00516140(Hero *);
extern const char *func_0045E038(s32);
extern s32 func_00122160(const char *, const char *);
extern void func_0011D920(char *, const char *, ...);
extern void func_00496C90(void *, char *);

extern void func_004E1F90(s32, s32, Moby *);
extern void func_0054A708(s32, s32);
extern s32 func_00548DA0(s32, s32);
extern void func_00547C90(s32, s32, s32);
extern void func_00549458(s32, s32, s32);
extern void func_00162760(s32);

/* Takes the hero over: puts every hero down, names it, and hands it its weapons back. */
void func_005162C8(Hero *hero) {
    s32 index = -1;
    s32 i;
    Hero *other;
    Player *player;

    for (i = 0; other = D_003367B8[i], i < 10; i++) {
        if (other != 0) {
            if (hero == other) {
                index = i;
            }
            func_00516140(other);
        }
    }
    if (func_00122160(func_0045E038(0x3399), D_00220C30) != 0) {
        func_0011D920(D_003392B0, func_0045E038(0x3399), D_0021DFE8.v + hero->f2F10 * 16);
    } else {
        func_0011D920(D_003392B0, D_00220C38, D_0021DFE8.v + hero->f2F10 * 16, func_0045E038(0x3399));
    }
    for (i = 0, player = D_00339500; i < *D_0021DDA4; i++, player = &D_00339500[i]) {
        func_00496C90(player->vt->f4C(player), D_003392B0);
    }
    if (D_00220BB0.moby != 0) {
        D_00220BB0.moby->f10 = hero->f2EF0->f10;
        func_004E1F90(0, 0, D_00220BB0.moby);
    }
    hero->f2F24 = 200.0f;
    hero->f2E20 = 100.0f;
    func_0054A708(hero->f26E4, 1);
    for (i = 2; i < 20; i++) {
        if (func_00548DA0(hero->f26E4, i) & 0xFF) {
            func_00547C90(hero->f26E4, i, 0);
            func_00549458(hero->f26E4, i, hero->f2318 == i ? hero->f22F0 : 0);
        }
    }
    hero->f2F14 = 1;
    *(u8 *)(D_0021DFE8.v + index + 0xFA) = 1;
    if (hero->f2F14 == 0) {
        hero->f2EF0->fBE |= 0x10;
        hero->f2EF0->fBE &= 0xF7;
    } else if (hero->f2F14 == 1) {
        hero->f2EF0->fBE |= 8;
        hero->f2EF0->fBE &= 0xEF;
    } else {
        hero->f2EF0->fBE &= 0xF7;
        hero->f2EF0->fBE &= 0xEF;
    }
    hero->f1FCA = hero->f2F14;
    if (hero->f2F28 != 0 && hero->f2F28->f4 != 0) {
        hero->f2F28->f4[0x10] = hero->f2F14;
    }
    if (hero->f266D != 0) {
        func_00162760(0);
    }
    hero->f2FB0 = 1.0f;
    hero->f408 = 0;
    hero->f2FB4 = 0;
    hero->f40A = 0;
    hero->f2EF0->f23 = 0x80;
    if (D_0021DFF0->f34 != 0 && hero->f2EF0->f23 > 0x80) {
        hero->f2EF0->f36 |= 8;
    }
    hero->f410 = 0xB4;
}
