#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 online_session_state_short[];

/* Returns the stored server time at +0x130 of the net state advanced by the milliseconds,
   converted to seconds, elapsed since it was saved. */
s32 net_server_time(s32 player) {
    u8 *net;
    u64 now;
    u64 elapsed;

    now = timer_get_ticks();
    net = (u8 *)online_session_state_short;
    elapsed = func_0012FEB0(now, 0x24000);
    elapsed = func_0012FEB0(elapsed - *(u64 *)(net + 0x138), 0x3E8);
    return *(s32 *)(net + 0x130) + (s32)elapsed;
}
