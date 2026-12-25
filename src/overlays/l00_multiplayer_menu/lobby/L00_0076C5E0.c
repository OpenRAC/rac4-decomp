#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_d4(void *, s32, s32);
extern s32 net_request_check_timeout(void *, s32);
extern void func_0015CF98(void);
extern u16 D_002217E0[];
extern void *mp_session;
extern u8 D_172160[];

/* Requests one ladder value of the clan and waits for the reply. Returns the record at
   clan+0x3AC, or NULL on failure or when there is no clan. */
u8 *func_L00_0076C5E0(u8 *clan, s32 stat_id, s32 mode) {
    u8 request[0x28];
    u8 *menu;
    u8 *net;
    u8 *record;
    s32 ok;
    s32 v;
    s32 one;

    v = *(s32 *)clan;
    menu = mp_session;
    if (v == -1) {
        return 0;
    }
    *(u16 *)request = D_002217E0[0];
    *(s32 *)(request + 0x18) = v;
    *(s32 *)(request + 0x1C) = stat_id;
    *(s32 *)(request + 0x20) = mode;
    clan[0x3A8] = 1;
    menu[0] = 1;
    *(s32 *)(menu + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_d4(request, (s32)func_0015CF98, 0));
    net = D_172160;

    ok = 1;
    record = clan + 0x3AC;
    one = 1;
    while (clan[0x3A8] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
            *(s32 *)(menu + 0x10) = 0x25;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x25;
            }
            ok = 0;
            break;
        }
        menu[0x1C] = one;
        func_0015A050();
        menu[0x1C] = 0;
        if (net_request_check_timeout(menu, 1) == 0) {
            ok = 0;
            break;
        }
    }
    menu[0] = 0;
    clan[0x3A8] = 0;
    if (ok != 0 && *(s32 *)(clan + 0x3CC) != 0) {
        *(s32 *)(menu + 0x10) = 0x25;
        if (*(s32 *)(menu + 0x14) == 0) {
            *(s32 *)(menu + 0x14) = 0x25;
        }
        ok = 0;
    }
    return ok ? record : 0;
}
