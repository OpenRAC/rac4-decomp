#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern Type4 online_session_state;

typedef struct MpLobby {
    u8 pad0[0x10];
    s32 error;
    s32 first_error;
    u8 pad18[0x20];
    void *buddies;
    void *clan;
    void *file_pool;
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
    s32 flag_frames;
} MpLobby;

s32 net_get_last_result(void);
s32 net_lobby_is_connected(void);
s32 net_game_get_world_id(void);
s32 mp_news_retry(void *);
s32 mp_buddies_retry_request(void *);
s32 mp_clan_retry_requests(void *);
s32 net_file_pool_update(void *);
s32 mp_game_poll(s32);
s32 mp_game_list_poll(void *);
s32 mp_ignore_retry(void *);
s32 mp_ladder_retry(void *);
s32 mp_cities_retry(void *);
s32 mp_mail_update(void *);
s32 mp_channel_poll(void *);

static inline u8 *profile(void) {
    return (u8 *)&online_session_state;
}

/* Per-frame lobby update: records error 8 on a library error or a connection flag held for more
   than 60 frames, then updates each sub-object unless the lobby is busy. Returns 0 on failure. */
s32 mp_lobby_update_requests(MpLobby *lobby) {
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
    if (net_lobby_is_connected() != 0) {
        if (*(s32 *)(profile() + 0x2C0) != 0) {
            lobby->flag_frames++;
        } else {
            lobby->flag_frames = 0;
        }
        if (lobby->flag_frames >= 0x3D) {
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
            ok = mp_buddies_retry_request(lobby->buddies);
        }
        if (ok != 0 && lobby->clan != 0) {
            ok = mp_clan_retry_requests(lobby->clan);
        }
        if (ok != 0 && lobby->file_pool != 0) {
            ok = net_file_pool_update(lobby->file_pool);
        }
        if (ok != 0 && lobby->game != 0 && ~net_game_get_world_id() != 0) {
            ok = mp_game_poll(lobby->game);
        }
        if (ok != 0 && lobby->game_list != 0) {
            ok = mp_game_list_poll(lobby->game_list);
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
            ok = mp_mail_update(lobby->mail);
        }
        if (ok != 0 && lobby->channel != 0) {
            ok = mp_channel_poll(lobby->channel);
        }
    }
    return ok;
}
