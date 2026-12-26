/* cflags: -O2 -G8 -fno-opt-stack -Wuninitialized -Wall */
#include "common.h"
#include "names/pal/levels.h"

s32 net_setsockopt_mp(s32, s32, s32, s32 *, s32);
s32 net_socket_shutdown_mp(s32, s32);

s32 net_socket_close_mp(s32 arg0) {
    s32 value = 1;

    net_setsockopt_mp(arg0, 65535, 4105, &value, 4);
    return net_socket_shutdown_mp(arg0, 2);
}
