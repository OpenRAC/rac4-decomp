#include "pal/group_search.h"

struct SearchInfo {
    u8 pad00[0x28];
    s32 id, group, index;
};

extern SearchPlayer *D_L07_00362A38[];
extern s32 func_L07_0049B918(SearchObject *, SearchObject *);
extern s16 *D_L07_00288A20[];
extern s32 D_L07_002226E0;
extern u8 *D_L07_00222694;
extern SearchEntry *D_L07_00222594;

static inline SearchPlayer **searchPlayers(void) {
    return D_L07_00362A38;
}
static inline s32 searchObject(SearchObject *owner, SearchObject *object) {
    return func_L07_0049B918(owner, object);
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

s32 func_L07_0049BA20(SearchObject *owner) {
#include "pal/group_search_body.inc"
}
