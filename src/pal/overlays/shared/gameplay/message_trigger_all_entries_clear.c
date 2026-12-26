#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u16 f0;
    u8 _p2[0xA];
} Entry_1F1480;

extern Entry_1F1480 message_records[];

/* Returns 1 when no used message slot has a nonzero entry in the `message_records` table, else 0. */
s32 message_trigger_all_entries_clear(u8 *arg0) {
    s32 *p;
    s32 i;

    p = (s32 *)(*(u8 **)(arg0 + 0xAC) + 0x50);
    for (i = 0; i < 4; i++, p++) {
        if (*p != -1 && message_records[*p].f0 == 0) {
            return 0;
        }
    }
    return 1;
}
