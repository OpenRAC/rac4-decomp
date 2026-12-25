#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    u8 bytes[0x100];
} Block100;

typedef struct {
    u16 f0;
    u8 pad2[0x13];
    s8 name[0x13];
    s32 f28;
    Block100 data;
} Packet;

typedef struct {
    u8 pad0[0x624];
    u8 f624;
    u8 pad625[3];
    s32 f628;
} Profile;

extern Profile D_001721E0;
extern u16 D_0021E038[];
extern s32 net_get_session_key(s8 *arg0);
extern u64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern s32 net_send_request_1_84(u8 *obj, s32 arg1, s32 arg2);
extern void func_0015C2C0(u8 *o);
extern void net_set_last_result(s32);
extern s32 func_0015B558(void);
extern void func_0015A028(void);
extern void func_0015A050(void);

// Sends a 0x12C-byte packet (header, name, arg0, a copy of the 0x100-byte block at arg1) with func_0015C2C0 as
// callback, then polls the +0x624 flag: 0 on a func_0015B558 error, a 5000-tick timeout or a set +0x628 field, else 1.
s32 func_0015C108(s32 arg0, Block100 *arg1) {
    Packet pkt;
    s32 start;
    s32 ok;

    pkt.f0 = D_0021E038[0];
    net_get_session_key(pkt.name);
    pkt.f28 = arg0;
    pkt.data = *arg1;
    D_001721E0.f624 = 1;
    start = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_84((u8 *)&pkt, (s32)func_0015C2C0, 0));
    func_0015A028();
    ok = 1;
    while (D_001721E0.f624 != 0) {
        if (func_0015B558() != 0) {
            ok = 0;
            break;
        }
        func_0015A050();
        if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - start >= 0x1389) {
            ok = 0;
            break;
        }
    }
    D_001721E0.f624 = 0;
    if (ok != 0 && D_001721E0.f628 != 0) {
        ok = 0;
    }
    return ok;
}
