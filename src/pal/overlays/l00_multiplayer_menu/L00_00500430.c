/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "pal/menu_dispatch.h"

/* Compare record keys by their signed 64-bit difference. */
s32 func_L00_00500430(const void *left, const void *right)
{
    const PalMenuDispatchRecord *a = *(PalMenuDispatchRecord *const *)left;
    const PalMenuDispatchRecord *b = *(PalMenuDispatchRecord *const *)right;
    s64 delta = (s64)((u64)a->f08 - (u64)b->f08);

    if (delta == 0)
        return 0;
    return delta > 0 ? 1 : -1;
}
