#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    f32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    f32 f24;
    f32 f28;
    s32 f2C;
    f32 f30;
    s32 f34;
    s32 f38;
} State;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(void *, s32, s32, s32, s32);
} Vt;

typedef struct {
    u8 pad0[0x40];
    s32 f40;
} Info;

typedef struct {
    u8 pad0[4];
    Info *f4;
} Info2;

typedef struct {
    u8 pad0[0x14];
    Vt *f14;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
    u8 pad266E[0x2F10 - 0x266E];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x2F28 - 0x2F18];
    Info2 *f2F28;
    u8 pad2F2C[0x31F0 - 0x2F2C];
} Player;

extern void func_0053CB20(s32 *, void *, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void func_L01_004D0A28(u8 *, s32);
extern s32 func_00511298(u8 *);
extern void func_L41_00625710(s32, s32, s32);
extern void func_L00_005C98F0(s32, s32, s32, s32);
extern Player *D_00344C38[];
extern s32 D_0021E694;
extern s32 *hero_count_ptr;
extern Player D_00347AA0[];

/* Handles the events of an object that a hero can turn, probably a bolt crank: event 1 gives it
   to a hero (the newer time wins, then the lower id) or releases it, and event 0 updates its
   progress, which is complete at -1 or 1. */
void func_L41_003D6AD0(u8 *moby, s32 *event) {
    u8 flag;
    s32 hero_id;
    s32 event_time;
    f32 progress;
    s32 a10;
    s32 a14;
    s32 a18;
    s32 a1C;
    State *vars;
    u32 kind;
    s32 ok;
    Player *hero;
    Player *pl0;
    Player *p;
    Player *q;
    s32 i;

    kind = *event & 0xF;
    vars = *(State **)(moby + 0xAC);
    switch (kind) {
    case 1:
        func_0053CB20(event, &hero_id, 4);
        func_0053CB20(event, &event_time, 4);
        if (hero_id == -1) {
            if (event_time > vars->f14) {
                vars->f14 = event_time;
                func_L01_004D0A28(moby, 0);
            }
            break;
        }
        ok = 0;
        if (vars->f10 == -1) {
            ok = 1;
        } else if (vars->f10 != hero_id) {
            if (event_time > vars->f14) {
                ok = 1;
            } else if (event_time == vars->f14) {
                if (hero_id < vars->f10) ok = 1; else ok = 0;
            }
            if (ok) {
                func_L01_004D0A28(moby, 0);
            }
        }
        hero = D_00344C38[hero_id];
        if (ok && hero != NULL) {
            vars->f14 = event_time;
            vars->f2C = 0;
            vars->f10 = hero->f2F10;
            hero->f14->f3C(hero, 0x37, 1, 1, 1);
            moby[0x30] = 0xFF;
            if (vars->f34 == 0) {
                moby_set_state(moby, 3, -1);
                if (hero->f2F28->f4->f40 == 0) {
                    moby_set_state(moby, 4, -1);
                }
            } else {
                moby_set_state(moby, 3, -1);
            }
            vars->f38 = 0;
            *(f32 *)((u8 *)vars + 0x30) = vars->f0 * (vars->f28 * 6.2831855f);
            if (D_0021E694 == 1) {
                p = D_00347AA0;
                i = 0;
                if (i < *hero_count_ptr) {
                    q = p;
                    do {
                        s32 t;
                        t = p->f2F14;
                        if (hero->f2F14 != t && t == vars->f4) {
                            func_L00_005C98F0(0x299D, 0x314, 3600, 2);
                        }
                        q++;
                        i++;
                        p = q;
                    } while (i < *hero_count_ptr);
                }
            }
        } else {
            moby[0x30] = 0x20;
        }
        break;
    case 0:
        func_0053CB20(event, &progress, 4);
        func_0053CB20(event, &a10, 4);
        func_0053CB20(event, &a14, 4);
        func_0053CB20(event, &flag, 1);
        func_0053CB20(event, &a18, 4);
        func_0053CB20(event, &a1C, 4);
        if (flag) {
            func_L01_004D0A28(moby, 0);
        }
        if (vars->f18 < (s32)(event[1] + ((u32)event[0] >> 14))) {
            pl0 = NULL;
            if (vars->f10 >= 0) {
                pl0 = D_00344C38[vars->f10];
            }
            if (a10 != 0 || pl0 == NULL || pl0->f266D == 0) {
                vars->f0 = progress;
                vars->f4 = a18;
                vars->f8 = a1C;
            }
            vars->f18 = event[1] + ((u32)event[0] >> 14);
            vars->f24 = progress;
            if (vars->f0 == -1.0f || vars->f0 == 1.0f) {
                vars->f20 = a14;
                moby[0x67] = 1;
                if (D_0021E694 == 1) {
                    func_L41_00625710(func_00511298(moby), event[1], a1C);
                }
            }
            if (vars->f34 != 0 && a10 != 0) {
                if (vars->f0 == 1.0f) {
                    moby_set_state(moby, 5, -1);
                } else if (moby[0x20] == 5) {
                    moby_set_state(moby, 1, -1);
                }
            }
        }
        break;
    }
}
