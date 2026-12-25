#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern void libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_72(u8 *obj, s32 arg1, s32 arg2);
extern s64 func_L00_00769DE0(void *);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern void func_0015D0B0(void);
extern u16 D_002217E0[];
extern s32 mp_session;
extern u8 D_172160[];

/* Deletes a clan message and waits for the reply, then requests the message list again. Returns
   0 on failure. */
s64 func_L00_007687A8(u8 *clan, s32 message_id) {
    u8 *menu = (u8 *)mp_session;
    s32 request[12];
    u8 *tbl;
    s32 busy;
    s64 ok = 1;
    s32 v;
    char *name;

    name = *(char **)(menu + 0x64);
    *(u16 *)request = D_002217E0[0];
    libc_strcpy((u8 *)request + 0x15, name);
    request[10] = message_id;
    clan[0x88] = 1;
    menu[0] = 1;
    *(s32 *)(menu + 8) = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_72((u8 *)request, (s32)func_0015D0B0, 0));
    busy = 1;
    tbl = D_172160;
    while (clan[0x88] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(tbl + 0x2C4) != 0) {
            *(s32 *)(menu + 0x10) = 0x1F;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x1F;
            }
            ok = 0;
            break;
        }
        menu[0x1C] = busy;
        func_0015A050();
        menu[0x1C] = 0;
        if (net_request_check_timeout(menu, 1) == 0) {
            ok = 0;
            break;
        }
    }
    menu[0] = 0;
    clan[0x88] = 0;
    if (ok != 0) {
        v = *(s32 *)(clan + 0x8C);
        if (v == -0x3DE) {
            v = 0x23;
        } else if (v != 0) {
            v = 0x1F;
        } else {
            goto skip;
        }
        *(s32 *)(menu + 0x10) = v;
        if (*(s32 *)(menu + 0x14) == 0) {
            *(s32 *)(menu + 0x14) = v;
        }
        ok = 0;
skip:
        if (ok != 0 && clan[0x408] != 0 && clan[0x410] == 0) {
            ok = func_L00_00769DE0(clan);
        }
    }
    return ok;
}
