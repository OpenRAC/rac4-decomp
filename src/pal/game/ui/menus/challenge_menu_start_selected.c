#include "common.h"
#include "object_record_lookup.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct ChallengeListEntry {
    u8 pad0[0x4];
    s32 challenge_id;
    s32 x8;
} ChallengeListEntry;

typedef struct UiListRow {
    u8 pad0[0x8];
    ChallengeListEntry *x8;
    u8 padC[0xC];
} UiListRow;

typedef struct List {
    u8 pad0[0x34];
    UiListRow *rows;
    u8 pad38[0x1C];
    s32 cursor;
} List;

typedef struct Page {
    u8 pad0[0xAB4];
    List list;
    u8 padB0C[0x24];
} Page;

typedef struct ChallengeHooks {
    void (*start)(s32, s32, s32);
    s32 x4;
    s32 (*ready)(void);
} ChallengeHooks;

extern Page challenge_menus[];
extern s32 is_online_game, D_0021EE58, current_level;
extern u8 D_0021F9DA, D_0021F9D9, D_0021F9D8;
extern void pause_menu_request_open_sound(void);
extern void challenge_menu_finish(void);
extern void challenge_start(s32);
extern void level_change_request(s32, s32, s32);

static inline UiListRow *rowAt(Page *p, s32 idx)
{
    List *l = &p->list;

    if (idx < 0) {
        idx = l->cursor;
    }
    if (idx < 0) {
        return 0;
    }
    return &l->rows[idx];
}

// Takes the item of the cursor row of page 0, clears the three flag bytes and
// calls `pause_menu_request_open_sound` and `challenge_menu_finish`. When `current_level` % 20 is 1 it calls
// `challenge_start`(item->x4); otherwise it calls the start callback of the 0x208A
// record from `class_vtable_get` when both callbacks exist and ready() is nonzero,
// else level_change_request.
void challenge_menu_start_selected(void)
{
    ChallengeListEntry *data = rowAt(challenge_menus, -1)->x8;
    s32 world = 1;
    s32 level;
    s32 challenge_id;
    ChallengeHooks *hook;

    D_0021F9DA = 0;
    D_0021F9D8 = 0;
    D_0021F9D9 = 0;
    pause_menu_request_open_sound();
    challenge_menu_finish();
    level = current_level % 20;
    if (is_online_game == 0 && D_0021EE58 == 1) {
        world = 21;
    }
    challenge_id = data->challenge_id;
    if (level == 1) {
        challenge_start(challenge_id);
        return;
    }
    hook = class_vtable_get(0x208A, 0, 0x14);
    if (hook && hook->start && hook->ready && hook->ready()) {
        hook->start(world, challenge_id, 1);
        return;
    }
    level_change_request(world, 1, challenge_id);
}
