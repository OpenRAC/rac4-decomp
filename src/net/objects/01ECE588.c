/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

extern void *func_01EC9A08(u32 index);

extern u8 *net_object_context;

/* Find the first run of arg0 consecutive free entries in the table, or return -1. */
s32 func_01ECE588(s32 arg0) {
    s32 i;
    s32 j;
    s32 found;
    u8 *ent;

    if ((u32)arg0 >= *(u32 *)(net_object_context + 0x10C)) {
        return -1;
    }

    for (i = 0; (u32)i < *(u32 *)(net_object_context + 0x10C) - arg0; i++) {
        ent = (u8 *)func_01EC9A08(i);
        if (ent != 0 && ent[0] == 0) {
            found = 1;
            j = i + 1;
            while (j < i + arg0) {
                if (*(u8 *)func_01EC9A08(j++) != 0) {
                    found = 0;
                    break;
                }
            }
            if (found != 0) {
                return i;
            }
        }
    }

    return -1;
}
