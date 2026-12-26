/* cflags: -G16 */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 flagged_tie_class_count_l00;
extern s32 flagged_tie_restore_pending_l00;
extern u8 flagged_tie_class_ids_l00[16];
extern u8 *D_L00_0032C400[];

void flagged_tie_classes_set_bit(void) {
    int i;
    u8 *ptr = flagged_tie_class_ids_l00;
    flagged_tie_restore_pending_l00 = 1;

    for (i = 0; i < flagged_tie_class_count_l00; i++, ptr++) {
        *(u16 *)(D_L00_0032C400[*ptr] + 0x3C) |= 1;
    }
}
