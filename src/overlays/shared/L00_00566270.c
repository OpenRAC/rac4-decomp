#include "common.h"
#include "names/levels.h"

s32 net_socket_abort_mp();

/* Calls `net_socket_abort_mp` with the argument and 0 and returns its result. */
s32 func_L00_00566270(s32 value) {
    return net_socket_abort_mp(value, 0);
}
