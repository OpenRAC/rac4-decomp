#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 func_1ED53A8(void *, void *, s32);
extern void net_forward_clan_request_ladder_reply();
extern u16 mp_clan_request_header[];

typedef struct {
    u16 message_id;
    u8 pad2[0x16];
    s32 stat_id;
    s32 start;
    s32 count;
    s32 filter;
} Type2;

/* Requests a page of a clan ladder (stat, start and count, probably) when that list is enabled,
   remembering the arguments for retries. Returns 0 if the request could not be sent. */
s32 mp_clan_request_ladder(u8 *clan, s32 stat_id, s32 start, s32 count) {
    Type2 request;
    s32 ok = 1;
    s32 filter;

    if (clan[0x4B8] != 0) {
        *(s32 *)(clan + 0x4B4) = start;
        *(s32 *)(clan + 0x4B0) = stat_id;
        request.message_id = mp_clan_request_header[0];
        filter = *(s32 *)(clan + 0x4CC);
        clan[0x4C0] = 1;
        request.stat_id = stat_id;
        request.start = start;
        request.filter = filter;
        request.count = count;
        *(s32 *)(clan + 0x4C4) = func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result(func_1ED53A8(&request, net_forward_clan_request_ladder_reply, 0));
        if (net_get_last_result() != 0) {
            ok = 0;
        }
    }
    return ok;
}
