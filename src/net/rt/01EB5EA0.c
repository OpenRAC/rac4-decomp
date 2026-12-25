/* cflags: @ee296 -O2 -G0 */
/* NTSC-U counterpart of src/pal/net/rt/01EB5EA0.c. */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 rt_interface_id;
extern char rt_network_rpc_client[];
extern char rt_network_rpc_packet[];
extern void *libc_memset(void *, s32, s32);
extern s32 func_01E9BF20(void *, void *, void *, s32);
extern s32 func_01EB4D80(u8 *);

/* Asks for up to three local addresses and stores them in the first word of each 8-byte entry of
   out_entries, at most max_entries entries, with the count in *out_count. Returns 0 or an error code. */
s32 func_01EB5EA0(s32 *out_entries, s32 max_entries, s32 *out_count) {
    u8 records[0x30];
    s32 found;
    s32 i;

    if (rt_interface_id < 0) {
        return 0xC350;
    }
    if (out_entries == 0) {
        return 2;
    }
    if (out_count == 0) {
        return 2;
    }
    libc_memset(records, 0, 0x30);
    libc_memset(out_entries, 0, max_entries * 8);
    *out_count = 0;
    found = func_01E9BF20(rt_network_rpc_client, rt_network_rpc_packet, records, 3);
    if (found < 0) {
        return 0xC350;
    }
    i = 0;
    if (max_entries > 0) {
        if (found > 0) {
            do {
                out_entries[i * 2] = func_01EB4D80(records + i * 16);
                i++;
                (*out_count)++;
            } while (i < max_entries && i < found);
        } else {
            return 0;
        }
    }
    return 0;
}
