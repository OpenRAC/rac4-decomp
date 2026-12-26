#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void net_control_shutdown(s32);
extern void net_config_shutdown(void);
extern void graphics_wait_paths_idle(s32, s32);
extern void sceGsSyncVCallback(s32);
extern void disable_intc_safe(s32);
extern void pad_port_close(s32, s32);
extern void mtap_port_close(s32);
extern void pad_end(void);
extern void mtap_clear_buffer(void);
extern void mc_sync(s32, s32, s32);
extern void mc_exit(void);

/* Shuts the hardware drivers down, stops the eight ports and blanks the display. */
void system_shutdown_drivers(void)
{
    s32 i;

    net_control_shutdown(0);
    net_config_shutdown();
    graphics_wait_paths_idle(0, 0);
    sceGsSyncVCallback(0);
    disable_intc_safe(2);
    for (i = 0; i < 8; i++) {
        pad_port_close(i >= 4, i % 4);
    }
    mtap_port_close(0);
    mtap_port_close(1);
    pad_end();
    mtap_clear_buffer();
    mc_sync(0, 0, 0);
    mc_exit();
    *(volatile s64 *)0x12000000 = 4;
    *(volatile s64 *)0x120000E0 = 0;
}
