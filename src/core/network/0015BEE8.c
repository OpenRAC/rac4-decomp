#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

struct Type0 {
    u8 pad0[0x618];
    u8 unk618;
    s32 unk61C;
    s32 unk620;
};

struct Type1 {
    u16 unk0;
    u8 pad2[0x16];
    s32 unk18;
    s32 unk1C;
};

extern struct Type0 online_session_state;
extern u16 D_0021DFB0[];
extern u64 timer_get_ticks(void);
extern void func_0015A028(void);
extern void func_0015A050(void);
extern void net_set_last_result(s32);
extern s32 net_get_last_result(void);
extern s32 func_01ED81F8(void *, void *, s32);
extern void func_0015C018(void);

/* Sends a request for two values and waits up to 5 seconds for its reply. Returns 1 on success,
   0 on a send error, timeout or nonzero status. */
s32 func_0015BEE8(s32 first, s32 second, s32 user_data) {
    struct Type1 request;
    s32 start_ms;
    s32 ok;

    request.unk18 = first;
    request.unk1C = second;
    request.unk0 = D_0021DFB0[0];
    online_session_state.unk618 = 1;
    start_ms = (s32)(timer_get_ticks() / 0x24000);
    online_session_state.unk61C = user_data;
    net_set_last_result(func_01ED81F8(&request, func_0015C018, 0));
    func_0015A028();
    ok = 1;
    while (online_session_state.unk618 != 0) {
        if (net_get_last_result() != 0) {
            ok = 0;
            break;
        }
        func_0015A050();
        if ((s32)(timer_get_ticks() / 0x24000) - start_ms > 5000) {
            ok = 0;
            break;
        }
    }
    online_session_state.unk618 = 0;
    if (ok != 0 && online_session_state.unk620 != 0) {
        ok = 0;
    }
    return ok;
}
