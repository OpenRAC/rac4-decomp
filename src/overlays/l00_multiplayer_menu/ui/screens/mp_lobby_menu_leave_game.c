#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct MpPanel MpPanel;

typedef struct {
    u8 pad0[0x14C];
    s32 (*status)(MpPanel *);
} PanelMethods;

struct MpPanel {
    u8 pad0[0x58];
    PanelMethods *methods;
    u8 pad5C[0x298 - 0x5C];
    u8 f298;
};

typedef struct {
    u8 pad0[0x118];
    s32 next;
} Ui;

typedef struct {
    u8 pad0[0x34];
    s32 *host;
    u8 pad38[0x48 - 0x38];
    void *game;
    u8 pad4C[0x60 - 0x4C];
    u8 *service;
} MpSession;

extern u8 D_001723B1[];
extern Ui *mp_menu_manager;
extern s32 mp_clan_challenge_accepted_game_id;
extern s32 mp_clan_challenge_accepted_world_id;
extern MpSession *mp_session;
extern s32 mp_lobby_slots[];
extern const char *text_get(s32);
extern void music_play_random_in_range(s32, s32, s32);
extern void mp_lobby_log_out(void);
extern void mp_lobby_disband(void);
extern s32 mp_lobby_move_to_new_channel(void);
extern s32 mp_lobby_channel_create(void);
extern s32 mp_lobby_leave(s32);
extern s32 mp_menu_show_message_box(void *, const char *, const char *, s32, s32 (*)(void), s32, f32, s32);
extern s32 mp_lobby_must_abort(void);
extern void mp_game_leave(void *);
extern s32 mp_channel_join_game_chat(u8 *, s32);

/* Tells whether an id is known and equal to another. */
static __inline__ u8 is_same(s32 first, s32 second)
{
    u8 result;

    return result = first != -1 && first == second;
}

/* Tells whether an id is known. */
static __inline__ s32 is_known(s32 id)
{
    s32 known = 0;

    if (id != -1) {
        known = 1;
    }
    return known;
}

/* Leaves a game: tells why, tries to find or to keep the connection, and picks the menu that comes next. */
void mp_lobby_menu_leave_game(MpPanel *panel, s32 dropped)
{
    s32 retry = D_001723B1[0];
    Ui *ui = mp_menu_manager;
    u8 *service = mp_session->service;
    const char *title;
    s32 next;
    s32 id;

    mp_game_leave(mp_session->game);
    if (dropped != 0) {
        title = text_get(0x3103);
        mp_menu_show_message_box(ui, title, text_get(0x3104), 4, mp_lobby_must_abort, 0, 0.6f, 0);
    }
    id = mp_lobby_slots[0];
    if (is_known(id)) {
        if (is_same(*mp_session->host, id)) {
            if (mp_lobby_move_to_new_channel() == 0) {
                title = text_get(0x3105);
                mp_menu_show_message_box(ui, title, text_get(0x3639), 4, mp_lobby_must_abort, 0, 0.6f, 0);
                mp_lobby_disband();
                next = 0x1B;
            } else {
                next = 0x1C;
            }
        } else if (retry != 0 && mp_lobby_channel_create() != 0) {
            next = 0x2A;
            title = text_get(0x33FE);
            mp_menu_show_message_box(ui, title, text_get(0x33FF), 4, mp_lobby_must_abort, 0, 0.6f, 0);
        } else {
            title = text_get(0x3105);
            mp_menu_show_message_box(ui, title, text_get(0x3107), 4, mp_lobby_must_abort, 0, 0.6f, 0);
            mp_lobby_leave(1);
            next = 0x1B;
        }
    } else {
        s32 done;
        s32 result;

        next = panel->methods->status(panel) == 0x1C || panel->methods->status(panel) == 0x12 ? 0x1B : 0x2A;
        service[0x168] = 0;
        done = 0;
        do {
            result = mp_channel_join_game_chat(service, 0);
            if (result == 0) {
                title = text_get(0x2ED6);
                if (mp_menu_show_message_box(ui, title, text_get(0x3633), 0x28, 0, 0, 0.6f, 0) == 0x20) {
                    done = 1;
                    mp_lobby_log_out();
                }
            } else {
                done = 1;
            }
        } while (done == 0);
        if (result == 0) {
            next = 0xE;
        }
    }
    ui->next = next;
    if (panel->f298 != 0) {
        mp_clan_challenge_accepted_world_id = -1;
        mp_clan_challenge_accepted_game_id = -1;
    }
    music_play_random_in_range(0, 0, 0x400);
}
