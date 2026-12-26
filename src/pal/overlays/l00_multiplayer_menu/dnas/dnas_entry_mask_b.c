/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"
extern s32 alg_id_not_in_list_pal(u32 offset, void *arg4, void *arg5);
/* XORs each word from p up to end with 0xA95128C3, except the offsets on the skip list. Returns
   0. */
s32 dnas_entry_mask_b(u32 *start, u32 *end, u32 *block_base, void *arg4, void *arg5) {
    while ((s32)start < (s32)end) {
        if (alg_id_not_in_list_pal((u32)start - (u32)block_base, arg4, arg5) > 0) {
            *start ^= 0xA95128C3;
        }
        start++;
    }
    return 0;
}
