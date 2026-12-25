/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 net_last_result;

/* Returns the result of the last network request; 0 means success. */
s32 net_get_last_result(void) {
    return net_last_result;
}
