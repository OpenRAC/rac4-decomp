#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern u8 online_session_state_short[];

// When arg0's 0x18 field is clear, stores its 0x1C field and a scaled timestamp into `online_session_state_short`.
void mp_server_time_reply(u8 *arg0) {
    u8 *g;

    if (*(s32 *)(arg0 + 0x18) == 0) {
        g = online_session_state_short;
        *(s32 *)(g + 0x130) = *(s32 *)(arg0 + 0x1C);
        *(u64 *)(g + 0x138) = func_0012FEB0(timer_get_ticks(), 0x24000);
    }
}
