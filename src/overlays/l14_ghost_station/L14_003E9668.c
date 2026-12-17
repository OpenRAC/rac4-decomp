#include "group_search.h"

struct SearchInfo {
    u8 pad00[8];
    s32 id, group, index;
};

extern SearchPlayer *D_L14_00362CF8[];
extern s32 func_L14_003E9560(SearchObject *, SearchObject *);
extern s16 *D_L14_00288BE0[];
extern s32 D_L14_00222860;
extern u8 *D_L14_00222814;
extern SearchEntry *D_L14_00222714;

static inline SearchPlayer **searchPlayers(void) {
    return D_L14_00362CF8;
}
static inline s32 searchObject(SearchObject *owner, SearchObject *object) {
    return func_L14_003E9560(owner, object);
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

s32 func_L14_003E9668(SearchObject *owner) {
#include "group_search_body.inc"
}
