/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 D_0021DF80;
extern char D_0021DF88[];
extern char D_001A4CD0[];
extern s32 func_00126BE0(void);
extern s32 func_00126B10(s32);
extern void ez_net_ctl_down_interface(void);
extern void sce_gs_sync_v(s32);
extern void func_00159D00(void);
extern s32 func_0012BF10(char *, s32, s32, s32, s32, s32);
extern s32 libc_printf(const char *, ...);
extern s32 func_00138100(s32 *);

/* net_power_off_thread: Wait for a power request and suspend the main thread. Bring down the
 * network, wait 30 vertical blanks and retry adaptor shutdown. Wait for power off indefinitely. */
void func_00159DE0(void)
{
    s32 status;
    s32 frames;
    char *message;

    func_00126BE0();
    func_00126B10(D_0021DF80);
    ez_net_ctl_down_interface();
    for (frames = 30; frames > 0; frames--) {
        sce_gs_sync_v(0);
    }
    func_00159D00();
    for (;;) {
        message = D_001A4CD0;
        /* The DEV9 power-off request can fail while the adaptor is busy. */
        if (func_0012BF10(D_0021DF88, 0x4402, 0, 0, 0, 0) < 0) {
            continue;
        }
        libc_printf(message);
        while (!func_00138100(&status) || status != 0) {
        }
        break;
    }
    /* The shutdown thread stops here and never returns. */
    for (;;) {
    }
}
