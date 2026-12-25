#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x4];
    s32 *f4;
};


/* Puts page `page` into manager slot index (below 8) if the slot is empty; returns 1 when stored. */
s32 func_005011C0(Type1 *manager, u32 index, s32 page) {
    s32 *temp_v0;

    if (index < 8U) {
        temp_v0 = manager->f4 + index;
        if (*temp_v0 == 0) {
            *temp_v0 = page;
            return 1;
        }
    }
    return 0;
}
