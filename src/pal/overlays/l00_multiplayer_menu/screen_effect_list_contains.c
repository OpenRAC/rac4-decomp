/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad[0xB8];
    void *slots[4];
} MenuSlots;

extern MenuSlots screen_effect_state;

s32 screen_effect_list_contains(void *item)
{
    s32 i;

    if (!item)
        return 0;
    for (i = 0; i < 4; i++) {
        if (screen_effect_state.slots[i] == item)
            return 1;
    }
    return 0;
}
