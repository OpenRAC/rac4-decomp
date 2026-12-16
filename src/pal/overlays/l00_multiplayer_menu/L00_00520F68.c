/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "pal/menu_time_callbacks.h"

/* Read the time through the registered callback. */
TimeValue *func_L00_00520F68__pal(TimeValue *out)
{
    if (D_004A192C != NULL) {
        return D_004A192C(out);
    }
    return NULL;
}
