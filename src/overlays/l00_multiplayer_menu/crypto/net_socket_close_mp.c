/* cflags: -fno-opt-stack -fno-schedule-insns */
#include "common.h"
#include "names/levels.h"

extern s32 net_socket_shutdown_mp(s32 arg0, s32 arg1);
extern s32 net_setsockopt_mp(s32 arg0, s32 arg1, s32 arg2, s32 *arg3, s32 arg4);

// Sets option 0x1009 at level 0xFFFF to 1 on arg0, then calls `net_socket_shutdown_mp`(arg0, 2).
void net_socket_close_mp(s32 arg0) {
    s32 value[4];
    value[0] = 1;
    net_setsockopt_mp(arg0, 0xFFFF, 0x1009, value, 4);
    net_socket_shutdown_mp(arg0, 2);
}
