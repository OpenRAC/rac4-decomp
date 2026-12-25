#include "common.h"
#include "names/core.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 func_1ED53A8(void *, void *, s32);
extern void func_0015CEF8();
extern u16 D_002217E0[];

typedef struct {
    u16 f0;
    u8 pad2[0x16];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Type2;

/* Requests a page of a clan ladder (stat, start and count, probably) when that list is enabled,
   remembering the arguments for retries. Returns 0 if the request could not be sent. */
s32 func_L00_0076B020(u8 *clan, s32 stat_id, s32 start, s32 count) {
    Type2 request;
    s32 ok = 1;
    s32 filter;

    if (clan[0x4B8] != 0) {
        *(s32 *)(clan + 0x4B4) = start;
        *(s32 *)(clan + 0x4B0) = stat_id;
        request.f0 = D_002217E0[0];
        filter = *(s32 *)(clan + 0x4CC);
        clan[0x4C0] = 1;
        request.f18 = stat_id;
        request.f1C = start;
        request.f24 = filter;
        request.f20 = count;
        *(s32 *)(clan + 0x4C4) = func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result(func_1ED53A8(&request, func_0015CEF8, 0));
        if (net_get_last_result() != 0) {
            ok = 0;
        }
    }
    return ok;
}
