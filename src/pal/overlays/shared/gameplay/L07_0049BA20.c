#include "pal/group_search.h"
#include "names/pal/levels.h"

struct SearchInfo {
    u8 pad00[0x28];
    s32 id, group, index;
};

extern SearchPlayer *D_L07_00362A38[];
extern s32 moby_area_contains_moby(SearchObject *, SearchObject *);
extern s16 *D_L07_00288A20[];
extern s32 D_L07_002226E0;
extern u8 *D_L07_00222694;
extern SearchEntry *D_L07_00222594;

static inline SearchPlayer **searchPlayers(void) {
    return D_L07_00362A38;
}
static inline s32 searchObject(SearchObject *owner, SearchObject *object) {
    return moby_area_contains_moby(owner, object);
}
static inline s16 **searchGroups(void) {
    return D_L07_00288A20;
}
static inline s32 searchLimit(void) {
    return D_L07_002226E0;
}
static inline u8 *searchObjects(void) {
    return D_L07_00222694;
}
static inline SearchEntry *searchEntries(void) {
    return D_L07_00222594;
}

/* Returns 1 when something is in the object's area: a player's moby, one of the four squad
   mobys, a member of its group, or the moby with its stored id in a numbered area; otherwise 0. */
s32 func_L07_0049BA20(SearchObject *owner) {
#include "pal/group_search_body.inc"
}
