#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct Lobby {
    u8 pad0[0x10];
    s32 error;
    s32 first_error;
    u8 pad18[0x20];
    void *buddies;
    void *clan;
    void *x40;
    void *game_list;
    s32 game;
    void *ignore;
    void *ladder;
    void *cities;
    void *mail;
    u8 pad5C[4];
    void *channel;
    u8 *x64;
    void *news;
    u8 pad6C[0x1C];
    s32 disconnect_frames;
    s32 x8C;
} Lobby;

s32 net_get_last_result(void);
s32 func_00161350(void);
s32 func_00161138(void);
s32 mp_news_retry(void *);
s32 func_L00_0076B530(void *);
s32 func_L00_0076E638(void *);
s32 func_L00_00771C50(void *);
s32 func_L00_00774D78(s32);
s32 func_L00_00775B18(void *);
s32 mp_ignore_retry(void *);
s32 mp_ladder_retry(void *);
s32 mp_cities_retry(void *);
s32 func_L00_0077AC90(void *);
s32 mp_channel_poll(void *);

static inline u8 *profile(void) {
    return (u8 *)&D_001721E0;
}

/* Per-frame lobby update: records error 8 on a library error or a connection flag held for more
   than 60 frames, then updates each sub-object unless the lobby is busy. Returns 0 on failure. */
s32 mp_lobby_update_requests(Lobby *lobby) {
    s32 ok;
    s32 busy;
    u8 *p;

    ok = 1;
    if (profile()[0x2D4] == 0) {
        return 0;
    }
    if (net_get_last_result() != 0) {
        lobby->error = 8;
        if (lobby->first_error == 0) {
            lobby->first_error = 8;
        }
        ok = 0;
    }
    if (*(s32 *)(profile() + 0x2C4) != 0) {
        lobby->disconnect_frames++;
    } else {
        lobby->disconnect_frames = 0;
    }
    if (lobby->disconnect_frames >= 0x3D) {
        lobby->error = 8;
        if (lobby->first_error == 0) {
            lobby->first_error = 8;
        }
        ok = 0;
    }
    if (func_00161350() != 0) {
        if (*(s32 *)(profile() + 0x2C0) != 0) {
            lobby->x8C++;
        } else {
            lobby->x8C = 0;
        }
        if (lobby->x8C >= 0x3D) {
            lobby->error = 8;
            if (lobby->first_error == 0) {
                lobby->first_error = 8;
            }
            ok = 0;
        }
    }
    busy = 0;
    if (ok != 0) {
        p = lobby->x64;
        if (p != 0) {
            u8 r = 0;
            if (p[0x11E] == 0 || p[0x175] != 0) {
                r = 1;
            }
            busy = r;
        }
    }
    if (busy == 0) {
        if (ok != 0 && lobby->news != 0) {
            ok = mp_news_retry(lobby->news);
        }
        if (ok != 0 && lobby->buddies != 0) {
            ok = func_L00_0076B530(lobby->buddies);
        }
        if (ok != 0 && lobby->clan != 0) {
            ok = func_L00_0076E638(lobby->clan);
        }
        if (ok != 0 && lobby->x40 != 0) {
            ok = func_L00_00771C50(lobby->x40);
        }
        if (ok != 0 && lobby->game != 0 && ~func_00161138() != 0) {
            ok = func_L00_00774D78(lobby->game);
        }
        if (ok != 0 && lobby->game_list != 0) {
            ok = func_L00_00775B18(lobby->game_list);
        }
        if (ok != 0 && lobby->ignore != 0) {
            ok = mp_ignore_retry(lobby->ignore);
        }
        if (ok != 0 && lobby->ladder != 0) {
            ok = mp_ladder_retry(lobby->ladder);
        }
        if (ok != 0 && lobby->cities != 0) {
            ok = mp_cities_retry(lobby->cities);
        }
        if (ok != 0 && lobby->mail != 0) {
            ok = func_L00_0077AC90(lobby->mail);
        }
        if (ok != 0 && lobby->channel != 0) {
            ok = mp_channel_poll(lobby->channel);
        }
    }
    return ok;
}
