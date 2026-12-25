#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Panel Panel;

typedef struct {
    u8 pad0[0x14C];
    s32 (*status)(Panel *);
} PanelMethods;

struct Panel {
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
    void *f48;
    u8 pad4C[0x60 - 0x4C];
    u8 *service;
} Session;

extern u8 D_001723B1[];
extern Ui *mp_menu_manager;
extern s32 D_00220A54;
extern s32 D_00220A58;
extern Session *mp_session;
extern s32 mp_lobby_slots[];
extern const char *text_get(s32);
extern void func_L00_005FED90(s32, s32, s32);
extern void func_L00_00708FC0(void);
extern void mp_lobby_disband(void);
extern s32 mp_lobby_move_to_new_channel(void);
extern s32 mp_lobby_channel_create(void);
extern s32 func_L00_0070F878(s32);
extern s32 mp_menu_show_message_box(void *, const char *, const char *, s32, s32 (*)(void), s32, f32, s32);
extern s32 func_L00_00719EE8(void);
extern void func_L00_0076F280(void *);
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
void func_L00_0075BA00(Panel *panel, s32 dropped)
{
    s32 retry = D_001723B1[0];
    Ui *ui = mp_menu_manager;
    u8 *service = mp_session->service;
    const char *title;
    s32 next;
    s32 id;

    func_L00_0076F280(mp_session->f48);
    if (dropped != 0) {
        title = text_get(0x3103);
        mp_menu_show_message_box(ui, title, text_get(0x3104), 4, func_L00_00719EE8, 0, 0.6f, 0);
    }
    id = mp_lobby_slots[0];
    if (is_known(id)) {
        if (is_same(*mp_session->host, id)) {
            if (mp_lobby_move_to_new_channel() == 0) {
                title = text_get(0x3105);
                mp_menu_show_message_box(ui, title, text_get(0x3639), 4, func_L00_00719EE8, 0, 0.6f, 0);
                mp_lobby_disband();
                next = 0x1B;
            } else {
                next = 0x1C;
            }
        } else if (retry != 0 && mp_lobby_channel_create() != 0) {
            next = 0x2A;
            title = text_get(0x33FE);
            mp_menu_show_message_box(ui, title, text_get(0x33FF), 4, func_L00_00719EE8, 0, 0.6f, 0);
        } else {
            title = text_get(0x3105);
            mp_menu_show_message_box(ui, title, text_get(0x3107), 4, func_L00_00719EE8, 0, 0.6f, 0);
            func_L00_0070F878(1);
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
                    func_L00_00708FC0();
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
        D_00220A58 = -1;
        D_00220A54 = -1;
    }
    func_L00_005FED90(0, 0, 0x400);
}
