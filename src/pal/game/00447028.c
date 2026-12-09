#include "common.h"

typedef struct Type1 {
    u8 pad00[0x22];
    s16 f22;
    s16 f24;
} Type1;

typedef struct Type2 {
    s32 f00;
    s32 f04;
    s32 f08;
    u8 pad0C[0x40];
} Type2;

typedef struct Type3 {
    Type2 entries[64];
    s32 count;
} Type3;

extern Type1 D_00235A40;
extern Type3 D_00235DD8;

/* Reports whether the current entry of D_00235DD8 can take the position D_00235A40.f24 + offset. */
s32 func_00447028(s32 offset, s32 *index, s32 *value) {
    *index = D_00235A40.f22;
    *value = D_00235A40.f24 + offset;
    if (*index >= 0 && *index < D_00235DD8.count) {
        return D_00235DD8.entries[*index].f04 + *value <= D_00235DD8.entries[*index].f08;
    }
    return 0;
}
