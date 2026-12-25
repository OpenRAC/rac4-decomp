/* PAL near miss. MATCH, only with the code marked FAKEMATCH.
 * Check: python3 tools/check_func.py --version pal func_L00_00760438 nonmatching/pal/l00_multiplayer_menu/func_L00_00760438.c --diff */
#include "common.h"

typedef struct {
    u8 pad00[0x250];
    u8 f250;
    u8 pad251[0x694 - 0x251];
    s32 f694;
} Profile;

typedef struct {
    u8 pad00[0x230];
    s32 f230;
    u8 pad234[0x263 - 0x234];
    u8 f263;
    u8 pad264[8];
    s32 f26C;
    u8 pad270[0x28];
    u8 f298;
} Menu;

typedef struct {
    u8 pad00[0x1C4];
    u32 buttons;
} Controller;

typedef struct {
    u8 pad00[0x40];
    u8 f40;
    u8 pad41[0x1E0 - 0x41];
} Room;

typedef struct {
    u8 pad00[0x48];
    void *f48;
} State;

typedef struct {
    char f0[10][16];
    char fA0[10][8];
    u8 fF0[10];
    u8 fFA[10];
    u8 f104[10];
    u8 f10E[10];
} Lobby;

extern Profile D_001721E0;
extern Room D_001DFDF0[];
extern s32 D_0021DF0C;
extern Lobby *D_L00_0021E070;
extern void *D_00220DD4;
extern State *D_002234A4;
extern s32 D_004ECA40[];

extern void func_L00_0075B2A0(Menu *);
extern s32 func_L00_0075C8C0(Menu *, s32);
extern s32 func_L00_0075C840(Menu *, s32, s32 *);
extern Controller *func_L00_00760348(Menu *, s32, s32);
extern void func_L00_0075C8F8(Menu *, s32);
extern void func_L00_0075C9C8(Menu *, s32);
extern s32 func_L00_0075D0E0(Menu *);
extern void func_L00_007697C0(s32);
extern s32 func_L00_00719EE8(void);
extern s32 func_L00_0071DBC0(void *, f32, f32, s32 *, s32 *, Controller *, s32, s32, s32, s32, u8, u8, u8, u8, s32 (*)(void));
extern s32 func_L00_007700A8(void *, s32, char *, s32, s32, s32, char *);

/* Lets the player choose a look; the full choice is there for teams of two or more. */
static __inline__ s32 choose_look(void *ctx, s32 *first, s32 *second, Controller *pad, s32 limit, s32 team, u8 a, u8 b, s32 c) {
    s32 full = 0;

    if (team != 0) {
        full = limit >= 2;
    }
    return func_L00_0071DBC0(ctx, 0.0f, 0.0f, first, second, pad, limit, full, 1, b, a, c, 0, 0, 0);
}

/* Input on the ten slots of the lobby's player list: opens or closes a slot, or lets a second local player choose a look. */
s32 func_L00_00760438(Menu *s)
{
    s32 changed = 0;
    s32 i;
    s32 custom;

    if (D_L00_0021E070 != 0) {
        if (D_001721E0.f250 != 0) {
            func_L00_0075B2A0(s);
        }
        if (s->f26C != 0 && D_001721E0.f694 != 0) {
            s->f26C = 0;
            D_001721E0.f694 = 0;
        }
        custom = func_L00_00719EE8 != 0;
        for (i = 0; i < 10; i++) {
            s32 slot = func_L00_0075C8C0(s, i);

            if (slot >= 0) {
                s32 place = -1;
                s32 selected = s->f230 - 10;

                if (func_L00_0075C840(s, slot, &place)) {
                    Controller *pad = func_L00_00760348(s, place, slot);

                    if (pad != 0) {
                        s32 enabled = 0;

                        /* FAKEMATCH: the equal branches on the selected row leave only the unused row value behind. */
                        if (place == 0) {
                            if (selected) {
                                if (D_001721E0.f250 == 0) {
                                    enabled = 1;
                                }
                            } else if (selected == i) {
                                if (D_001721E0.f250 == 0) {
                                    enabled = 1;
                                }
                            } else {
                                if (D_001721E0.f250 == 0) {
                                    enabled = 1;
                                }
                            }
                        } else if (place == 1) {
                            if (selected) {
                                enabled = 1;
                            } else {
                                enabled = 1;
                            }
                        }
                        if (enabled && (pad->buttons & 0x20)) {
                            s32 kind;

                            /* FAKEMATCH: equal branches, see above. */
                            if (selected == i) {
                                kind = D_L00_0021E070->f10E[slot];
                            } else {
                                kind = D_L00_0021E070->f10E[slot];
                            }
                            if (kind == 6) {
                                func_L00_0075C8F8(s, slot);
                                changed = 1;
                                func_L00_007697C0(0x8E);
                            } else {
                                func_L00_0075C9C8(s, slot);
                                changed = 1;
                                func_L00_007697C0(0x8D);
                            }
                        }
                        if ((pad->buttons & 0x40) && place > 0) {
                            s32 limit;
                            s32 team;
                            s32 first;
                            s32 second;
                            s32 flags;

                            if (D_L00_0021E070->f10E[slot] >= 6) {
                                func_L00_0075C8F8(s, slot);
                            }
                            team = 0;
                            if (s->f263 != 0 && s->f298 == 0) {
                                team = 1;
                            }
                            limit = func_L00_0075D0E0(s);
                            flags = (D_001DFDF0 + D_0021DF0C)->f40;
                            second = D_L00_0021E070->fF0[slot];
                            first = D_L00_0021E070->fFA[slot];
                            choose_look(D_00220DD4, &first, &second, pad, limit, team, (flags & D_004ECA40[0]) != 0,
                                        (flags & D_004ECA40[1]) != 0, custom);
                            func_L00_007700A8(D_002234A4->f48, slot, D_L00_0021E070->f0[slot], second, first,
                                              D_L00_0021E070->f10E[slot], D_L00_0021E070->fA0[slot]);
                        }
                    }
                }
            }
        }
    }
    return changed;
}
