#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x10E];
    u8 state;
} Match;

typedef struct {
    u8 pad00[0x30];
    u8 flag;
} Session;

typedef struct {
    u8 pad00[0x34];
    s32 *owner;
    u8 pad38[4];
    Session *session;
} Network;

typedef struct {
    u8 pad00[0x298];
    u8 leader;
} Lobby;

extern Match *match_setup;
extern void *mp_menu_manager;
extern s32 mp_lobby_slots[];
extern Network *mp_session;
extern s32 text_get(s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, void *, s32, f32, s32);
extern void mp_lobby_must_abort(void);
extern void mp_lobby_menu_leave_game(Lobby *, s32);

typedef struct {
    u8 on;
} Flag;

/* Whether the player leads the party. */
static inline u8 is_leader(void) {
    Flag same;
    s32 leader = *mp_session->owner;

    same.on = 0;
    if (leader != -1) {
        same.on = leader == mp_lobby_slots[0];
    }
    return same.on;
}

/* 1 for a real player id. */
static inline s32 is_valid(s32 id) {
    s32 valid = 0;

    if (id != -1) {
        valid = 1;
    }
    return valid;
}

/* Ask the player to confirm the lobby action, with a prompt that depends on who owns the session, and do it when accepted. */
void mp_lobby_menu_confirm_leave(Lobby *lobby) {
    void *window = mp_menu_manager;
    s32 answer;

    if (match_setup != 0 && match_setup->state >= 7) {
        return;
    }
    if (is_valid(mp_lobby_slots[0]) && !is_leader()) {
        answer = mp_menu_show_message_box(window, text_get(0x30FD), text_get(0x30FE), 3, mp_lobby_must_abort, 0, 0.6f, 0);
    } else if (lobby->leader != 0 && mp_session->session->flag != 0) {
        answer = mp_menu_show_message_box(window, text_get(0x30FF), text_get(0x3638), 3, mp_lobby_must_abort, 0, 0.6f, 0);
    } else {
        answer = mp_menu_show_message_box(window, text_get(0x30FF), text_get(0x1643), 3, mp_lobby_must_abort, 0, 0.6f, 0);
    }
    if (answer == 1) {
        mp_lobby_menu_leave_game(lobby, 0);
    }
}
