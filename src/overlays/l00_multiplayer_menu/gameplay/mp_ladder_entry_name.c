#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005C9F50(s32);
extern s32 mp_ladder_category_entry_counts[];
extern u8 *mp_ladder_category_entries[];

// Returns field 8 of entry arg1 (12-byte entries) of table arg0, passed to a callee; 0 if out of range.
s32 mp_ladder_entry_name(u32 arg0, s32 arg1) {
    s32 idx = arg1;
    u8 *tab;

    if (arg0 < 9) {
        tab = mp_ladder_category_entries[arg0];
        if (idx < mp_ladder_category_entry_counts[arg0]) {
            return func_L00_005C9F50(*(s32 *)(tab + idx * 12 + 8));
        }
    }
    return 0;
}
