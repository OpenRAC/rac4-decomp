/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s64 ssl_read_clock(void);

/* Reads the clock into a time value. Returns 0 or an error code. */
s32 crypto_time_now(u8 *time) {
    s32 result = 0;
    if (time == 0) {
        result = 0x2721;
    } else {
        s64 seconds = ssl_read_clock();
        if (seconds == -1) {
            result = 0x2723;
        } else {
            *(s32 *)(time + 0x10) = 0;
            *(s32 *)(time + 0xC) = (s32)seconds;
            *(s32 *)(time + 8) = 0;
        }
    }
    return result;
}
