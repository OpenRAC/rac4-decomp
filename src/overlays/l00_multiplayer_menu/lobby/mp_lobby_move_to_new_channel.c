#include "common.h"
#include "pal/dialog_71d890.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
extern s32 mp_lobby_must_abort(void);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, PalDialogPredicate, s32, f32, s32);

typedef struct ChannelCreateRequest {
    char text[0x40];
    char detail[0x20];
    s32 f60;
    s32 kind;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} ChannelCreateRequest;

typedef struct LobbySlot {
    s32 f0;
    u8 pad4[0x28];
} LobbySlot;

struct Session { char pad[0x60]; u8 *f60; };

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern const char *text_get(s32);
extern s32 mp_channel_create(u8 *st, ChannelCreateRequest *info, s32 *out);
extern int mp_channel_join(void *, int, char *, int);
extern void mp_lobby_send_channel_id(s32 arg0);
extern struct Context *mp_menu_manager;
extern struct Session *mp_session;
extern LobbySlot mp_lobby_slots[];
extern s8 mp_lobby_player_channel_format[];
extern char mp_lobby_channel_empty_password[];
extern u8 mp_message_deferred_dispatch_enabled;
extern u8 mp_chat_log_wrapped;
extern s32 mp_chat_log_next;
/* Keep the retail gp-relative loads. The strong definitions are in L00_007130A8.c. */
s32 mp_lobby_id __attribute__((weak)) = 0;
s32 mp_lobby_destination_kind __attribute__((weak)) = 0;
s32 mp_lobby_channel_id __attribute__((weak)) = 0;
s32 mp_lobby_destination_channel __attribute__((weak)) = 0;
s32 mp_lobby_destination_game __attribute__((weak)) = 0;

static inline u8 swap_00220AD0(u8 value)
{
    u8 old = mp_message_deferred_dispatch_enabled;
    mp_message_deferred_dispatch_enabled = value;
    return old;
}

/* Creates and joins a chat channel for the lobby, retrying with a dialog, then tells the other
   slots to move to it. Returns 0 if the player gives up. */
s32 mp_lobby_move_to_new_channel(void)
{
    ChannelCreateRequest request;
    u8 *channel_service = mp_session->f60;
    struct Context *ctx = mp_menu_manager;
    s32 result = 1;
    s32 done;
    u8 saved;
    const char *title;
    const char *detail;
    s32 i;

    request.kind = 8;
    request.f60 = 0x14;
    request.detail[0] = 0;
    libc_sprintf((s8 *)request.text, mp_lobby_player_channel_format, mp_lobby_slots[0].f0, mp_lobby_id);
    saved = swap_00220AD0(0);
    do {
        done = mp_channel_create(channel_service, &request, &mp_lobby_channel_id);
        if (done != 0)
            break;
        if (mp_lobby_channel_id != -1) {
            done = 1;
        } else {
            title = text_get(0x2ED6);
            detail = text_get(0x33FA);
            if (mp_menu_show_message_box(ctx, (s32)title, (s32)detail, 0x18, mp_lobby_must_abort, 0, 0.6f, 0) == 0x10) {
                done = 1;
                result = 0;
            }
        }
    } while (done == 0);
    if (result) {
        channel_service[0x168] = 0;
        mp_chat_log_wrapped = 0;
        mp_chat_log_next = 0;
        do {
            done = mp_channel_join(channel_service, mp_lobby_channel_id, mp_lobby_channel_empty_password, 1);
            if (done != 0)
                break;
            title = text_get(0x2ED6);
            detail = text_get(0x33FB);
            if (mp_menu_show_message_box(ctx, (s32)title, (s32)detail, 0x18, mp_lobby_must_abort, 0, 0.6f, 0) == 0x10) {
                done = 1;
                result = 0;
            }
        } while (done == 0);
        if (result) {
            mp_lobby_destination_channel = mp_lobby_channel_id;
            mp_lobby_destination_game = -1;
            mp_lobby_destination_kind = 1;
            for (i = 1; i < 5; i++) {
                if (mp_lobby_slots[i].f0 != -1) {
                    mp_lobby_send_channel_id(mp_lobby_slots[i].f0);
                }
            }
        }
    }
    mp_message_deferred_dispatch_enabled = saved;
    return result;
}
