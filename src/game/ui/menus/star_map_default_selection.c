#include "common.h"
#include "names/game.h"

extern s32 star_map_find_unfinished_entry(void);
extern s32 star_map_find_current_unfinished(void);
extern s32 star_map_find_marked_entry(void);
extern s32 star_map_find_current_planet_entry(void);
extern s32 star_map_find_cup_entry(void);
extern s32 star_map_find_uncompleted_entry();

/* Picks the list entry to select by trying the finder functions in order, returning 0 when none
   matches. */
s32 star_map_default_selection(void) {
    s32 index;

    index = star_map_find_cup_entry();
    if (index == -1) {
        index = star_map_find_current_planet_entry();
        if (index == -1) {
            index = star_map_find_uncompleted_entry();
            if (index == -1) {
                index = star_map_find_marked_entry();
                if (index == -1) {
                    index = star_map_find_current_unfinished();
                    if (index == -1) {
                        index = star_map_find_unfinished_entry();
                    }
                }
            }
        }
    }
    return (index == -1) ? 0 : index;
}
