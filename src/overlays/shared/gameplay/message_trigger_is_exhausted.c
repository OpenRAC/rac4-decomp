#include "common.h"
#include "names/levels.h"

/* Returns 1 when every filled message slot has been used. */
s32 message_trigger_is_exhausted(void *object) {
    s32 i;
    u8 *base = *(u8 **)(object + 0xAC);
    s32 *slots = (s32 *)(base + 0x50);
    u8 *flags = base + 0x8C;
    for (i = 0; i < 4; i++) {
        if (slots[i] != -1 && flags[i] == 0) return 0;
    }
    return 1;
}
