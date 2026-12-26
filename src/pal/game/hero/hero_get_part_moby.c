#include "common.h"
#include "names/pal/game.h"

void *hero_get_part_moby(const u8 *obj, s32 index)
{
    if (index == 0) return *(void *const *)(obj + 0x2EF0);
    if (index == 1) return *(void *const *)(obj + 0x23E4);
    if (index == 2) return *(void *const *)(obj + 0x22F0);
    return NULL;
}
