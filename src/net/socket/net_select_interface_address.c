#include "common.h"
#include "names/net.h"

extern void net_get_active_address(void);
extern void net_get_default_address(void);

/* Forwards to the active-interface lookup when bit 1 of the sixth argument is set, and to the
   default-interface lookup otherwise. */
void net_select_interface_address(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 flags) {
    if (flags & 2) {
        net_get_active_address();
        return;
    }
    net_get_default_address();
}
