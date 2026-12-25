/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Turn a run of bit numbers into a mask. */
u32 net_ids_to_mask(s32 arg0, u16 *ids, u16 id_count) {
    u32 mask = 0;
    u32 count = id_count;

    while (count != 0) {
        count--;
        mask |= 1 << *ids++;
    }
    return mask;
}
