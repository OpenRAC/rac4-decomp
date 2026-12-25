/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 net_last_result;

/* Stores the result of the last network request. */
void net_set_last_result(s32 result) {
    net_last_result = result;
}
