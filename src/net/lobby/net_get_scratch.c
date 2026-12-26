/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"
extern s32 D_0016A048[];
extern s32 net_scratch_block[];
extern s32 (*net_schema_ops)(s32, void *, s32);

/* Allocates the 44-byte block on first use and returns it. */
s32 net_get_scratch(void) {
    s32 block = net_scratch_block[0];
    if (block == 0) {
        block = net_schema_ops(0, D_0016A048, 0x2C);
        net_scratch_block[0] = block;
    }
    return block;
}
