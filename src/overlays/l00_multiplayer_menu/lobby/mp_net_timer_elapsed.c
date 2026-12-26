#include "common.h"
#include "names/levels.h"

extern s32 mp_milliseconds();

typedef struct {
    u8 pad[0x13A0];
    s32 down_time;
} NetSetupScreen;

// Calls `mp_milliseconds`, subtracts the s32 field at offset 0x13A0 of the argument,
// and returns 0xBB8 instead when that field is negative.
s32 mp_net_timer_elapsed(NetSetupScreen *arg0) {
    s32 val;
    s32 res;

    res = mp_milliseconds();
    val = arg0->down_time;
    return (val < 0) ? 0xBB8 : (res - val);
}
