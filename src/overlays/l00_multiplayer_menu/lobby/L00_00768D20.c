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
extern s32 net_send_request_1_76(u8 *obj, s32 arg1, s32 arg2);
extern s32 func_L00_0076B4E8(void *, u8, s32);
extern s32 net_request_check_timeout(void *, s32);
extern void func_0015D038(void);
extern void *mp_session;
extern u16 D_002217E0[];
extern u8 D_172160[];

/* Withdraws a clan challenge, waits for the reply and requests the challenge list again. Returns
   0 on failure. */
s32 func_L00_00768D20(u8 *clan, s32 challenge_id) {
    u8 request[0x30];
    void *menu;
    void *temp_a1;
    u16 temp_u16;
    u8 *temp_s0;
    s32 ok;
    s32 temp_v1;
    s32 var_v1;

    menu = mp_session;
    temp_u16 = D_002217E0[0];
    temp_a1 = *(void **)((u8 *)menu + 0x64);
    *(u16 *)request = temp_u16;
    libc_strcpy(request + 0x15, temp_a1);
    *(s32 *)(request + 0x28) = challenge_id;
    clan[0xA0] = 1;
    *(u8 *)menu = 1;
    *(s32 *)((u8 *)menu + 0x8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_76(request, (s32)&func_0015D038, 0));
    ok = 1;
    temp_s0 = D_172160;
    while (clan[0xA0] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(temp_s0 + 0x2C4) != 0) {
            *(s32 *)((u8 *)menu + 0x10) = 0x22;
            if (*(s32 *)((u8 *)menu + 0x14) == 0) {
                *(s32 *)((u8 *)menu + 0x14) = 0x22;
            }
            ok = 0;
            break;
        }
        *(u8 *)((u8 *)menu + 0x1C) = 1;
        func_0015A050();
        *(u8 *)((u8 *)menu + 0x1C) = 0;
        if (net_request_check_timeout(menu, 1) == 0) {
            ok = 0;
            break;
        }
    }
    *(u8 *)menu = 0;
    clan[0xA0] = 0;
    if (ok != 0) {
        temp_v1 = *(s32 *)(clan + 0xA4);
        if (temp_v1 == -0x3DE) {
            var_v1 = 0x23;
        } else {
            if (temp_v1 == 0) {
                goto block_64;
            }
            var_v1 = 0x22;
        }
        *(s32 *)((u8 *)menu + 0x10) = var_v1;
        if (*(s32 *)((u8 *)menu + 0x14) == 0) {
            *(s32 *)((u8 *)menu + 0x14) = var_v1;
        }
        ok = 0;
    }
block_64:
    if (ok != 0 && clan[0x4F8] != 0 && clan[0x500] == 0) {
        ok = func_L00_0076B4E8(clan, clan[0x4F0], *(s32 *)(clan + 0x4F4));
    }
    return ok;
}
