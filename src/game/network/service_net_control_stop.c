#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/net.h"
#include "names/resident_data.h"
extern u8 network_enabled_view[];
extern s32 ez_net_ctl_get_status(void *, void *, s32);
extern void ez_net_ctl_down_interface(void);
extern void net_control_shutdown(s32);
extern void net_run_wait_update_callback(void);
extern void kernel_delay_thread(s32);
/* When networking is enabled, brings the interface down, waits up to 5001 polls for state 5 or
   0, then shuts network control down. Returns 1. */
s32 service_net_control_stop(void)
{
    u8 info[0x40];
    u8 status[0x40];
    s32 tries = 0x1388;
    if (network_enabled_view[0]) {
        ez_net_ctl_get_status(status, info, 0x40);
        if (*(s32 *)(status + 0x30) != 5 && *(s32 *)(status + 0x30) != 0) {
            ez_net_ctl_down_interface();
        }
        do {
            net_run_wait_update_callback();
            ez_net_ctl_get_status(status, info, 0x40);
            kernel_delay_thread(0x1F4);
        } while (*(s32 *)(status + 0x30) != 5 && *(s32 *)(status + 0x30) != 0 && --tries != -1);
        net_control_shutdown(0);
    }
    return 1;
}
