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
extern s32 net_send_request_1_66(u8 *obj, s32 arg1, s32 arg2);
extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern int func_L00_00767A50(void *, int);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern u16 D_002217E0[];
extern u8 *mp_session;
extern u8 D_172160[];
extern u8 func_0015CF48[];

/* Accepts or declines a clan invitation (response 1 or 2, probably in that order) with a
   message, waits for the reply and then reloads the clan. Returns 0 on failure. */
s32 func_L00_00769440(u8 *clan, s32 invite_id, s32 response, s32 message) {
    s32 request[64];
    s32 ok;
    u8 *menu = mp_session;
    u8 *d;
    void *name = *(void **)(menu + 0x64);

    *(u16 *)request = D_002217E0[0];
    libc_strcpy((u8 *)request + 0x15, name);
    request[10] = invite_id;
    request[11] = response;
    text_to_utf8_n_mp((s32)request + 0x30, message, 0xC8);
    clan[0xB8] = 1;
    menu[0] = 1;
    *(s32 *)(menu + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_66((u8 *)request, (s32)func_0015CF48, 0));
    d = D_172160;
    ok = 1;
    while (clan[0xB8] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(d + 0x2C4) != 0) {
            *(s32 *)(menu + 0x10) = 0x1B;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x1B;
            }
            ok = 0;
            break;
        }
        menu[0x1C] = 1;
        func_0015A050();
        menu[0x1C] = 0;
        if (net_request_check_timeout(menu, 1) == 0) {
            ok = 0;
            break;
        }
    }
    menu[0] = 0;
    clan[0xB8] = 0;
    if (ok != 0) {
        if (*(s32 *)(clan + 0xBC) != 0) {
            *(s32 *)(menu + 0x10) = 0x19;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x19;
            }
            ok = 0;
        }
        if (ok != 0) {
            ok = func_L00_00767A50(clan, 0);
        }
    }
    return ok;
}
