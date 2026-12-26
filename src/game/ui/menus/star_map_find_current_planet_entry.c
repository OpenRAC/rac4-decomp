#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x300];
    u8 flags;
    u8 pad301[3];
} LevelProgress;

extern s32 gui_context_current(void);

extern s32 current_level;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern LevelProgress level_progress_short[];
extern u8 star_map_menus_short[];

static inline s32 get_count(u8 *list)
{
    return *(s32 *)(list + 0x50);
}

static inline u8 *get_elem(u8 *list, s32 idx)
{
    if (idx < 0) {
        idx = *(s32 *)(list + 0x54);
    }
    if (idx < 0) {
        return 0;
    }
    return *(u8 **)(list + 0x34) + idx * 0x18;
}

/* Unless the current level's progress has flag bit 3, returns the index of the current level's
   planet entry, or -1. */
s32 star_map_find_current_planet_entry(void)
{
    u8 *menu;
    s32 found;
    s32 i;
    s32 level_index;
    s32 flags;

    menu = star_map_menus_short + gui_context_current() * 0x258;
    found = -1;
    level_index = (current_level - 1) % 20;
    flags = ((LevelProgress *)(level_index * sizeof(LevelProgress) + (u32)level_progress_short))->flags;
    if (((flags >> 3) & 1) == 0) {
        for (i = 0; i < get_count(menu + 0x1EC); i++) {
            u8 *elem;
            u8 *item;
            s32 val;

            elem = get_elem(menu + 0x1EC, i);
            item = *(u8 **)(elem + 8);
            val = *(s32 *)(item + 4);
            if (is_online_game == 0 && D_0021EDD8 == 1) {
                val += 0x14;
            }
            if (val == current_level && *(s32 *)(item + 8) == 0) {
                found = i;
            }
        }
    }
    return found;
}
