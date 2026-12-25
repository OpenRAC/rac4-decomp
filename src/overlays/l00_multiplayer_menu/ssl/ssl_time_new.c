/* cflags: @ee29 */
#include "pal/menu_time_callbacks.h"
#include "names/levels.h"
s32 crypto_malloc(s32);                     /* extern */
s32 crypto_free(s32);                     /* extern */

/* Allocates a time value and fills it with the current time. Returns null on failure. */
s32 ssl_time_new(void) {
    s32 time;
    s32 status;
    s32 result;

    time = crypto_malloc(0xC);
    result = 0;
    if (time != 0) {
        status = (s32)ssl_time_now((TimeValue *)time);
        result = status;
        if (status == 0) {
            crypto_free(time);
            result = status;
        }
    }
    return result;
}
