#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct Hero {
    u8 pad[0x2F10];
    s32 slot;
} Hero;
typedef struct Row {
    u8 pad[0x100];
    s32 index, count;
    u8 tail[8];
} Row;
extern s32 is_online_game, D_0021EE58;
extern u8 respawn_history[];
extern Hero *local_hero_get_pal(s32);
extern s32 respawn_history_find(void **, Hero *, Row *);
/* Returns a safe point to put a player back at: an entry of the position history of this or
   another player that passes the checks, else the player's newest entry, else 0. */
void *respawn_point_get(Hero *h)
{
    Hero *other = 0;
    void *result;
    if (is_online_game == 0 && D_0021EE58 == 1)
        other = local_hero_get_pal(!h->slot);
    if (other && respawn_history_find(&result, other, 0))
        return result;
    if (respawn_history_find(&result, other, (Row *)((u32)respawn_history + (u32)h->slot * 0x110)))
        return result;
    {
        Row *row = (Row *)((u32)respawn_history + (u32)h->slot * 0x110);
        if (row->count > 0)
            return (void *)((u32)row + ((u32)row->index << 5));
    }
    return 0;
}
