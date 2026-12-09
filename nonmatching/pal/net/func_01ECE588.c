/* cflags: @ee296 -O2 -G0 */
/*
 * Masked match, 240 bytes. All six PAL relocations pass. The lookup wrapper
 * must forward its index and return a record pointer; the tracked wrapper
 * declares void (void).
 * Check: python3 tools/check_func.py --version pal func_01ECE588__pal nonmatching/pal/net/func_01ECE588.c --diff
 */
#include "net_transfer_record.h"

extern Ent *func_01EC9A08(u32);

// Finds the first contiguous run of empty transfer records.
s32 func_01ECE588__pal(u32 count)
{
    u32 i;
    u32 limit = *(u32 *)(D_00167F38 + 0x10C);
    if (count >= limit)
        return -1;
    if (limit != count) {
        i = 0;
        do {
            Ent *entry = func_01EC9A08(i);
            if (entry != NULL && entry->f0 == 0) {
                int free = 1;
                u32 j = i + 1;
                u32 end = i + count;
                while ((s32)j < (s32)end) {
                    if (func_01EC9A08(j++)->f0 != 0) {
                        free = 0;
                        break;
                    }
                }
                if (free) {
                    return i;
                }
            }
            i++;
        } while (i < *(u32 *)(D_00167F38 + 0x10C) - count);
    }
    return -1;
}
