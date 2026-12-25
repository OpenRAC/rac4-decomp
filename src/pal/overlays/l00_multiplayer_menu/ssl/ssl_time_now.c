/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "pal/menu_time_callbacks.h"
#include "names/pal/level_00.h"

/* Reads the current time through the registered clock callback; returns null if none is set. */
/* Read the time through the registered callback. */
TimeValue *func_L00_00520F68__pal(TimeValue *out)
{
    if (ssl_clock_callback != NULL) {
        return ssl_clock_callback(out);
    }
    return NULL;
}
