#include "common.h"
#include "names/net.h"

extern s32 net_get_active_address(s32, s32, s32, s32, s32);
extern s32 net_get_default_address(s32, s32, s32, s32, s32);

/* Forwards to the active-interface lookup when bit 1 of the sixth argument is set, and to the
   default-interface lookup otherwise. */
s32 net_select_interface_address(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 flags) {
    s32 status;

    if (flags & 2) {
        status = net_get_active_address(a0, a1, a2, a3, a4);
    } else {
        status = net_get_default_address(a0, a1, a2, a3, a4);
    }
    return status;
}
