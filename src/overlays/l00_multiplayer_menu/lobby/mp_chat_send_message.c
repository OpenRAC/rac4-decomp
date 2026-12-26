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

typedef struct Session {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[0x20];
    s32 *x34;
    u8 pad38[0x30];
    u8 *x68;
} Session;

extern s32 D_00220A08;
extern const char *text_get(s32 id);
extern char *libc_strncpy(char *, char *, s32);
extern char *libc_strcpy(char *, const char *);
extern s32 mp_news_check_text(u8 *arg0, u8 *arg1, s32 arg2);
extern s32 mp_message_send(Request *request);
extern void mp_chat_log_append_wrapped(s32, Request *, s32);
extern s32 mp_menu_play_sound(s32 identifier);

/* Retries `mp_news_check_text` on name behind error dialogs, then sends a request for it via `mp_message_send`. */
s32 mp_chat_send_message(char *name, s32 mode, s32 value)
{
    Session *session = mp_session;
    s32 *player = session->x34;
    struct Context *context = mp_menu_manager;
    u8 *names = session->x68;
    s32 done = 0;
    s32 result = 0;
    s32 state;
    Request request;

    while (done == 0 && result == 0) {
        result = mp_news_check_text(names, (u8 *)name, 0);
        if (result == 0) {
            state = session->x10;
            session->x10 = 0;
            if (state == 3) {
                done = 1;
                mp_menu_show_message_box(context, (s32)text_get(0x3114), (s32)text_get(0x3115), 4,
                                  mp_lobby_must_abort, 0, 0.6f, 0);
            } else if (mp_menu_show_message_box(context, (s32)text_get(0x2ED6), (s32)text_get(0x3430), 0x18,
                                         mp_lobby_must_abort, 0, 0.6f, 0) == 0x10) {
                done = 1;
            }
        }
    }

    if (result != 0) {
        request.word_00 = D_00220A08;
        request.word_04 = mode;
        if (mode == 1) {
            request.word_08 = value;
        }
        libc_strncpy(request.text_1b, name, 0x180);
        done = 0;
        request.text_1b[0x17F] = 0;
        do {
            result = mp_message_send(&request);
            if (result == 0) {
                if (mp_menu_show_message_box(context, (s32)text_get(0x2ED6), (s32)text_get(0x3430), 0x18,
                                      mp_lobby_must_abort, 0, 0.6f, 0) == 0x10) {
                    done = 1;
                }
            } else {
                if (mode == 0) {
                    request.word_08 = player[0];
                    libc_strcpy(request.text_0c, (char *)(player + 1));
                    mp_chat_log_append_wrapped(0, &request, 0);
                }
                done = 1;
            }
        } while (done == 0);
        if (result != 0) {
            mp_menu_play_sound(0xC3);
        }
    }
    return result;
}
