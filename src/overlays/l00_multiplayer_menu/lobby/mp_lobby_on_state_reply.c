/* cflags: -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    u8 has_headset;
    s32 players_on_console;
    s32 connection_index;
    char f10[0x10];
    s32 is_waiting_reply;
    s32 reply_time;
    s32 tries_left;
} LobbySlot;

typedef struct {
    u8 pad0[0xA8];
    u8 visible;
} ConfirmationPanel;

typedef struct {
    u8 pad0[0x108];
    ConfirmationPanel *panel;
} ConfirmationContext;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0xF];
    u8 f1B;
    u8 f1C;
    u8 f1D;
    char f1E[1];
} LobbyMessage;

typedef s32 (*DialogPredicate)(void);

extern ConfirmationContext *mp_menu_manager;
extern LobbySlot mp_lobby_slots[];
extern s32 mp_session;
extern char mp_lobby_state_reply_scan_format[];
s32 mp_lobby_id __attribute__((weak)) = 0;

extern void mp_lobby_host_time_stamp(void);
extern s32 libc_sscanf(void *, const char *, ...);
extern s32 libc_sprintf(char *, const char *, ...);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern const char *text_get(s32);
extern s32 mp_lobby_must_abort(void);
extern s32 mp_menu_show_message_box(void *, const char *, const char *, s32, DialogPredicate, s32, f32, s32);
extern s32 mp_lobby_drop_player(s32, u8 *);

static __inline__ u8 same_id(s32 a, s32 b)
{
    u8 result;

    return result = a != -1 && a == b;
}

/* Handles a member reply to the lobby state: on an accept stores the headset flag, player count
   and connection index in the slot; otherwise shows that the player refused and drops the slot. */
s32 mp_lobby_on_state_reply(s32 event, LobbyMessage *reply)
{
    s32 result = 1;
    ConfirmationContext *ctx = mp_menu_manager;

    mp_lobby_host_time_stamp();
    if (event == 2) {
        s32 ok = 0;
        s32 id = mp_lobby_slots[0].f0;

        if (id != -1)
            ok = result;
        if (ok && same_id(**(s32 **)((u8 *)mp_session + 0x34), id)) {
            u8 kind = reply->f1B;
            s32 slot;
            s32 none;
            s32 i;
            s32 sender = reply->f8;

            for (i = 0; i < 5; i++) {
                if (sender == mp_lobby_slots[i].f0)
                    break;
            }
            none = i == 5 ? -1 : i;
            slot = none;
            none = -1;

            if (kind == 'Y') {
                if (slot != none && mp_lobby_slots[slot].is_waiting_reply == 1) {
                    s32 key;
                    s32 value;

                    if (reply->f1C == '+')
                        mp_lobby_slots[slot].has_headset = 1;
                    else if (reply->f1C == '-')
                        mp_lobby_slots[slot].has_headset = 0;
                    if (reply->f1D == '1')
                        mp_lobby_slots[slot].players_on_console = 1;
                    else if (reply->f1D == '2')
                        mp_lobby_slots[slot].players_on_console = 2;
                    if (libc_sscanf(reply->f1E, mp_lobby_state_reply_scan_format, &key, &value) == 2 && key == mp_lobby_id)
                        mp_lobby_slots[slot].connection_index = value;
                    {
                        s32 now = func_0012FEB0(timer_get_ticks(), 0x24000);
                        mp_lobby_slots[slot].is_waiting_reply = 0;
                        mp_lobby_slots[slot].reply_time = now;
                        mp_lobby_slots[slot].tries_left = 4;
                    }
                }
                result = 2;
            } else {
                ConfirmationPanel *p = ctx->panel;
                ConfirmationPanel *q = NULL;
                if (p) {
                    if (p->visible != 1)
                        p = NULL;
                    q = p;
                }
                if (!q) {
                    if (slot != none) {
                        char text[0x100];

                        libc_sprintf(text, text_get(0x33F7), mp_lobby_slots[slot].f10);
                        mp_menu_show_message_box(ctx, text_get(0x2ED6), text, 4, mp_lobby_must_abort, 0, 0.6f, 0);
                        mp_lobby_drop_player(reply->f8, &reply->f1B);
                    }
                    result = 2;
                }
            }
        } else {
            result = 2;
        }
    }
    return result;
}
