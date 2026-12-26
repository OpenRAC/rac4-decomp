#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern void libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_78(u8 *obj, s32 arg1, s32 arg2);
extern void net_forward_clan_request_history_reply();
extern u16 mp_clan_request_header[];
extern u8 *mp_session;

/* Requests the clan challenge history when that list is enabled. Returns 0 if the request could
   not be sent. */
s32 mp_clan_request_history(u8 *clan, s32 kind) {
    u8 request[0x38];
    void *name;
    s32 ok;
    s32 clan_id;
    s32 capacity;
    s32 kind_byte;

    ok = 1;
    if (clan[0x531] != 0) {
        name = *(void **)(mp_session + 0x64);
        clan[0x530] = kind;
        *(u16 *)request = mp_clan_request_header[0];
        libc_strcpy(request + 0x15, name);
        clan_id = *(s32 *)clan;
        capacity = *(s32 *)(clan + 0x544);
        clan[0x538] = 1;
        kind_byte = clan[0x530];
        *(s32 *)(request + 0x28) = clan_id;
        *(s32 *)(request + 0x2C) = kind_byte;
        *(s32 *)(request + 0x30) = 1;
        *(s32 *)(request + 0x34) = capacity;
        *(s32 *)(clan + 0x53C) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result(net_send_request_1_78(request, (s32)net_forward_clan_request_history_reply, 0));
        if (net_get_last_result() != 0) {
            ok = 0;
        }
    }
    return ok;
}
