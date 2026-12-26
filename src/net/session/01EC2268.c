/* cflags: -G0 */
#include "common.h"
#include "names/resident_data.h"

extern s32 net_connection_default_window[];

/* Stores the global word at 0x169510 through the pointer and returns 0. */
s32 func_01EC2268(s32 out) {
    (*(s32 *)((out + 0))) = net_connection_default_window[0];
    return 0;
}
