#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct MpLadderPageRequest {
    u16 header;
    u8 pad2[0x16];
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 max_entries;
} MpLadderPageRequest;

typedef struct MpLadderPageState {
    u8 enabled;
    u8 pad1[7];
    u8 pending;
    u8 pad9[3];
    s32 request_time;
    u8 pad10[0x4C];
    s32 x5C;
    s32 x60;
    s32 capacity;
} MpLadderPageState;

extern u16 mp_ladder_message_header[];
extern u8 mp_ladder_page_reply[];

s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_4_0f(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);

/* Requests a ladder page described by two values and a flag, and marks it pending. Returns 0 if
   the send fails. */
s32 mp_ladder_request_page(MpLadderPageState *ladder, s32 arg1, s32 arg2, s32 arg3)
{
    MpLadderPageRequest request;
    s32 ok = 1;

    if (ladder->enabled != 0) {
        ladder->x60 = arg2;
        ladder->x5C = arg1;
        request.header = mp_ladder_message_header[0];
        ladder->pending = 1;
        request.x18 = arg1;
        request.x1C = arg2;
        request.x20 = arg3;
        request.max_entries = ladder->capacity;
        ladder->request_time = func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result_pal(net_send_request_4_0f(&request, mp_ladder_page_reply, 0));
        if (net_get_last_result() != 0) {
            ok = 0;
        }
    }
    return ok;
}
