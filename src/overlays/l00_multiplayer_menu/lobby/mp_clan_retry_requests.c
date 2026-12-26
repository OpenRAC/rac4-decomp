#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 mp_clan_request_members(u8 *arg0);
extern s32 mp_clan_request_messages(void *);
extern s32 mp_clan_request_sent_invites(void *);
extern s32 func_0076AB38(void *);
extern s32 mp_clan_request_ladder(void *, s32, s32, s32);
extern s32 mp_clan_request_challenges(void *, u8, s32);
extern s32 mp_clan_request_history(void *, u8);

/* Restarts each of the six timed slots whose id is set and whose timer has run out; returns 0 once one was restarted. */
s32 mp_clan_retry_requests(u8 *arg0) {
    s32 r = 1;

    if (arg0[0x3D0] != 0 && arg0[0x3D8] != 0 && (s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)(arg0 + 0x3DC) >= 0x3A99) {
        arg0[0x3D8] = 0;
        r = 0;
        mp_clan_request_members(arg0);
    }
    if (arg0[0x408] != 0 && arg0[0x410] != 0 && (s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)(arg0 + 0x414) >= 0x3A99) {
        arg0[0x410] = 0;
        r = 0;
        mp_clan_request_messages(arg0);
    }
    if (arg0[0x440] != 0 && arg0[0x448] != 0 && (s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)(arg0 + 0x44C) >= 0x3A99) {
        arg0[0x448] = 0;
        r = 0;
        mp_clan_request_sent_invites(arg0);
    }
    if (arg0[0x478] != 0 && arg0[0x480] != 0 && (s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)(arg0 + 0x484) >= 0x3A99) {
        arg0[0x480] = 0;
        r = 0;
        func_0076AB38(arg0);
    }
    if (arg0[0x4B8] != 0 && arg0[0x4C0] != 0 && (s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)(arg0 + 0x4C4) >= 0x3A99) {
        arg0[0x4C0] = 0;
        r = 0;
        mp_clan_request_ladder(arg0, *(s32 *)(arg0 + 0x4B0), *(s32 *)(arg0 + 0x4B4), 1);
    }
    if (arg0[0x4F8] != 0 && arg0[0x500] != 0 && (s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)(arg0 + 0x504) >= 0x3A99) {
        arg0[0x500] = 0;
        r = 0;
        mp_clan_request_challenges(arg0, arg0[0x4F0], *(s32 *)(arg0 + 0x4F4));
    }
    if (arg0[0x531] != 0 && arg0[0x538] != 0 && (s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)(arg0 + 0x53C) >= 0x3A99) {
        arg0[0x538] = 0;
        r = 0;
        mp_clan_request_history(arg0, arg0[0x530]);
    }
    return r;
}
