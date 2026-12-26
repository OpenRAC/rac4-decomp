/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012C570 (NTSC-U func_0012C570, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern void *sce_gs_get_gparam(void);

/* Returns the page address just past the frame buffers for the given pixel format and size,
   where the Z buffer can start; doubled unless the GS parameter block says a single buffer is
   needed. */
s16 sceGszbufaddr(s16 psm, s16 width, s16 height)
{
    u64 *param;
    s32 pages_wide;
    s32 pages_high;

    param = sce_gs_get_gparam();
    pages_wide = (width + 63) / 64;
    if (psm & 2) {
        pages_high = (height + 63) / 64;
    } else {
        pages_high = (height + 31) / 32;
    }
    if ((*param & 0x0000FFFF0000FFFFULL) == 1) {
        return pages_wide * pages_high;
    }
    return pages_wide * pages_high * 2;
}
