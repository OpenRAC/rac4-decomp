
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Partial object layout used by the PAL data accessors. */
typedef struct {
    u8 pad00[0x34];
    u16 flags;
    u8 pad36[0x76];
    u32 *data;
} ObjectData;


extern u8 *hero_list[];

/* Returns a moby's damage block: for a player's moby a part of that player, else the first word
   of the private data when flag 0x20 is set, else null. */
void *moby_get_damage_vars(ObjectData *moby)
{
    s32 i;
    u8 *hero;
    u8 **cursor;
    u32 *data;
    if (moby == NULL)
        goto empty;
    cursor = hero_list;
    hero = *cursor;
    for (i = 0; i < 10; i++, hero = *cursor) {
        cursor++;
        if (hero != NULL && moby == *(ObjectData **)(hero + 0x2EF0))
            goto found;
    }
    data = moby->data;
    if (data == NULL)
        goto empty;
    if (moby->flags & 0x20)
        goto fallback;
empty:
    return NULL;
found:
    return hero + 0x1F9C;
fallback:
    return (void *)data[0];
}
