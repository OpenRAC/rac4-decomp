#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern void libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_00146D10(void);
extern void func_0015A050(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 lobby_send_request_5a(u8 *obj, s32 arg1, s32 arg2);
extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern u16 D_002217E0[];
extern u8 *mp_session;
extern u8 D_172160[];
extern u8 func_0015CCC8[];

/* Looks a clan up by name and waits for the reply. Returns the record at clan+0xF4, or NULL on
   failure or when the player has no clan. */
u8 *func_L00_0076BFA0(u8 *clan, s32 clan_name) {
    s32 request[20];
    s32 ok;
    u8 *menu = mp_session;
    u8 *record;
    u8 *d;
    void *name = *(void **)(menu + 0x64);

    if (*(s32 *)clan == -1) {
        return 0;
    }
    *(u16 *)request = D_002217E0[0];
    libc_strcpy((u8 *)request + 0x15, name);
    request[10] = func_00146D10();
    text_to_utf8_n_mp((s32)request + 0x2C, clan_name, 0x20);
    clan[0xF0] = 1;
    menu[0] = 1;
    *(s32 *)(menu + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(lobby_send_request_5a((u8 *)request, (s32)func_0015CCC8, 0));
    d = D_172160;
    ok = 1;
    record = clan + 0xF4;
    while (clan[0xF0] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(d + 0x2C4) != 0) {
            *(s32 *)(menu + 0x10) = 0x26;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x26;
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
    clan[0xF0] = 0;
    if (ok != 0 && *(s32 *)(clan + 0x10C) != 0) {
        *(s32 *)(menu + 0x10) = 0x26;
        if (*(s32 *)(menu + 0x14) == 0) {
            *(s32 *)(menu + 0x14) = 0x26;
        }
        ok = 0;
    }
    return ok != 0 ? record : 0;
}
