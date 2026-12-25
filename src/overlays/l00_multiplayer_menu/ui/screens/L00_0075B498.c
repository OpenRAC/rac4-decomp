#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x230];
    s32 f230;
    u8 pad234[0x263 - 0x234];
    u8 f263;
    u8 pad264[0x26C - 0x264];
    s32 f26C;
    u8 pad270[0x298 - 0x270];
    u8 f298;
} Self;

typedef struct {
    u8 pad0[0x1C4];
    u32 f1C4;
} Pad;

typedef struct {
    char f0[10][16];
    char fA0[10][8];
    u8 fF0[10];
    u8 fFA[10];
    u8 f104[10];
    u8 f10E[10];
} Lobby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x250 - 0x18];
    u8 f250;
    u8 pad251[0x694 - 0x251];
    s32 f694;
} Session;

typedef struct {
    u8 pad0[0x40];
    u8 f40;
    u8 pad41[0x1E0 - 0x41];
} Profile;

typedef struct {
    u8 pad0[0x48];
    void *f48;
} State;

extern Session online_session_state;
extern Profile mp_profiles[];
extern s32 mp_active_profile_index;
extern Lobby *match_setup;
extern void *mp_menu_manager;
extern State *mp_session;
extern u32 D_004EC530[];

extern s32 func_L00_00719D58(void *, s32 *, s32 *, f32, f32, Pad *, s32, s32, s32, s32, u8, u8, u8, u8, s32 (*)(void));
extern s32 func_L00_00719EE8(void);
extern void func_L00_0075B2A0(void);
extern Pad *func_L00_0075B3A8(Self *, s32, s32);
extern s32 mp_lobby_slot_is_local(Self *, s32, s32 *);
extern s32 mp_lobby_menu_row_slot(Self *, s32);
extern void func_L00_0075C8F8(Self *, s32);
extern void func_L00_0075C9C8(Self *, s32);
extern s32 func_L00_0075D0E0(Self *);
extern void func_L00_007647B0(s32);
extern s32 func_L00_007700A8(void *, s32, char *, s32, s32, s32, char *);

/* Lets the player at a pad choose a look; the full choice is there for teams of two or more. */
static __inline__ void choose_look(void *ctx, s32 *first, s32 *second, Pad *pad, s32 limit, long team, s32 a, s32 b, s32 c) {
    s32 full = 0;

    if (team != 0) {
        full = limit >= 2;
    }
    func_L00_00719D58(ctx, first, second, 0.0f, 0.0f, pad, limit, full, 1, b, a, c, 0, 0, 0);
}

/* Input of the ten rows of the lobby's player list: the pad of a local player's row makes the player ready or takes that back,
 * and opens the choice of the player's look. Returns 1 if a row has changed its state. */
s32 func_L00_0075B498(Self *page) {
    s32 ready_changed = 0;

    if (match_setup != 0) {
        s32 has_done;
        s32 i;

        if (online_session_state.f250 != 0) {
            func_L00_0075B2A0();
        }
        if (page->f26C != 0 && online_session_state.f694 != 0) {
            page->f26C = 0;
            online_session_state.f694 = 0;
        }
        has_done = func_L00_00719EE8 != 0;
        for (i = 0; i < 10; i++) {
            Session *session = &online_session_state;
            s32 slot = mp_lobby_menu_row_slot(page, i);
            s32 local_index;
            s32 chosen;
            s32 limit;
            Pad *pad;
            long usable;

            if (slot < 0) {
                continue;
            }
            local_index = -1;
            chosen = page->f230 - 10;
            if (mp_lobby_slot_is_local(page, slot, &local_index) == 0) {
                continue;
            }
            pad = func_L00_0075B3A8(page, local_index, slot);
            if (pad == 0) {
                continue;
            }
            usable = 0;
            if (local_index == 0) {
                if (!session->f250) {
                    usable = 1;
                }
            } else if (local_index == 1) {
                usable = 1;
                /* FAKEMATCH: a dead store; without it jump.c turns this arm into a movn, where the disc keeps the branch. */
                limit = 0;
            }
            if (usable && (pad->f1C4 & 0x20)) {
                s32 ready = 6;

                if (match_setup->f10E[slot] == ready) {
                    func_L00_0075C8F8(page, slot);
                    ready_changed = 1;
                    func_L00_007647B0(0x8E);
                } else {
                    func_L00_0075C9C8(page, slot);
                    ready_changed = 1;
                    func_L00_007647B0(0x8D);
                }
            }
            /* FAKEMATCH: a test that leaves no code. The disc computes chosen and never reads it: its test was still there when
             * registers were given out, and flow2 and jump2 took it away (flow2 drops only the inner one of two nested jumps). */
            if (i == chosen && session->f14 == session->f10) {
                limit = 0;
                chosen = 0;
            }
            if ((pad->f1C4 & 0x40) && local_index > 0) {
                s32 first;
                s32 second;
                long team;
                Profile *profile;

                if (match_setup->f10E[slot] >= 6) {
                    func_L00_0075C8F8(page, slot);
                }
                team = 0;
                if (page->f263 != 0) {
                    if (!page->f298) {
                        team = 1;
                    }
                }
                limit = func_L00_0075D0E0(page);
                second = match_setup->fF0[slot];
                first = match_setup->fFA[slot];
                profile = &mp_profiles[mp_active_profile_index];
                choose_look(mp_menu_manager, &first, &second, pad, limit, team, (profile->f40 & D_004EC530[0]) != 0,
                            (profile->f40 & D_004EC530[1]) != 0, has_done);
                func_L00_007700A8(mp_session->f48, slot, match_setup->f0[slot], second, first, match_setup->f10E[slot],
                                  match_setup->fA0[slot]);
            }
        }
    }
    return ready_changed;
}
