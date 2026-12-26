#include "common.h"
#include "names/game.h"

extern s32 weapon_event_peek(void *, s32, s32, s32, s32, s32, void *);
/* Forward object fields and indexed data to the operation. */
s32 hero_peek_weapon_event(char *p, u8 index, s32 arg, void *last)
{
    return weapon_event_peek(*(void **)(p + 0x26e4), index, arg, *(u8 *)(p + 0x266d) != 0, *(s32 *)(p + 0x2f28), *(s32 *)(p + index * 0x50 + 0x2318), last);
}
