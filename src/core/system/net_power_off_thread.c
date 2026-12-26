/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_power_off_main_thread_id;
extern char str_dev9x[];
extern char str_power_off_request_has_come[];
extern s32 wait_sema(void);
extern s32 suspend_thread(s32);
extern void ez_net_ctl_down_interface(void);
extern void sce_gs_sync_v(s32);
extern void system_shutdown_drivers(void);
extern s32 fs_devctl(char *, s32, s32, s32, s32, s32);
extern s32 libc_printf(const char *, ...);
extern s32 cd_power_off(s32 *);

/* net_power_off_thread: Wait for a power request and suspend the main thread. Bring down the
 * network, wait 30 vertical blanks and retry adaptor shutdown. Wait for power off indefinitely. */
void net_power_off_thread(void)
{
    s32 status;
    s32 frames;
    char *message;

    wait_sema();
    suspend_thread(net_power_off_main_thread_id);
    ez_net_ctl_down_interface();
    for (frames = 30; frames > 0; frames--) {
        sce_gs_sync_v(0);
    }
    system_shutdown_drivers();
    for (;;) {
        message = str_power_off_request_has_come;
        /* The DEV9 power-off request can fail while the adaptor is busy. */
        if (fs_devctl(str_dev9x, 0x4402, 0, 0, 0, 0) < 0) {
            continue;
        }
        libc_printf(message);
        while (!cd_power_off(&status) || status != 0) {
        }
        break;
    }
    /* The shutdown thread stops here and never returns. */
    for (;;) {
    }
}
