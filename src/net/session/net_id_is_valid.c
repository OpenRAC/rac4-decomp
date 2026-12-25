/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"

/* Returns 1 when the id `id` is at most 0xFFFE, else 0. */
s32 net_id_is_valid(u32 id) {
    if (id > 0xFFFE) {
        return 0;
    }
    return 1;
}
