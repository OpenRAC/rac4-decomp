#include "common.h"

#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/multiplayer_confirmation.h"
#include "pal/request_761c88.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;
extern struct Context *mp_menu_manager;
extern s32 mp_lobby_must_abort(void);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, PalDialogPredicate, s32, f32, s32);

extern s32 D_L00_003F41E0[];
extern s32 mp_lobby_slots[];
extern char mp_lobby_id_format[];
s32 mp_lobby_id = -1;
extern s32 mp_message_send(PalRequest761C88 *request);
extern void mp_lobby_state_clear(void);
extern s32 mp_channel_join_game_chat(u8 *service, s32 action);
extern const char *text_get(s32 id);
extern s32 libc_sprintf(char *destination, const char *format, ...);
extern void mp_lobby_log_out(void);

/* Leaves the lobby: optionally tells the leader, resets the lobby state and, on the screen of
   kind 0x1C, rejoins a channel. Returns the send result. */
s32 mp_lobby_leave(s32 send_request)
{
    u8 *service = *(u8 **)((u8 *)mp_session + 0x60);
    PalConfirmationContext *context = (PalConfirmationContext *)mp_menu_manager;
    s32 result = 1;
    PalConfirmationPanel *panel;
    PalRequest761C88 request;

    if (send_request) {
        request.word_04 = 1;
        request.word_00 = D_L00_003F41E0[0];
        request.word_08 = mp_lobby_slots[0];
        libc_sprintf(request.text_1b, mp_lobby_id_format, mp_lobby_id);
        result = mp_message_send(&request);
    }
    mp_lobby_state_clear();

    panel = context->panel;
    if (panel->methods->status(panel) == 0x1C) {
        s32 next_state = 0x1B;
        s32 done;

        service[0x168] = 0;
        do {
            done = mp_channel_join_game_chat(service, 0);
            if (!done) {
                const char *title = text_get(0x2ED6);
                if (mp_menu_show_message_box(context, (s32)title, (s32)text_get(0x3633),
                                      0x28, mp_lobby_must_abort, 0, 0.6f, 0) == 0x20) {
                    next_state = 0xE;
                    mp_lobby_log_out();
                    done = 1;
                }
            }
        } while (!done);
        context->pending_state = next_state;
    }
    return result;
}
