/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012C908 (NTSC-U func_0012C908, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 func_001384E0();
/* libgraph: 2.9-ee-991111, @ee29 -O2 -G0 */
extern long func_001270C0();
extern void func_00127030();

/* Waits for vertical blank and returns the current field when interlaced, or 1 otherwise. */
s32 sce_gs_sync_v(void)
{
    u8 *param;
    param = func_001384E0();
    if (*(s32 *)(param + 8) == 0)
    {
        func_00127030();
        if (*(s16 *)param != 1)
        {
            return 1;
        }
        return (s32)((*(volatile unsigned long *)0x12001000 >> 13) & 1);
    }
    else
    {
        long csr = func_001270C0();
        long field = (csr >> 13) & 1;
        if (*(s16 *)param != 1)
        {
            return 1;
        }
        return (s32)field;
    }
}
