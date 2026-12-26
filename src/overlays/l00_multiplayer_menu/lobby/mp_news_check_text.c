#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char *libc_strcpy(char *, char *);
extern s32 libc_strlen(u8 *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_98(u8 *obj, s32 arg1, s32 arg2);
extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern void net_forward_news_check_text_reply(void);
extern u16 D_00221928[];
extern s32 mp_session;
typedef struct { u8 pad0[0x2C4]; s32 f2C4; } OnlineSession;
extern OnlineSession online_session_state_short;

/* Sends text to the server to be checked and waits for the answer. Returns 1 if accepted;
   otherwise 0, with menu error 2, 3 or 0x5D. */
s32 mp_news_check_text(u8 *news, u8 *text, s32 mode) {
    u8 request[0x70];
    u8 *lobby;
    s32 error;

    *(u16 *)request = D_00221928[0];
    lobby = (u8 *)mp_session;
    libc_strcpy((char *)(request + 0x15), *(char **)(lobby + 0x64));
    *(s32 *)(request + 0x28) = mode;
    text_to_utf8_n_mp((s32)(request + 0x2C), (s32)text, libc_strlen(text));
    news[0] = 1;
    lobby[0] = 1;
    *(s32 *)(lobby + 0x8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_98(request, (s32)net_forward_news_check_text_reply, 0));
    while (news[0] != 0) {
        if (net_get_last_result() == 0 && online_session_state_short.f2C4 == 0) {
            lobby[0x1C] = 1;
            net_run_wait_update_callback();
            lobby[0x1C] = 0;
            if (net_request_check_timeout(lobby, 1) != 0) {
                continue;
            }
            error = 2;
        } else {
            error = 0x5D;
        }
        *(s32 *)(lobby + 0x10) = error;
        if (*(s32 *)(lobby + 0x14) == 0) {
            *(s32 *)(lobby + 0x14) = error;
        }
        news[0] = 0;
        return 0;
    }
    lobby[0] = 0;
    news[0] = 0;
    if (*(s32 *)(news + 0x5C) == -0x3C6) {
        *(s32 *)(lobby + 0x10) = 3;
        if (*(s32 *)(lobby + 0x14) == 0) {
            *(s32 *)(lobby + 0x14) = 3;
        }
        return 0;
    }
    if (*(s32 *)(news + 0x5C) == -0x3C7) {
        *(s32 *)(lobby + 0x10) = 0x5D;
        if (*(s32 *)(lobby + 0x14) == 0) {
            *(s32 *)(lobby + 0x14) = 0x5D;
        }
        return 0;
    }
    return 1;
}
