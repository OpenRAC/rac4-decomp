#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef s32 (*DialogPredicate)(void);
s32 mp_lobby_must_abort(void);
s32 mp_menu_show_message_box(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);
extern void *mp_session;
extern struct Context *mp_menu_manager;
typedef struct Request {
    s32 word_00, word_04, word_08;
    char text_0c[15];
    char text_1b[384];
    struct Request *next_19c;
} Request;

typedef struct Member {
    u8 pad0[0x1C];
    s32 player_id;
} Member;

typedef struct Team {
    s32 x0;
    s32 member_count;
    Member **members;
} Team;

typedef struct Teams {
    u8 x0;
    s32 current_team;
    u8 pad8[0x28];
    Team teams[1];
} Teams;

typedef struct Session {
    u8 pad0[0x34];
    s32 *local_player;
    u8 pad38[0x14];
    Teams *x4C;
} Session;

extern s32 D_L00_003F41E0[];
extern char mp_lobby_id_format[];
/* Keep the retail gp-relative load. The strong definition is in L00_00713698.c. */
s32 mp_lobby_id __attribute__((weak)) = -1;
extern const char *text_get(s32 id);
extern s32 libc_sprintf(char *destination, const char *format, ...);
extern s32 mp_message_send(Request *request);

/* Returns the current team of teams, or 0 when there is none. */
static inline Team *func_L00_007114F0_team(Teams *teams)
{
    Team *team = 0;

    if (teams->x0 != 0 && teams->current_team >= 0) {
        team = &teams->teams[teams->current_team];
    }
    return team;
}

/* Returns 1 when id is a member of the current team of teams. */
static inline u8 func_L00_007114F0_has(Teams *teams, s32 id)
{
    s32 found = 0;
    Team *team = func_L00_007114F0_team(teams);
    s32 i;

    if (team != 0) {
        for (i = 0; i < team->member_count; i++) {
            if (team->members[i]->player_id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Sends a request for player id until it succeeds or the retry dialog is cancelled; refuses self and team members. */
s32 mp_lobby_send_invite(s32 id)
{
    Session *session = mp_session;
    Teams *teams = session->x4C;
    s32 *player = session->local_player;
    struct Context *context = mp_menu_manager;
    s32 ok;
    s32 sent;
    Request request;

    request.word_00 = D_L00_003F41E0[1];
    request.word_04 = 1;
    request.word_08 = id;
    libc_sprintf(request.text_1b, mp_lobby_id_format, mp_lobby_id);
    ok = 1;
    if (id == player[0]) {
        ok = 0;
        mp_menu_show_message_box(context, (s32)text_get(0x33F0), (s32)text_get(0x33F1), 4,
                          mp_lobby_must_abort, 0, 0.6f, 0);
    }
    if (ok && func_L00_007114F0_has(teams, id)) {
        ok = 0;
        mp_menu_show_message_box(context, (s32)text_get(0x33F0), (s32)text_get(0x3631), 4,
                          mp_lobby_must_abort, 0, 0.6f, 0);
    }
    if (ok) {
        do {
            sent = mp_message_send(&request);
            if (sent == 0 && mp_menu_show_message_box(context, (s32)text_get(0x2ED6), (s32)text_get(0x33F4),
                                               0x18, mp_lobby_must_abort, 0, 0.6f, 0) == 0x10) {
                ok = 0;
                sent = 1;
            }
        } while (sent == 0);
    }
    return ok;
}
