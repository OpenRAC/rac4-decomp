/* cflags: -O2 -G8 */
#include "common.h"

#include "vu0.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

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

s32 squad_get(void);
void enemy_zone_targets_refresh(s32 index);
s32 area_contains_point(vu0_q position, s32 index);

struct SearchInfo {
    u8 pad00[0x28];
    s32 id, group, index;
};

extern SearchPlayer *hero_list_l07[];
extern s32 moby_area_contains_moby(SearchObject *, SearchObject *);
extern s16 *moby_group_lists[];
extern s32 moby_group_max;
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
    return moby_group_max;
}
static inline u8 *searchObjects(void) {
    return moby_array_l07;
}
static inline SearchEntry *searchEntries(void) {
    return level_areas;
}

/* Returns 1 when something is in the object's area: a player's moby, one of the four squad
   mobys, a member of its group, or the moby with its stored id in a numbered area; otherwise 0. */
s32 area_trigger_is_occupied(SearchObject *trigger) {
SearchInfo *info = trigger->info;
    s32 i, remaining;
    SearchPlayer *player;
    SearchObject *object;
    s16 *cursor;
    SearchEntry *entry;

    for (i = 0, player = searchPlayers()[0]; i < 10; player = searchPlayers()[++i]) {
        if (player && searchObject(trigger, player->object))
            return 1;
    }
    for (i = 0; i < 4; i++) {
        object = ((SearchWorld *)squad_get())->objects[i];
        if (object && searchObject(trigger, object))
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
            if (searchObject(trigger, object))
                return 1;
            cursor++;
        }
    }
    if (info->id >= 0 && info->index >= 0) {
        enemy_zone_targets_refresh(info->index);
        entry = searchEntries() + info->index * 28;
        for (remaining = entry->count; remaining > 0; remaining--, entry++) {
            if (entry->item->id == info->id) {
                area_contains_point(entry->item->position, info->index);
                return 1;
            }
        }
    }
    return 0;
}
