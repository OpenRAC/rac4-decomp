#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef void (*Func1)(s32, s32);

extern s32 mp_ladder_category_entry_counts[];
extern u8 *mp_ladder_category_entries[];

// Dispatch to the handler of entry index in table category when it is in range.
void mp_ladder_entry_format_value(u32 category, s32 index, s32 arg2, s32 arg3) {
    u8 *tab;

    if (category < 9) {
        tab = mp_ladder_category_entries[category];
        if (index < mp_ladder_category_entry_counts[category]) {
            (*(Func1 *)(tab + index * 12 + 4))(arg2, arg3);
        }
    }
}
