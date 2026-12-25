/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

extern s32 D_222C14;

/* Append a record to the table entry for slot zone: bump its counter and write the new record. */
void enemy_zone_targets_add(s32 target, s32 zone, s32 value) {
    u8 *record;
    u8 *entry;

    if (target != 0) {
        record = (u8 *)D_222C14 + zone * 0xE0;
        record[4]++;
        entry = record + (((record[4] & 0xFF) * 8) - 8);
        *(s32 *)entry = target;
        entry[5] = value;
        *(u16 *)(entry + 6) = 0;
    }
}
