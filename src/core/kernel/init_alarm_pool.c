/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u32 alarm_pool[];
extern void *alarm_free_list_short;

/* Point every 0x10-byte slot at the next one, then clear the last. */
s32 init_alarm_pool(void) {
    u8 *base = (u8 *)alarm_pool;
    s32 i;
    s32 *entry;
    u8 *next;

    alarm_free_list_short = base;
    entry = (s32 *)(base + 0x3F0);
    next = base + 0x400;
    for (i = 0x3F; i >= 0; i--) {
        *entry = (s32)next;
        entry = (s32 *)((u8 *)entry - 0x10);
        next -= 0x10;
    }
    alarm_pool[0xFC] = 0;
    return 0;
}
