/* cflags: -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0xA8];
    u8 visible;
} ConfirmationPanel;

typedef struct {
    u8 pad[0x108];
    ConfirmationPanel *panel;
} ConfirmationContext;

typedef s32 (*DialogPredicate)(void);

extern ConfirmationContext *mp_menu_manager;
extern s32 mp_lobby_slots[];
extern char mp_lobby_game_destination_format[];
extern s32 mp_lobby_destination_kind;
s32 mp_lobby_destination_channel __attribute__((weak)) = 0;
s32 mp_lobby_destination_game __attribute__((weak)) = 0;
u8 mp_lobby_destination_locked __attribute__((weak)) = 0;
extern char mp_lobby_destination_password;

extern void mp_lobby_host_time_stamp(void);
extern s32 libc_sscanf(void *, const char *, ...);
extern char *libc_strcpy(char *, const void *);
extern s32 net_game_get_world_id(void);
extern s32 mp_game_join_with_dialogs(s32, s32, char *, s32);
extern s32 text_get(s32);
extern s32 mp_lobby_must_abort(void);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);
extern s32 mp_lobby_leave(s32);

/* Handle the request only when the menu has no visible confirmation. */
s32 mp_lobby_on_game_destination(s32 event, u8 *request)
{
    s32 result = 1;
    ConfirmationContext *ctx = mp_menu_manager;

    mp_lobby_host_time_stamp();
    if (event == 2) {
        ConfirmationPanel *p = ctx->panel;
        ConfirmationPanel *q = NULL;
        if (p) {
            if (p->visible != 1)
                p = NULL;
            q = p;
        }
        if (!q) {
            s32 ok = 0;
            if (mp_lobby_slots[0] != -1)
                ok = result;
            if (ok) {
                if (libc_sscanf(request + 0x1B, mp_lobby_game_destination_format, &mp_lobby_destination_channel, &mp_lobby_destination_game) == event) {
                    s32 status;
                    char *text = &mp_lobby_destination_password;
                    mp_lobby_destination_locked = 0;
                    mp_lobby_destination_password = 0;
                    if (request[0x2C] == ':') {
                        mp_lobby_destination_locked = result;
                        libc_strcpy(text, request + 0x2D);
                    }
                    if (~net_game_get_world_id())
                        status = 1;
                    else
                        status = mp_game_join_with_dialogs(mp_lobby_destination_channel, mp_lobby_destination_game, text, 0);
                    if (status != 0) {
                        mp_lobby_destination_kind = 2;
                    } else {
                        s32 title = text_get(0x33F0);
                        s32 message = text_get(0x3401);
                        mp_menu_show_message_box(ctx, title, message, 4, mp_lobby_must_abort, 0, 0.6f, 0);
                        mp_lobby_leave(1);
                    }
                }
            }
            result = 2;
        }
    }
    return result;
}
