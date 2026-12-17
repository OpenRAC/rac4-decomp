/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct Type1 Type1;

typedef struct {
    u8 pad[0xB8];
    Type1 *slots[4];
} MenuSlots;

extern MenuSlots D_00327A60;

s32 func_004EE7E0(Type1 *item)
{
    s32 i;

    if (!item)
        return 0;
    for (i = 0; i < 4; i++) {
        if (D_00327A60.slots[i] == item)
            return 1;
    }
    return 0;
}
