/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 libc_memset(s32 *, s32, s32);
s32 net_endpoint_destroy(s32);
extern s32 net_id_table[];

/* Passes the table's first word to `net_endpoint_destroy`, clears the whole 0x108-byte table of 16
   entries and returns 0. */
s32 net_id_table_reset(void) {
    net_endpoint_destroy(net_id_table[0]);
    libc_memset(net_id_table, 0, 0x108);
    return 0;
}
