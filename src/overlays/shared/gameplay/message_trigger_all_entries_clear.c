#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct { u16 f0; u16 f2; u32 f4; u32 f8; } T;
extern T message_records[];

/* Returns 1 when no used message slot has a nonzero entry in the `message_records` table, else 0. */
s32 message_trigger_all_entries_clear(void *object) {
    s32 i;
    s32 *slots = (s32 *)(*(u8 **)(object + 0xAC) + 0x50);
    for (i = 0; i < 4; i++) {
        if (slots[i] != -1 && message_records[slots[i]].f0 == 0) return 0;
    }
    return 1;
}
