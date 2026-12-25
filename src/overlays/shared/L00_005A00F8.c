#include "common.h"
#include "names/resident_data.h"

extern s32 *hero_count_ptr;
extern s32 func_L00_005A0158(s32);

// Return 1 if the check succeeds for any entry, else 0.
s32 func_L00_005A00F8(void) {
    s32 i;
    for (i = 0; i < *hero_count_ptr; i++) {
        if (func_L00_005A0158(i) != 0) return 1;
    }
    return 0;
}
