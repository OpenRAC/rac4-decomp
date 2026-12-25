#include "common.h"
#include "pal/player_slots.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad00[0x90];
    u32 playerId;
    u8 pad94[0x28];
    s16 classId;
} Object;

/* Finds the hero that holds the moby at 0x22F0 (or 0x22F4 for class 0x1094), stores it in owner
   and copies the hero's first word into the moby; stores null if none does. */
void hero_find_moby_owner(Object *moby, u8 **out_hero)
{
    s32 index = 0;
    u8 *hero = hero_list[0];

    do {
        if (hero) {
            hero = hero_list[index];
            if (hero && *(Object **)(hero + 0x22F0) == moby) {
                *out_hero = hero;
                moby->playerId = *(u32 *)hero;
                return;
            }
            if (moby->classId == 0x1094) {
                hero = hero_list[index];
                if (hero && *(Object **)(hero + 0x22F4) == moby) {
                    *out_hero = hero;
                    moby->playerId = *(u32 *)hero;
                    return;
                }
            }
        }
        /* The native loop preloads the next slot even on the last iteration. */
        hero = hero_list[++index];
    } while (index < PAL_PLAYER_SLOT_COUNT);
    *out_hero = NULL;
}
