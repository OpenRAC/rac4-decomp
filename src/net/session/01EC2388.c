/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 libc_memset(s32 *, s32, s32);
s32 func_01EBDCA8(s32);
extern s32 net_id_table[];

/* Passes the table's first word to func_01EBDCA8, clears the whole 0x108-byte table of 16
   entries and returns 0. */
s32 func_01EC2388(void) {
    func_01EBDCA8(net_id_table[0]);
    libc_memset(net_id_table, 0, 0x108);
    return 0;
}
