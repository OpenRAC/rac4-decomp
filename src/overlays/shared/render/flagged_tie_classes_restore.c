#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 flagged_tie_class_ids;
extern s32 flagged_tie_class_count;
extern s32 flagged_tie_restore_pending;
extern void *tie_classes[];

// If a clear is pending, drop bit 0 of the flags of every listed object.
void flagged_tie_classes_restore(void) {
    s32 i;
    u8 *p;

    if (flagged_tie_restore_pending != 0) {
        p = &flagged_tie_class_ids;
        flagged_tie_restore_pending = 0;
        for (i = 0; i < flagged_tie_class_count; i++) {
            *(s16 *)((u8 *)tie_classes[*p] + 0x3C) &= ~1;
            p++;
        }
    }
}
