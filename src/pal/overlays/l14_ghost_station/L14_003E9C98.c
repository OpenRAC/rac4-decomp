#include "pal/group_search.h"

struct SearchInfo {
    u8 pad00[8];
    s32 id, group, index;
};

extern SearchPlayer *D_L14_00362C78[];
extern s32 func_L14_003E9B90(SearchObject *, SearchObject *);
extern s16 *D_L14_00288C60[];
extern s32 D_L14_002228E0;
extern u8 *D_L14_00222894;
extern SearchEntry *D_L14_00222794;

static inline SearchPlayer **searchPlayers(void) {
    return D_L14_00362C78;
}
static inline s32 searchObject(SearchObject *owner, SearchObject *object) {
    return func_L14_003E9B90(owner, object);
}
static inline s16 **searchGroups(void) {
    return D_L14_00288C60;
}
static inline s32 searchLimit(void) {
    return D_L14_002228E0;
}
static inline u8 *searchObjects(void) {
    return D_L14_00222894;
}
static inline SearchEntry *searchEntries(void) {
    return D_L14_00222794;
}

s32 func_L14_003E9C98(SearchObject *owner) {
#include "pal/group_search_body.inc"
}
