/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

s32 ez_net_ctl_down_interface();                            /* extern */
s32 mp_milliseconds();                            /* extern */
#include "pal/profile_001721E0.h"

/* Records the current time in milliseconds at offset 0x13A0 of the network setup screen, takes
   the network interface down and sets the net state to 2. Returns 0. */
s32 mp_net_timer_start(void *menu) {
    *(s32 *)((u8 *)menu + 0x13A0) = mp_milliseconds();
    ez_net_ctl_down_interface();
    online_session_state_pal.f0 = 2;
    return 0;
}