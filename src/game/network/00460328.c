#include "common.h"
#include "names/net.h"
extern u8 D_001723C4_[];
extern s32 ez_net_ctl_get_status(void *, void *, s32);
extern void ez_net_ctl_down_interface(void);
extern void net_control_shutdown(s32);
extern void func_0015A050(void);
extern void func_00127A08(s32);
/* When networking is enabled, brings the interface down, waits up to 5001 polls for state 5 or
   0, then shuts network control down. Returns 1. */
s32 func_00460328(void)
{
    u8 info[0x40];
    u8 status[0x40];
    s32 tries = 0x1388;
    if (D_001723C4_[0]) {
        ez_net_ctl_get_status(status, info, 0x40);
        if (*(s32 *)(status + 0x30) != 5 && *(s32 *)(status + 0x30) != 0) {
            ez_net_ctl_down_interface();
        }
        do {
            func_0015A050();
            ez_net_ctl_get_status(status, info, 0x40);
            func_00127A08(0x1F4);
        } while (*(s32 *)(status + 0x30) != 5 && *(s32 *)(status + 0x30) != 0 && --tries != -1);
        net_control_shutdown(0);
    }
    return 1;
}
