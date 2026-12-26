#include "common.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *moby_spawn_pal(s32 classId, s32 flags);
extern void moby_set_state(void *object, u8 state, s32 type);

// Spawns class 0x2503 (NULL if spawn fails, source is NULL or source[0x20] is 0xFE/0xFD), copies source quadword 0x10, links source at 0xB8, clears state word 0x110, sets state 0.
u8 *effect_2503_spawn(u8 *source)
{
    u8 *object = moby_spawn_pal(0x2503, 0x120);

    if (object == NULL)
        return NULL;
    if (source == NULL || source[0x20] == 0xFE || source[0x20] == 0xFD)
        return NULL;
    object[0x30] = 0xFF;
    *(u16 *)(object + 0x32) = 0xFF;
    *(u128 *)(object + 0x10) = *(u128 *)(source + 0x10);
    *(u8 **)(object + 0xB8) = source;
    *(s32 *)(*(u8 **)(object + 0xAC) + 0x110) = 0;
    moby_set_state(object, 0, -1);
    return object;
}
