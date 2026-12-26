#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 w[0x23];
} Blk8C;

typedef struct {
    u8 pad0[0x1C];
    s32 id;
    u8 pos[0x20];
    Blk8C info;
} Item;

typedef struct {
    void *s[2];
} Pair;

typedef struct {
    s32 pad0;
    s32 count;
    Item **items;
} Entry;

typedef struct {
    u8 on;
    u8 pad1[3];
    s32 index;
    u8 pad8[8];
    s32 id;
    u8 pad14[0x14];
    Entry entries[1];
} Table;

typedef struct {
    u8 pad0[0xE0];
    u8 *buddy_list;
    u8 padE4[0x240 - 0xE4];
    s32 flags;
    u8 pad244[0x6E0 - 0x244];
    s32 revision;
    s32 count;
    s32 ids[64];
    Blk8C infos[64];
} Menu;

extern u8 *mp_session;
extern char mp_main_menu_blank_text[];
f32 D_00221318 = 0.28f;
extern s32 func_L00_005C9F50(s32);
extern u8 *gui_element_find_level(u32);
extern void text_copy_truncated(void *, void *, s32, f32, f32, f32);

#define VCALL(obj, off) (*(void **)(*(u8 **)((u8 *)(obj) + 0x58) + (off)))

/* Rebuilds the main menu's buddy list when the selected group's revision changes: adds up to 64
   entries that have info, keeps the previously highlighted buddy selected, and shows a
   placeholder line (text 0x101A) when there are none. */
void mp_main_menu_fill_buddy_list(Menu *screen) {
    u8 items[64][16];
    void *ptrs[64];
    Table *buddies;
    Entry *group;
    Item *it;
    u8 *info;
    f32 scale;
    s32 *ids;
    void **out;
    s32 entry_count;
    s32 i;
    s32 count;
    s32 selected_row;
    s32 selected_id;
    s32 r;

    buddies = *(Table **)(mp_session + 0x38);
    group = NULL;
    if (buddies->on != 0 && buddies->index >= 0) {
        group = &buddies->entries[buddies->index];
    }
    if (group == NULL) {
        return;
    }
    if (buddies->id == screen->revision) {
        return;
    }
    screen->revision = buddies->id;
    entry_count = group->count;
    screen->count = entry_count;
    if (entry_count > 64) {
        screen->count = 64;
    }
    selected_id = -1;
    r = ((s32 (*)(u8 *))VCALL(screen->buddy_list, 0xA8))(screen->buddy_list);
    if (r != -1) {
        selected_id = screen->ids[r];
    }
    count = 0;
    selected_row = 0;
    for (i = 0; i < screen->count; i++) {
        out = ptrs;
        ids = screen->ids;
        it = group->items[i];
        if (it->info.w[0] != 0) {
            scale = 1.0f;
            info = gui_element_find_level(screen->flags | 0x30);
            if (info != NULL) {
                scale = *(f32 *)(info + 0x1C);
            }
            text_copy_truncated(items[count], it->pos, 0, scale, D_00221318, 1.0f);
            *(void **)((u8 *)out + (count << 2)) = items[count];
            *(s32 *)((u8 *)ids + (count << 2)) = it->id;
            screen->infos[count] = it->info;
            if (selected_id == it->id) {
                selected_row = count;
            }
            count++;
        }
    }
    screen->count = count;
    if (count > 0) {
        ((void (*)(u8 *, s32, void **))VCALL(screen->buddy_list, 0x80))(screen->buddy_list, count, ptrs);
        ((void (*)(u8 *, s32))VCALL(screen->buddy_list, 0xA4))(screen->buddy_list, selected_row);
        ((s32 (*)(u8 *, s32, s32))VCALL(screen->buddy_list, 0x24))(screen->buddy_list, 2, 0);
    } else {
        Pair list = { { mp_main_menu_blank_text, (void *)func_L00_005C9F50(0x101A) } };

        ((s32 (*)(u8 *, s32, s32))VCALL(screen->buddy_list, 0x24))(screen->buddy_list, 3, 0);
        ((void (*)(u8 *, s32, void **))VCALL(screen->buddy_list, 0x80))(screen->buddy_list, 2, list.s);
    }
}
