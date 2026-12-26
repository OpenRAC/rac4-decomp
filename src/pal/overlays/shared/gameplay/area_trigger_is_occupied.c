#include "pal/group_search.h"
#include "names/pal/level_07.h"
#include "names/pal/levels.h"

struct SearchInfo {
    u8 pad00[0x28];
    s32 id, group, index;
};

extern SearchPlayer *hero_list_l07[];
extern s32 moby_area_contains_moby(SearchObject *, SearchObject *);
extern s16 *moby_group_lists[];
extern s32 D_L07_002226E0;
extern u8 *moby_array_l07;
extern SearchEntry *level_areas;

static inline SearchPlayer **searchPlayers(void) {
    return hero_list_l07;
}
static inline s32 searchObject(SearchObject *owner, SearchObject *object) {
    return moby_area_contains_moby(owner, object);
}
static inline s16 **searchGroups(void) {
    return moby_group_lists;
}
static inline s32 searchLimit(void) {
    return D_L07_002226E0;
}
static inline u8 *searchObjects(void) {
    return moby_array_l07;
}
static inline SearchEntry *searchEntries(void) {
    return level_areas;
}

/* Returns 1 when something is in the object's area: a player's moby, one of the four squad
   mobys, a member of its group, or the moby with its stored id in a numbered area; otherwise 0. */
s32 area_trigger_is_occupied(SearchObject *owner) {
#include "pal/group_search_body.inc"
}
