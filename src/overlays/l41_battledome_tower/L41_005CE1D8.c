#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x251 - 0xC];
    u8 f251;
    u8 pad252[0x258 - 0x252];
    s32 f258;
    u8 pad25C[0x7F9 - 0x25C];
    u8 f7F9[10];
    u8 f803[10][16];
} Net;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x80 - 0x10];
    s32 f80[10];
} Match;

typedef struct {
    u8 pad0[0x1A6];
    u8 f1A6;
} Rules;

typedef struct {
    s32 id;
    u8 pad4[0x2F14 - 4];
    s32 f2F14;
} Player;

extern Net online_session_state;
extern Match D_0036D600;
extern Rules *match_setup;
extern Player *D_00344C38[];
extern s32 game_frame_count;
u8 D_00220490 = 0;

extern void func_L01_0054D320(f32);
extern void match_flush_kill_queue(void);
extern void func_L00_006F55A8(void);
extern void func_L41_005CDA90(void);
extern void func_L41_004B4210(void);
extern void func_L00_006EBFE8(void);
extern void vehicles_update(void);
extern void func_L00_006EAB20(void);
extern void func_L00_006F6E68(void);
extern void func_L00_006AAE40(void);
extern void func_L00_006AA3D0(void);
extern void match_update(void);
extern void func_L00_006F8E98(void *);
extern s32 func_L41_005CD438(Player *);
extern void func_L41_00613ED0(Player *);

/* 1 when the word at 0x8 of the net state is 0. */
static __inline__ s32 is_idle(void) {
    return online_session_state.f8 == 0;
}

/* 1 when the match stands still: neither of the two words of the net state is set. */
static __inline__ s8 is_held(void) {
    long held = 0;

    if (online_session_state.f258 == 0) {
        held = is_idle();
    }
    return held;
}

// Run one frame of the multiplayer match: count the players in, step every system, serve each player and give the free slots to the players that wait for them.
void func_L41_005CE1D8(void) {
    s32 i;
    s32 n;
    s32 k;
    Player *player;

    if ((u8)is_held()) {
        return;
    }
    if (game_frame_count < 0x7D0) {
        func_L01_0054D320(0.2f);
    }
    if (D_00220490 == 0) {
        n = 0;
        for (i = 0, player = D_00344C38[0]; i < 10; i++, player = D_00344C38[i]) {
            if (player != 0 && D_00344C38[i] != 0) {
                n++;
            }
        }
        if (n == match_setup->f1A6) {
            s32 m;

            D_00220490 = 1;
            for (m = 0; m < 10; m++) {
                D_0036D600.f80[m] = -1;
            }
        }
    }
    match_flush_kill_queue();
    if (online_session_state.f251 != 0) {
        func_L00_006F55A8();
        online_session_state.f251 = 0;
    }
    func_L41_005CDA90();
    func_L41_004B4210();
    func_L00_006EBFE8();
    vehicles_update();
    func_L00_006EAB20();
    func_L00_006F6E68();
    func_L00_006AAE40();
    func_L00_006AA3D0();
    match_update();
    for (i = 0, player = D_00344C38[0]; i < 10; i++, player = D_00344C38[i]) {
        if (player != 0) {
            if (online_session_state.f7F9[i] == 1) {
                online_session_state.f7F9[i] = 2;
                func_L00_006F8E98(online_session_state.f803[i]);
            }
            if (D_00344C38[i] != 0) {
                if (func_L41_005CD438(D_00344C38[i]) < 0) {
                    func_L41_00613ED0(D_00344C38[i]);
                }
            }
        }
    }
    for (k = 0; k < D_0036D600.fC; k++) {
        if (D_0036D600.f80[k] == -1) {
            for (i = 0, player = D_00344C38[0]; i < 10; i++, player = D_00344C38[i]) {
                if (player != 0 && D_00344C38[i] != 0 && D_00344C38[i]->f2F14 == k) {
                    D_0036D600.f80[k] = D_00344C38[i]->id;
                    break;
                }
            }
        }
    }
}
