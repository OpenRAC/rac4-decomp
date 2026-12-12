#include "common.h"

typedef struct {
    u8 pad[4];
    s16 id;
    u8 tail[10];
} Entry;

typedef struct {
    u8 pad[0x18];
    s32 count;
} Table;

extern Table D_0023F380;
extern Entry *D_00221484;

s32 func_0045EB78(s32 id)
{
    s32 result = -1;
    s32 i;

    for (i = 0; i < D_0023F380.count; i++) {
        if (D_00221484[i].id == id) {
            result = i;
            break;
        }
    }
    return result;
}
