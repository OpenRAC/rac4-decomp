/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012C908 (NTSC-U func_0012C908, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 sce_gs_get_gparam();
/* libgraph: 2.9-ee-991111, @ee29 -O2 -G0 */
extern long wait_vblank_flag();
extern void wait_vblank_start();

/* Waits for vertical blank and returns the current field when interlaced, or 1 otherwise. */
s32 sce_gs_sync_v(void)
{
    u8 *param;
    param = sce_gs_get_gparam();
    if (*(s32 *)(param + 8) == 0)
    {
        wait_vblank_start();
        if (*(s16 *)param != 1)
        {
            return 1;
        }
        return (s32)((*(volatile unsigned long *)0x12001000 >> 13) & 1);
    }
    else
    {
        long csr = wait_vblank_flag();
        long field = (csr >> 13) & 1;
        if (*(s16 *)param != 1)
        {
            return 1;
        }
        return (s32)field;
    }
}
