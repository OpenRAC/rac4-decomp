/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "pal/menu_dispatch.h"
#include "names/pal/levels.h"

/* Compare record keys by their signed 64-bit difference. */
s32 ssl_cipher_ptr_compare(const void *left, const void *right)
{
    const PalMenuDispatchRecord *a = *(PalMenuDispatchRecord *const *)left;
    const PalMenuDispatchRecord *b = *(PalMenuDispatchRecord *const *)right;
    s64 delta = (s64)((u64)a->f08 - (u64)b->f08);

    if (delta == 0)
        return 0;
    return delta > 0 ? 1 : -1;
}
