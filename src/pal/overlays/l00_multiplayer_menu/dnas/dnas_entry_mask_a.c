/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"
extern s32 alg_id_not_in_list_pal(u32 offset, void *arg4, void *arg5);
s32 dnas_entry_mask_a(u32 *start, u32 *end, u32 *base, void *arg4, void *arg5) {
    while ((s32)start < (s32)end) {
        if (alg_id_not_in_list_pal((u32)start - (u32)base, arg4, arg5) > 0) {
            *start ^= 0x09F8ED17;
        }
        start++;
    }
    return 0;
}
