#include "common.h"
/* Kotor: from the permuter draft E:\Scratch\permuter_inbox\func_004CE660_34B.c; the list fields (+0x2C, +0x50) read through a local s32 *list = m->fF90 in their own blocks. Also covers frontbin pair func_FB_004CD350. */

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 f18[0xF78];
    s32 fF90[0x1B];
    char fFFC[0x40];
} Menu;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    char fD[0x43];
} Slot;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
} Info;

extern s32 func_00505B20(void);
extern void func_004CF0A0(void);
extern s32 func_0054AAD8(s32);
extern s32 func_0054AB78(s32);
extern s32 *func_0054A980(s32);
extern s32 func_004FC2C0(s32);
extern void func_004FC310(s32, s32, Info *);
extern void func_004A1140(s32 *, void *, s32, void *, s32, s32);
extern void func_004A1240(s32 *, s32);
extern void func_004A1440(s32 *, Slot *, s32);
extern void func_004A0BF0(s32 *, void *, s32);
extern void func_004A0BE8(s32 *, s32);
extern void *func_004A1A60(s32 *, s32);
extern void func_00505DD0(s32, s32);
extern s32 func_00505238(void *, char *);
extern void func_005054F8(void *, s32);
extern void func_00506120(void *, s32);
extern s32 func_00499CA0(void *, s32);
extern void func_0049D170(s32, s32, void *);
extern void func_0049D280(s32, s32);
extern void func_0049C400(s32, s32, s32, void *, s32);
extern void func_0049C290(s32, s32);
extern char *func_0045E038(s32);
extern s32 func_0011D920(char *, const char *, ...);
extern void func_004CEC50(void);
extern u8 D_0021F93B;
extern u8 D_0021F8E8;
extern s32 D_0021F930;
extern s32 D_0021DE10;
extern s32 D_00221960;
extern Menu D_0030F820[];
extern Slot D_00313910[];
extern u8 D_001CDA20[][8];
extern u8 D_001CDB28[];
extern char D_0021FAC0[];
extern char D_0021FAC8[];

/* Entries shown for the current level: none for levels 0xF and 0x23, else 15. */
static inline s32 entry_count(void)
{
    s32 level = func_0054AB78(D_0021F930);

    return (level != 0xF && level != 0x23) ? 0xF : 0;
}

/* Sets up the per-player list screen: title widgets, one row per entry, icons and the level name. */
void func_004CE660(void)
{
    s32 player;
    Menu *m;
    s32 i;
    s32 v;
    s32 n;
    s32 *p;
    Slot *s;
    Info info;

    player = func_00505B20();
    m = &D_0030F820[player];
    func_004CF0A0();
    if (D_0021F93B == 0 && D_0021F8E8 == 0) {
        D_0021F930 = func_0054AAD8(D_0021DE10);
    }
    m->f0 = 1;
    m->f4 = 0;
    func_004A1140(m->fF90, m->f18, entry_count(), func_004CEC50, 0x27, 1);
    { s32 *list = m->fF90; func_00505DD0(D_00221960, list[0x2C / 4]); }
    func_004A0BF0(m->fF90, func_004A1A60(&D_00221960, 0xB), 1);
    func_004A0BE8(m->fF90, 1);
    func_0049D170(player, 0, func_004A1A60(&D_00221960, 0xC));
    func_0049D280(player, 1);
    v = D_00221960;
    func_0049C400(player, 0, v, func_004A1A60(&D_00221960, 0xC), 0);
    func_0049C290(player, 1);
    m->f10 = func_00499CA0(D_001CDA20[func_0054AB78(D_0021F930)], -1);
    func_005054F8(func_004A1A60(&D_00221960, 0xD), 1);
    func_00506120(func_004A1A60(&D_00221960, 0xD), m->f10);
    for (i = 0; i < entry_count(); i++) {
        func_004FC310(func_0054AB78(D_0021F930), i, &info);
        s = &D_00313910[i];
        func_004A1440(m->fF90, s, -1);
        func_004FC310(func_0054AB78(D_0021F930), i, &info);
        s->f4 = info.f0;
        s->f8 = info.f4;
        s->fC = info.f14;
        func_0011D920(s->fD, D_0021FAC0, info.fC, func_0045E038(0x282));
    }
    {
        s32 *list = m->fF90;
        if (list[0x50 / 4] > 0) {
            func_004A1240(m->fF90, 0);
        }
    }
    m->fC = func_00499CA0(D_001CDB28, -1);
    func_005054F8(func_004A1A60(&D_00221960, 4), 1);
    func_00506120(func_004A1A60(&D_00221960, 4), m->fC);
    m->f14 = func_00499CA0(D_001CDB28 - 0x70, -1);
    func_005054F8(func_004A1A60(&D_00221960, 1), 1);
    func_00506120(func_004A1A60(&D_00221960, 1), m->f14);
    n = func_004FC2C0(func_0054AB78(D_0021F930));
    func_0011D920(m->fFFC, D_0021FAC8, n, entry_count());
    func_00505238(func_004A1A60(&D_00221960, 0x11), m->fFFC);
    p = func_0054A980(D_0021F930);
    func_00505238(func_004A1A60(&D_00221960, 0x12), 0);
    if (p != 0) {
        func_00505238(func_004A1A60(&D_00221960, 0x12), func_0045E038(p[2]));
    }
    m->f8 = 7;
}
