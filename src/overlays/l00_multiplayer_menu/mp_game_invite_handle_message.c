#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 sender_id;
    s32 f4;
    s32 f8;
    char sender_name[0xF];
    char invite_data[0x1A];
    u8 password_marker;
    char password[0x20];
} Message;

typedef struct Peer Peer;
struct Peer {
    s32 sender_id;
    s32 f4;
    s32 f8;
    char _pC[0x190];
    Peer *next;
};

typedef struct {
    char _p0[0x34];
    s32 *f34;
} Session;

typedef s32 (*Predicate)(void *);

extern void *mp_menu_manager;
extern Peer *mp_message_queue_head;
extern s32 mp_lobby_slots[];
extern Session *mp_session;
extern char mp_game_invite_format[];
extern s32 text_get(s32);
extern s32 libc_sscanf(const char *, const char *, ...);
extern s32 libc_sprintf(char *, const char *, ...);
extern char *libc_strcpy(char *, const char *);
extern char *libc_strncpy(char *, const char *, s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, Predicate, s32, f32, s32);
extern s32 mp_lobby_must_abort(void *);
extern void mp_lobby_disband(void);
extern s32 mp_lobby_leave(s32);
extern s32 mp_game_join_with_dialogs(s32, s32, s32, s32);

typedef struct {
    u8 value;
} Flag;

/* Whether the player is in a party. */
static inline u8 in_party(void) {
    s32 joined = 0;

    if (mp_lobby_slots[0] != -1) {
        joined = 1;
    }
    return joined;
}

/* Whether the player leads the party. */
static inline u8 is_leader(void) {
    Flag same;
    s32 leader = *mp_session->f34;

    same.value = 0;
    if (leader != -1) {
        same.value = leader == mp_lobby_slots[0];
    }
    return same.value;
}

/* Handles a message from another player: an invitation is put to the user, who joins the game it names; any other kind is
   passed on unless its sender is already on the list. */
s32 mp_game_invite_handle_message(s32 kind, Message *message) {
    char text[0x100];
    char password[0x10];
    s32 game;
    s32 server;
    s32 party;
    void *screen = mp_menu_manager;
    Peer *peer;
    s32 has_party;
    s32 join;
    s32 title;
    s32 accept;
    s32 answer;
    f32 scale;
    Predicate ask;
    s32 result = 0;

    if (kind == 1) {
        has_party = 0;
        if (libc_sscanf(message->invite_data, mp_game_invite_format, &game, &server, &party) == 3) {
            if (party == -1) {
                libc_sprintf(text, (char *)text_get(0x1331), message->sender_name);
            } else {
                has_party = 1;
                libc_strcpy(text, (char *)text_get(0x344B));
            }
            scale = 0.6f;
            title = text_get(0x344C);
            accept = 1;
            ask = mp_lobby_must_abort;
            answer = mp_menu_show_message_box(screen, title, (s32)text, 3, ask, 0, scale, 0);
            if (answer == accept) {
                join = 0;
                if (in_party()) {
                    if (is_leader()) {
                        if (has_party) {
                            title = text_get(0x30FB);
                            answer = mp_menu_show_message_box(screen, title, text_get(0x351E), 3, 0, 0, scale, 0);
                            if (answer == accept) {
                                mp_lobby_disband();
                                join = 1;
                            }
                        } else {
                            join = 1;
                        }
                    } else {
                        title = text_get(0x30FD);
                        answer = mp_menu_show_message_box(screen, title, text_get(0x351F), 3, ask, 0, scale, 0);
                        if (answer == accept) {
                            mp_lobby_leave(1);
                            join = 1;
                        }
                    }
                } else {
                    join = 1;
                }
                if (join) {
                    password[0] = 0;
                    if (message->password_marker == ':') {
                        libc_strncpy(password, message->password, 14);
                        password[13] = 0;
                    }
                    mp_game_join_with_dialogs(game, server, (s32)password, 0);
                }
            }
        }
        result = 2;
    } else {
        for (peer = mp_message_queue_head; peer != 0; peer = peer->next) {
            if (peer->sender_id == message->sender_id && peer->f8 == message->f8) {
                result = 2;
                break;
            }
        }
    }
    return result;
}
