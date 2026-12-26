#include "request_status.h"
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

typedef struct {
    u16 operation;
    u8 pad02[0x13];
    char name[0x13];
    s32 option;
} Request;

typedef struct {
    u8 pad00[0x10];
    s32 result;
    s32 previousResult;
    u8 pad18[0x4C];
    char *name;
} Context;

extern Context *mp_session;
extern u16 mp_game_request_header_l00[];
extern s32 D_00172284[];
extern char *libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 net_send_request_1_2f(void *, void *, s32);
extern void net_forward_game_player_refresh_reply(void);

/* Sends the session's name request and records error 0x39 if it could not be queued. */
s32 mp_game_request_player_refresh(u8 *state)
{
    Request request;
    s32 ok;
    Context *context;

    ok = 1;
    context = mp_session;
    *(s32 *)(state + 0xF94) = 0;
    request.operation = mp_game_request_header_l00[0];
    libc_strcpy(request.name, context->name);
    request.option = D_00172284[0];
    state[0x12] = 1;
    *(s32 *)(state + 0x18) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_2f(&request, (void *)net_forward_game_player_refresh_reply, 0));
    if (net_get_last_result() != 0) {
        context->result = 0x39;
        if (context->previousResult == 0)
            context->previousResult = 0x39;
        ok = 0;
    }
    return ok;
}
