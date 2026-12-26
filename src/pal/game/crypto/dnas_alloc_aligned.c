/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u32 dnas_page_size;
extern s32 _sce_dnas_malloc(s32);

/* Returns 0 if size exceeds the limit, or if the lowest set bit of size from 2 up to the limit is not its only bit; otherwise passes max(size, min) to `_sce_dnas_malloc`. */
s32 dnas_alloc_aligned(u32 size, u32 min)
{
    u32 bit;

    if (size > dnas_page_size) {
        return 0;
    }
    for (bit = 2; bit < dnas_page_size; bit <<= 1) {
        if (size & bit) {
            if (size & ~bit) {
                return 0;
            }
            break;
        }
    }
    return _sce_dnas_malloc(min < size ? size : min);
}
