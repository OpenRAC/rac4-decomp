/* cflags: @ee29 -O2 -G0 */
#include "pal/menu_time_callbacks.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Reads the current time through the registered clock callback; returns null if none is set. */
TimeValue *ssl_time_now(TimeValue *out) {
    if (ssl_clock_callback != NULL) {
        return ssl_clock_callback(out);
    }
    return NULL;
}
