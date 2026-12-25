/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 x[100];
} Blk;

typedef struct {
    u16 kind;
    u8 pad2[0x16];
    s32 which;
    Blk blk;
} Msg;

typedef struct {
    u8 pad0[0x610];
    u8 f610;
    u8 pad611[3];
    s32 f614;
} Type1;

extern Type1 online_session_state;
extern u16 D_0021DFB0;
extern void func_0015BC58(u8 *);
extern u64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern s32 net_send_request_4_0b(u8 *, s32, s32);
extern void net_set_last_result(s32);
extern s32 net_get_last_result(void);
extern void func_0015A028(void);
extern void func_0015A050(void);

/* Sends a message (D_0021DFB0 header, `which` at +0x18, the 0x190-byte block at +0x1C) with
   func_0015BC58 as callback, then polls until the +0x610 flag clears: 0 on a `net_get_last_result`
   error, a 5000-tick timeout or a set +0x614 field, else 1. */
s32 func_0015BA20(s32 which, Blk *src)
{
    Msg msg;
    s32 start;
    s32 ok;

    msg.kind = D_0021DFB0;
    msg.which = which;
    msg.blk = *src;
    online_session_state.f610 = 1;
    start = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_4_0b((u8 *)&msg, (s32)func_0015BC58, 0));
    func_0015A028();
    ok = 1;
    while (online_session_state.f610 != 0) {
        if (net_get_last_result() != 0) {
            ok = 0;
            break;
        }
        func_0015A050();
        if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - start >= 0x1389) {
            ok = 0;
            break;
        }
    }
    online_session_state.f610 = 0;
    if (ok != 0 && online_session_state.f614 != 0) {
        ok = 0;
    }
    return ok;
}
