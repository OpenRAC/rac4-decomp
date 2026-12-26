#include "common.h"
#include "names/levels.h"

extern s32 D_00223568;
extern u8 D_223558;
extern s32 tie_class_find_index_level(s16 a0);

/* Converts up to 16 ids with `tie_class_find_index_level`, stores the ones that are not 0xFF into D_223558
   and the requested count into D_00223568. */
void tie_class_list_set(s16 *ids, s32 count) {
    s32 total;
    s32 remaining;
    u8 code;
    s16 *id;
    u8 *dst;

    id = ids;
    dst = &D_223558;
    if (count > 0x10) count = 0x10;
    total = count;
    D_00223568 = total;
    if (total > 0) {
        remaining = total;
        do {
            code = tie_class_find_index_level(*id++);
            if (code != 0xFF) {
                *dst++ = code;
            }
            remaining--;
        } while (remaining != 0);
    }
}
