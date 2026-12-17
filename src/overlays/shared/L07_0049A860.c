/* cflags: -O2 -G8 */
#include "common.h"

#include "vu0.h"

typedef struct SearchInfo SearchInfo;

typedef struct {
    u8 pad00[0xAC];
    SearchInfo *info;
} SearchObject;

typedef struct {
    u8 pad00[0x2EF0];
    SearchObject *object;
} SearchPlayer;

typedef struct {
    u8 pad00[0x1D0];
    SearchObject *objects[4];
} SearchWorld;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x9C];
    s16 id;
} SearchItem;

typedef struct {
    SearchItem *item;
    u8 count;
    u8 pad05[3];
} SearchEntry;

s32 func_0047D4E8(void);
void func_L01_005A1370(s32 index);
s32 func_0047BA40(vu0_q position, s32 index);

struct SearchInfo {
    u8 pad00[0x28];
    s32 id, group, index;
};

extern SearchPlayer *D_L07_00362AB8[];
extern s32 func_L07_0049A758(SearchObject *, SearchObject *);
extern s16 *D_L07_002889A0[];
extern s32 D_L07_00222660;
extern u8 *D_L07_00222614;
extern SearchEntry *D_L07_00222514;

static inline SearchPlayer **searchPlayers(void) {
    return D_L07_00362AB8;
}
static inline s32 searchObject(SearchObject *owner, SearchObject *object) {
    return func_L07_0049A758(owner, object);
}
static inline s16 **searchGroups(void) {
    return D_L07_002889A0;
}
static inline s32 searchLimit(void) {
    return D_L07_00222660;
}
static inline u8 *searchObjects(void) {
    return D_L07_00222614;
}
static inline SearchEntry *searchEntries(void) {
    return D_L07_00222514;
}

s32 func_L07_0049A860(SearchObject *owner) {
SearchInfo *info = owner->info;
    s32 i, remaining;
    SearchPlayer *player;
    SearchObject *object;
    s16 *cursor;
    SearchEntry *entry;

    for (i = 0, player = searchPlayers()[0]; i < 10; player = searchPlayers()[++i]) {
        if (player && searchObject(owner, player->object))
            return 1;
    }
    for (i = 0; i < 4; i++) {
        object = ((SearchWorld *)func_0047D4E8())->objects[i];
        if (object && searchObject(owner, object))
            return 1;
    }
    if (info->group >= 0) {
        /* A group cursor points into the tag stream. Bit 15 marks the last tag. */
        cursor = searchGroups()[info->group];
        while ((info->group & 255) != 255 && info->group <= searchLimit() && cursor &&
               (cursor[-1] >= 0 || cursor == searchGroups()[info->group])) {
            object = (SearchObject *)(searchObjects() + (*cursor & 0x7FFF) * 256);
            if (!object)
                break;
            if (searchObject(owner, object))
                return 1;
            cursor++;
        }
    }
    if (info->id >= 0 && info->index >= 0) {
        func_L01_005A1370(info->index);
        entry = searchEntries() + info->index * 28;
        for (remaining = entry->count; remaining > 0; remaining--, entry++) {
            if (entry->item->id == info->id) {
                func_0047BA40(entry->item->position, info->index);
                return 1;
            }
        }
    }
    return 0;
}
