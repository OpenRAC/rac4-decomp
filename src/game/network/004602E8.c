#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct NetworkState {
    s32 mode;
    u8 unknown4[0x260];
    u8 enabled;
} NetworkState;

extern NetworkState online_session_state;
extern s32 net_control_init(void);

/* Sets the network state's mode to 2 and, when networking is enabled, initializes network
   control. Returns 1. */
s32 func_004602E8(void)
{
    online_session_state.mode = 2;
    if (online_session_state.enabled) {
        net_control_init();
    }
    return 1;
}
