#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern s32 mp_session;
extern u16 D_002217E0[];
extern u8 D_172160[];
extern void libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void func_0015CD40(void);
extern s32 lobby_send_request_56(u8 *obj, s32 arg1, s32 arg2);
extern int func_L00_00767A50(void *, int);
extern s32 net_request_check_timeout(void *, s32);

/* Asks the server to disband the clan and waits for the reply. After success it reloads the clan
   up to nine times while a clan id remains, and returns 1 only when the id ends up as -1. */
s32 func_L00_00768068(u8 *clan) {
    u8 request[0x30];
    s32 ok;
    s32 tries_left;
    s32 t;
    u8 *menu;
    u8 *s3;
    void *p;

    menu = (u8 *)mp_session;
    p = *(void **)(menu + 0x64);
    *(u16 *)request = D_002217E0[0];
    libc_strcpy(request + 0x15, p);
    *(s32 *)(request + 0x28) = *(s32 *)clan;
    clan[0x68] = 1;
    menu[0] = 1;
    *(s32 *)(menu + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(lobby_send_request_56(request, (s32)func_0015CD40, 0));
    s3 = D_172160;
    ok = 1;
    while (clan[0x68] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(s3 + 0x2C4) != 0) {
            *(s32 *)(menu + 0x10) = 0x16;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x16;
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
    clan[0x68] = 0;
    if (ok != 0) {
        t = *(s32 *)(clan + 0x6C);
        if (t == -0x3DE) {
            *(s32 *)(menu + 0x10) = 0x23;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x23;
            }
            ok = 0;
        } else if (t != 0) {
            *(s32 *)(menu + 0x10) = 0x16;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x16;
            }
            ok = 0;
        }
        if (ok != 0) {
            tries_left = 9;
            if (*(s32 *)clan != -1) {
                for (;;) {
                    ok = func_L00_00767A50(clan, 0);
                    if (ok == 0) {
                        break;
                    }
                    tries_left -= 1;
                    if (*(s32 *)clan == -1) {
                        break;
                    }
                    if (tries_left == -1) {
                        break;
                    }
                }
            }
            ok = (~*(s32 *)clan != 0) ? 0 : ok;
        }
    }
    return ok;
}
