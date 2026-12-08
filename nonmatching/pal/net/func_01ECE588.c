/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * BYTES 6/240 (5 words differ).
 * The first failing comparison uses a different temporary and branch form, shifting the second
 * failure target. Setup must populate every slot below the limit. The PAL lookup forwards an
 * index and record pointer, while the tracked wrapper currently declares void(void).
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01ECE588__pal nonmatching/pal/net/func_01ECE588.c --diff
 */
#include "net_transfer_record.h"

extern Ent *func_01EC9A08(u32);

// Finds the first contiguous run of empty transfer records.
s32 func_01ECE588__pal(u32 count)
{
    u32 i;
    u32 limit = *(u32 *)(D_00167F38 + 0x10C);
    if (count < limit) {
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
    }
    return -1;
}
