#include "common.h"
#include "object_record_lookup.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Item {
    u8 pad0[0x4];
    s32 x4;
    s32 x8;
} Item;

typedef struct Row {
    u8 pad0[0x8];
    Item *x8;
    u8 padC[0xC];
} Row;

typedef struct List {
    u8 pad0[0x34];
    Row *rows;
    u8 pad38[0x1C];
    s32 cursor;
} List;

typedef struct Page {
    u8 pad0[0xAB4];
    List list;
    u8 padB0C[0x24];
} Page;

typedef struct Hook {
    void (*start)(s32, s32, s32);
    s32 x4;
    s32 (*ready)(void);
} Hook;

extern Page challenge_menus[];
extern s32 is_online_game, D_0021EE58, current_level;
extern u8 D_0021F9DA, D_0021F9D9, D_0021F9D8;
extern void func_00498CF8(void);
extern void func_004C5B20(void);
extern void func_0046A290(s32);
extern void func_0045CA60(s32, s32, s32);

static inline Row *rowAt(Page *p, s32 idx)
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
// calls func_00498CF8 and func_004C5B20. When `current_level` % 20 is 1 it calls
// func_0046A290(item->x4); otherwise it calls the start callback of the 0x208A
// record from `class_vtable_get` when both callbacks exist and ready() is nonzero,
// else func_0045CA60.
void challenge_menu_start_selected(void)
{
    Item *data = rowAt(challenge_menus, -1)->x8;
    s32 world = 1;
    s32 level;
    s32 challenge_id;
    Hook *hook;

    D_0021F9DA = 0;
    D_0021F9D8 = 0;
    D_0021F9D9 = 0;
    func_00498CF8();
    func_004C5B20();
    level = current_level % 20;
    if (is_online_game == 0 && D_0021EE58 == 1) {
        world = 21;
    }
    challenge_id = data->x4;
    if (level == 1) {
        func_0046A290(challenge_id);
        return;
    }
    hook = class_vtable_get(0x208A, 0, 0x14);
    if (hook && hook->start && hook->ready && hook->ready()) {
        hook->start(world, challenge_id, 1);
        return;
    }
    func_0045CA60(world, 1, challenge_id);
}
