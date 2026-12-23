#include "common.h"

typedef struct {
    u8 pad0[0xB8];
    s32 list[4];
} Table;

extern Table D_003348E0;

/* Says whether the value, which 0 never is, stands in the table's list of four. */
s32 func_L00_0067F508(s32 value) {
    s32 i;

    if (value == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (D_003348E0.list[i] == value) {
            return 1;
        }
    }
    return 0;
}
