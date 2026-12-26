#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_update();
typedef struct {
    u8 pad[0x2C0];
    s32 connection_result;
} Type1;
extern Type1 online_session_state[];
extern s32 current_level;

/* Store 0 or -0xC at `online_session_state`+0x2C0 from `current_level` and return the stored value. */
s32 net_menu_pump_connection(void) {
    if (current_level > 0 && (u32) (current_level - 0x29) >= 0x28U && current_level != 0x1A0A && current_level != 0x25EC) {
        online_session_state[0].connection_result = 0;
    } else {
        online_session_state[0].connection_result = (dme_update() == 0) ? 0 : -0xC;
    }
    return online_session_state[0].connection_result;
}
