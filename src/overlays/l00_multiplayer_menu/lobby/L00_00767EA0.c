#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_00146D10(void);
extern void func_0015A050(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 func_1ED4818(u8 *obj, s32 arg1, s32 arg2);
extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern s32 func_L00_00767A50(void *, s32);
extern s32 net_request_check_timeout(void *, s32);
extern u16 D_002217E0[];
extern void *mp_session;
extern u8 D_172160[];
extern void func_0015CD18(void);

/* Asks the server to create a clan with the given name and waits for the reply, then reloads the
   clan on success. Returns 0 on failure, recording the matching error code. */
s32 func_L00_00767EA0(u8 *clan, s32 clan_name) {
    u8 request[0x50];
    u8 *menu;
    u8 *tab;
    void *a1v;
    s32 ok;
    s32 one;
    s32 v;
    s32 v1;

    menu = mp_session;
    a1v = *(void **)(menu + 0x64);
    *(u16 *)request = D_002217E0[0];
    libc_strcpy(request + 0x15, a1v);
    *(s32 *)(request + 0x28) = func_00146D10();
    text_to_utf8_n_mp((s32)(request + 0x2C), clan_name, 0x20);
    clan[0x60] = 1;
    menu[0] = 1;
    *(s32 *)(menu + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(func_1ED4818(request, (s32)func_0015CD18, 0));
    tab = D_172160;
    ok = 1;
    one = 1;
    while (clan[0x60] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(tab + 0x2C4) != 0) {
            *(s32 *)(menu + 0x10) = 0x15;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x15;
            }
            ok = 0;
            break;
        }
        menu[0x1C] = one;
        func_0015A050();
        menu[0x1C] = 0;
        if (net_request_check_timeout(menu, 1) != 0) {
            continue;
        }
        ok = 0;
        break;
    }
    menu[0] = 0;
    clan[0x60] = 0;
    if (ok != 0) {
        v = *(s32 *)(clan + 0x64);
        if (v == -0x3CA) {
            v1 = 0x18;
        } else if (v == -0x3E0) {
            v1 = 0x24;
        } else if (v != 0) {
            v1 = 0x15;
        } else {
            goto done;
        }
        *(s32 *)(menu + 0x10) = v1;
        if (*(s32 *)(menu + 0x14) == 0) {
            *(s32 *)(menu + 0x14) = v1;
        }
        ok = 0;
done:
        if (ok != 0) {
            ok = func_L00_00767A50(clan, 0);
        }
    }
    return ok;
}
