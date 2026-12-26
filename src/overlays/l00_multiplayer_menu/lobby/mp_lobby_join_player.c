#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 word_00, word_04, word_08;
    char text_0c[15];
    char text_1b[384];
    void *next_19c;
} Request;

typedef s32 (*DialogPredicate)(void);

typedef struct Panel Panel;
typedef struct {
    u8 pad0[0x144];
    s32 (*status)(Panel *);
} Methods;
struct Panel {
    u8 pad0[0x58];
    Methods *methods;
};
typedef struct {
    u8 pad0[0x108];
    Panel *panel;
    u8 pad10C[0xC];
    s32 pending_state;
} Context;

extern char *libc_strcpy(char *, char *);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 mp_message_send(Request *request);
extern s32 mp_game_join_with_dialogs(s32, s32, s32, s32);
extern void mp_lobby_state_clear(void);
extern s32 mp_lobby_leave(s32 send_request);
extern s32 mp_menu_show_message_box(void *arg0, s32 arg1, s32 arg2, s32 arg3, DialogPredicate arg4, s32 arg5, f32 arg7, s32 arg6);
extern s32 mp_lobby_must_abort(void);
extern s32 mp_channel_join(u8 *, s32, const char *, s32);

extern s32 online_session_state_short[];
extern u8 mp_chat_log_wrapped;
extern s32 mp_chat_log_next;
extern char mp_lobby_channel_empty_password[];
extern char mp_lobby_join_request_format[];
extern Context *mp_menu_manager;
extern u8 *mp_session;
extern char mp_lobby_destination_password;
extern s32 mp_lobby_slots[];
extern u8 mp_lobby_status_text[];
extern s32 mp_lobby_message_types[];

s32 mp_lobby_id = 0;
u8 mp_lobby_join_reply_pending = 0;
u8 mp_lobby_join_accepted = 0;
s32 mp_lobby_destination_kind = 0;
s32 mp_lobby_channel_id = 0;
s32 mp_lobby_destination_channel = 0;
s32 mp_lobby_destination_game = 0;

/* Sends a join request, waits for the reply and then runs the follow-up request, showing a dialog on failure. */
s32 mp_lobby_join_player(s32 id, s32 code) {
    Request request;
    u8 *service = *(u8 **)(mp_session + 0x60);
    Context *context = mp_menu_manager;
    s32 result;
    s32 done;
    s32 start;
    s32 elapsed;

    request.word_00 = mp_lobby_message_types[0];
    request.word_04 = 1;
    request.word_08 = id;
    libc_sprintf((s8 *)request.text_1b, (s8 *)mp_lobby_join_request_format, code, online_session_state_short[5]);
    mp_lobby_state_clear();
    mp_lobby_id = code;
    mp_lobby_slots[0] = id;
    start = func_0012FEB0(timer_get_ticks(), 0x24000);
    mp_lobby_join_reply_pending = 1;
    mp_lobby_slots[9] = start;
    result = mp_message_send(&request);
    if (result) {
        s32 received = 0;
        do {
            net_run_wait_update_callback();
            elapsed = (s32)func_0012FEB0(timer_get_ticks(), 0x24000) - start;
            if (!mp_lobby_join_reply_pending) {
                received = 1;
            } else if (elapsed > 10000) {
                libc_strcpy((char *)mp_lobby_status_text, (char *)func_L00_005C9F50(0x33FD));
                received = 1;
            }
        } while (!received);
        result = 0;
        if (mp_lobby_join_reply_pending) {
            mp_lobby_join_reply_pending = 0;
        } else {
            result = mp_lobby_join_accepted;
            mp_lobby_join_accepted = 0;
        }
    }
    if (result) {
        if (mp_lobby_destination_kind == 1) {
            mp_menu_show_message_box(context, func_L00_005C9F50(0x33FE), func_L00_005C9F50(0x33FF), 4, mp_lobby_must_abort, 0, 0.6f, 0);
            service[0x168] = 0;
            mp_chat_log_wrapped = 0;
            mp_chat_log_next = 0;
            do {
                done = mp_channel_join(service, mp_lobby_channel_id, mp_lobby_channel_empty_password, 1);
                if (done != 0)
                    break;
                if (mp_menu_show_message_box(context, func_L00_005C9F50(0x2ED6), func_L00_005C9F50(0x3400), 0x18, mp_lobby_must_abort, 0, 0.6f, 0) == 0x10) {
                    done = 1;
                    result = 0;
                }
            } while (done == 0);
            if (result) {
                mp_lobby_destination_kind = 1;
                if ((*(Panel **)((u8 *)context + 0x108))->methods->status(*(Panel **)((u8 *)context + 0x108)) != 0x1C)
                    context->pending_state = 0x1C;
            } else {
                mp_menu_show_message_box(context, func_L00_005C9F50(0x33F0), func_L00_005C9F50(0x3401), 4, mp_lobby_must_abort, 0, 0.6f, 0);
            }
        } else if (mp_lobby_destination_kind == 2) {
            mp_menu_show_message_box(context, func_L00_005C9F50(0x33FE), func_L00_005C9F50(0x3402), 4, mp_lobby_must_abort, 0, 0.6f, 0);
            result = mp_game_join_with_dialogs(mp_lobby_destination_channel, mp_lobby_destination_game, (s32)&mp_lobby_destination_password, 0);
            if (result) {
                mp_lobby_destination_kind = 2;
            } else {
                mp_menu_show_message_box(context, func_L00_005C9F50(0x33F0), func_L00_005C9F50(0x3401), 4, mp_lobby_must_abort, 0, 0.6f, 0);
            }
        }
    } else {
        mp_menu_show_message_box(context, func_L00_005C9F50(0x33F0), (s32)mp_lobby_status_text, 4, mp_lobby_must_abort, 0, 0.6f, 0);
    }
    if (!result) {
        mp_lobby_leave(1);
        mp_lobby_state_clear();
    }
    return result;
}
