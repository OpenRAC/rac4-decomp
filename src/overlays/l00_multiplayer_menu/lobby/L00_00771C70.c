#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Req {
    u16 x0;
    u8 pad2[0x16];
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
} Req;

typedef struct Ladder {
    u8 enabled;
    u8 pad1[7];
    u8 pending;
    u8 pad9[3];
    s32 request_time;
    u8 pad10[0x4C];
    s32 x5C;
    s32 x60;
    s32 capacity;
} Ladder;

extern u16 D_00221838[];
extern u8 D_0015D290[];

s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_4_0f(void *, void *, s32);
void net_set_last_result(s32);
s32 net_get_last_result(void);

/* Requests a ladder page described by two values and a flag, and marks it pending. Returns 0 if
   the send fails. */
s32 func_L00_00771C70(Ladder *ladder, s32 arg1, s32 arg2, s32 arg3)
{
    Req request;
    s32 ok = 1;

    if (ladder->enabled != 0) {
        ladder->x60 = arg2;
        ladder->x5C = arg1;
        request.x0 = D_00221838[0];
        ladder->pending = 1;
        request.x18 = arg1;
        request.x1C = arg2;
        request.x20 = arg3;
        request.x24 = ladder->capacity;
        ladder->request_time = func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result(net_send_request_4_0f(&request, D_0015D290, 0));
        if (net_get_last_result() != 0) {
            ok = 0;
        }
    }
    return ok;
}
