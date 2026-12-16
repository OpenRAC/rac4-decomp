/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad[0xB8];
    void *slots[4];
} MenuSlots;

extern MenuSlots D_L00_003348E0;

s32 func_L00_00682C88(void *item)
{
    s32 i;

    if (!item)
        return 0;
    for (i = 0; i < 4; i++) {
        if (D_L00_003348E0.slots[i] == item)
            return 1;
    }
    return 0;
}
