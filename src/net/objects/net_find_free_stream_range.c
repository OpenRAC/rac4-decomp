/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *net_stream_record_get(u32 index);

extern u8 *net_object_context;

/* Find the first run of arg0 consecutive free entries in the table, or return -1. */
s32 net_find_free_stream_range(s32 arg0) {
    s32 i;
    s32 j;
    s32 found;
    u8 *ent;

    if ((u32)arg0 >= *(u32 *)(net_object_context + 0x10C)) {
        return -1;
    }

    for (i = 0; (u32)i < *(u32 *)(net_object_context + 0x10C) - arg0; i++) {
        ent = (u8 *)net_stream_record_get(i);
        if (ent != 0 && ent[0] == 0) {
            found = 1;
            j = i + 1;
            while (j < i + arg0) {
                if (*(u8 *)net_stream_record_get(j++) != 0) {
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
