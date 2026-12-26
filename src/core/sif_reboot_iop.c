/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern char str_rom0_udnl[];
extern char str_too_long_parameter[];
extern void kprintf();
extern void sif_rpc_init(s32);
extern void sceSifExitRpc(void);
extern s32 sif_request_iop_reset(const char *arg, s32 mode);

/* from rac2-decomp's func_0011EED8 */
s32 sif_reboot_iop(char *img) {
    char *prefix = str_rom0_udnl;
    char param[80];
    char *p;
    char *d;

    p = img;
    while (*p) {
        p++;
    }
    if ((u32)(p + 11 - img) > 80) {
        kprintf(str_too_long_parameter, img);
        return 0;
    }
    sif_rpc_init(0);
    sceSifExitRpc();
    d = param;
    while (*prefix) {
        *d++ = *prefix++;
    }
    while (*img) {
        *d++ = *img++;
    }
    *d = 0;
    return sif_request_iop_reset(param, 0);
}
