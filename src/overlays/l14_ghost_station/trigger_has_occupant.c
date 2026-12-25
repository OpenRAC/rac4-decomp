#include "group_search.h"
#include "names/levels.h"

struct SearchInfo {
    u8 pad00[8];
    s32 id, group, index;
};

extern SearchPlayer *D_L14_00362CF8[];
extern s32 trigger_contains_object(SearchObject *, SearchObject *);
extern s16 *D_L14_00288BE0[];
extern s32 D_L14_00222860;
extern u8 *D_L14_00222814;
extern SearchEntry *D_L14_00222714;

static inline SearchPlayer **searchPlayers(void) {
    return D_L14_00362CF8;
}
static inline s32 searchObject(SearchObject *owner, SearchObject *object) {
    return trigger_contains_object(owner, object);
}
static inline s16 **searchGroups(void) {
    return D_L14_00288BE0;
}
static inline s32 searchLimit(void) {
    return D_L14_00222860;
}
static inline u8 *searchObjects(void) {
    return D_L14_00222814;
}
static inline SearchEntry *searchEntries(void) {
    return D_L14_00222714;
}

/* Returns 1 when any player's object, one of the four squad objects, a member of the trigger's
   group, or an entry of its path set with the wanted id counts as inside; else 0. */
s32 trigger_has_occupant(SearchObject *owner) {
#include "group_search_body.inc"
}
