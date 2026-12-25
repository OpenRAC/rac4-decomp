#include "common.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"
extern s32 online_session_state[];

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x13A0];
    s32 down_time;
};

s32 ez_net_ctl_down_interface();
s32 mp_milliseconds();

/* Records the current time in milliseconds at offset 0x13A0 of the network setup screen, takes
   the network interface down and sets the net state to 2. Returns 0. */
s32 func_L00_00733B68(Type1 *menu) {
    menu->down_time = mp_milliseconds();
    ez_net_ctl_down_interface();
    online_session_state[0] = 2;
    return 0;
}
