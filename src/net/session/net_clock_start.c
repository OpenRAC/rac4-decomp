/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_clock_read(s32);
extern void net_clock_state_init(void);

extern u8 net_clock_started[];
extern s32 net_clock_origin[];

/* Records the clock origin on the first call. Returns 0 on success, and 0x640 if the clock was
   already started. */
s32 net_clock_start(void)
{
    s32 already_started = 0x640;
    s32 error;

    if (net_clock_started[0] == 1) {
        return already_started;
    }
    net_clock_state_init();
    error = net_clock_read((s32)&net_clock_origin);
    if (error == 0) {
        net_clock_started[0] = 1;
    }
    return error;
}
