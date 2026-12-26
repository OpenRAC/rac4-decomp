#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern s32 libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_8c(u8 *obj, s32 arg1, s32 arg2);
extern void net_forward_cities_request_reply(void);
extern u16 D_00221848[];
extern u8 *mp_session;

/* Returns the queued cities to the pool, sends a city list request and marks it pending. Returns
   0 and records error 0x44 if the send fails. */
s32 mp_cities_request(u8 *cities) {
    u8 request[0x30];
    u8 *lobby;
    u8 *queue;
    u8 *l2;
    u8 *pool;
    void *name;
    s32 ok;
    s32 i;
    s32 v;
    s32 t;

    lobby = mp_session;
    name = *(void **)(lobby + 0x64);
    *(u16 *)&request[0] = D_00221848[0];
    libc_strcpy(&request[0x15], name);
    cities[0] = 1;
    t = func_0012FEB0(timer_get_ticks(), 0x24000);
    cities[0xD] = 0;
    *(s32 *)(cities + 4) = t;
    queue = cities + 0x14;
    i = 0;
    if (*(s32 *)(queue + 4) > 0) {
        do {
            l2 = cities + 0x14;
            pool = *(u8 **)(cities + 0x20);
            v = ((s32 *)*(u8 **)(l2 + 8))[i];
            i += 1;
            *(s32 *)((u8 *)v + *(s32 *)(pool + 0xC)) = *(s32 *)(pool + 0x1C);
            *(s32 *)(pool + 0x1C) = v;
            *(s32 *)(pool + 0x18) += 1;
        } while (i < *(s32 *)(l2 + 4));
    }
    *(s32 *)(cities + 0x18) = 0;
    ok = 1;
    net_set_last_result(net_send_request_1_8c(request, (s32)net_forward_cities_request_reply, 0));
    if (net_get_last_result() != 0) {
        *(s32 *)(lobby + 0x10) = 0x44;
        if (*(s32 *)(lobby + 0x14) == 0) {
            *(s32 *)(lobby + 0x14) = 0x44;
        }
        ok = 0;
    }
    return ok;
}
