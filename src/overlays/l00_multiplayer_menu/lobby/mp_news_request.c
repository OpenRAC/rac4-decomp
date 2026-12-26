#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern void libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_00146D10(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_4b(u8 *obj, s32 arg1, s32 arg2);
extern s32 net_send_request_1_4c(u8 *obj, s32 arg1, s32 arg2);
extern void net_forward_news_request_reply(void);
extern u16 D_00221928[];
extern s32 mp_session;
typedef struct {
    char _p0[0x10];
    s32 f10;
    s32 f14;
    char _p18[0x64 - 0x18];
    void *f64;
} LobbyState;
/* Requests the announcements, all of them if arg1 is set, else the normal feed. Returns 0 and
   records menu error 0x5E if the send fails. */
s32 mp_news_request(u8 *news, s32 all) {
    u8 request[0x30];
    LobbyState *lobby = (LobbyState *)mp_session;
    void *temp_v1 = lobby->f64;
    s32 success;
    news[0x2F89] = 1;
    news[0x2F8A] = all;
    success = 1;
    if (all != 0) {
        *(u16 *)request = D_00221928[0];
        libc_strcpy(request + 0x15, temp_v1);
        *(s32 *)(request + 0x28) = func_00146D10();
        *(s32 *)(news + 0x2F8C) = func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result(net_send_request_1_4c(request, (s32)net_forward_news_request_reply, 0));
    } else {
        *(u16 *)request = D_00221928[0];
        libc_strcpy(request + 0x15, temp_v1);
        *(s32 *)(request + 0x28) = func_00146D10();
        *(s32 *)(news + 0x2F8C) = func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result(net_send_request_1_4b(request, (s32)net_forward_news_request_reply, 0));
    }
    if (net_get_last_result() != 0) {
        lobby->f10 = 0x5E;
        if (lobby->f14 == 0) {
            lobby->f14 = 0x5E;
        }
        success = 0;
    }
    return success;
}
