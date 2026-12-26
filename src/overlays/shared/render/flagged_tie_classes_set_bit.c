/* cflags: -G16 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 flagged_tie_class_count_l00;
extern s32 flagged_tie_restore_pending_l00;
extern u8 flagged_tie_class_ids_l00[16];
extern u8 *tie_classes_l00[];

/* Sets `flagged_tie_restore_pending` and sets bit 0 of the halfword at +0x3C of every tie class listed in
   `flagged_tie_class_ids`. */
void flagged_tie_classes_set_bit(void) {
    int i;
    u8 *ptr = flagged_tie_class_ids_l00;
    flagged_tie_restore_pending_l00 = 1;

    for (i = 0; i < flagged_tie_class_count_l00; i++, ptr++) {
        *(u16 *)(tie_classes_l00[*ptr] + 0x3C) |= 1;
    }
}
