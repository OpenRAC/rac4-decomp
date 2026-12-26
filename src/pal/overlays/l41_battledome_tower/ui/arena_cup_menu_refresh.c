#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct ArenaChallenge {
    u8 pad0[8];
    u8 x8;
    u8 pad9[3];
} ArenaChallenge;

typedef struct ArenaLevelRecord {
    ArenaChallenge e[64];
    u8 x300;
    u8 pad301[3];
} ArenaLevelRecord;

typedef struct ArenaCupEntry {
    u8 is_locked;
    u8 is_completed;
    u8 b2;
    u8 pad3;
    s32 id;
    s32 done;
} ArenaCupEntry;

typedef struct Item {
    s32 x0;
    s32 x4;
    u8 pad8[0x10];
} Item;

typedef struct CupList {
    u8 pad0[0x34];
    Item *rows;
    u8 pad38[0x18];
    s32 count;
    s32 selected;
    u32 flags;
} CupList;

typedef struct Obj {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x1E4];
    CupList list;
    u8 pad248[0x10];
} Obj;

typedef struct Inf {
    u8 pad0[0x14];
    s32 x14;
} Inf;

extern Obj arena_cup_menu_screens[];
extern ArenaCupEntry arena_cup_menu_entries[];
extern ArenaLevelRecord level_progress[];
extern s32 arena_cup_menu_gui;
s32 arena_cup_saved_row_l41 = 0;
u8 arena_cup_restore_pending_l41 = 0;
u8 arena_cup_restore_saved_pending_l41 = 0;
u8 arena_cup_restore_default_pending_l41 = 0;
u8 arena_cup_reselect_row_pending_l41 = 0;

static inline ArenaLevelRecord *row(s32 lv)
{
    return &level_progress[(lv - 1) % 20];
}

static inline void setfl(Obj *p)
{
    p->x4 = (p->x4 | 5) & ~2;
}

extern s32 gui_context_current_pal(void);
extern void ui_list_clear_rows(CupList *);
extern s32 star_map_init_destinations(void);
extern s32 challenge_id_get(s32, s32);
extern Inf *challenge_def_get(s32);
extern s32 cup_is_locked_pal(s32);
extern s32 cup_is_completed_pal(s32);
extern s32 cup_is_new_pal(s32);
extern s32 game_is_challenge_mode(void);
extern void ui_list_insert_row_pal(CupList *, ArenaCupEntry *, s32);
extern s32 star_map_row_icon_text(ArenaCupEntry *, s32);
extern s32 menu_list_get_entry_color_for_cup_level(ArenaCupEntry *, s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index_level_pal(s32, s32);
extern s32 gui_element_set_color_level_pal(s32, s32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 gui_text_box_set_scroll_pal(u32, s32, s32, f32);
extern void ui_list_set_selected(CupList *, s32);
extern s32 star_map_default_selection_pal(void);

// Rebuilds the per-entry flags of `arena_cup_menu_entries` (one 12-byte entry per arena slot, count = `star_map_init_destinations`()),
// fills the list at `arena_cup_menu_screens`[`gui_context_current_pal`()].list, then refreshes widget 0x13 of `arena_cup_menu_gui`
// and restores the list selection from `arena_cup_saved_row_l41` / the pending flags `arena_cup_restore_pending_l41`..`arena_cup_reselect_row_pending_l41`.
void arena_cup_menu_refresh(void)
{
    Obj *screen;
    s32 count;
    s32 i;
    s32 f;

    i = 0;
    screen = &arena_cup_menu_screens[gui_context_current_pal()];
    ui_list_clear_rows(&screen->list);
    count = star_map_init_destinations();
    for (; i < count; i++) {
        s32 off = i * 12;
        s32 done = arena_cup_menu_entries[i].done;
        s32 id;
        s32 *pid = &arena_cup_menu_entries[i].id;

        id = *pid;

        if (done == 0) {
            ArenaCupEntry *e = &arena_cup_menu_entries[i];
            s32 a, b;
            s32 one;

            one = 0;

            b = row(id)->x300;
            b = ((b >> 1) & 1) ^ 1;
            a = row(id)->x300;
            a >>= 3;
            a &= 1;
            f = row(id)->x300;
            f >>= 2;
            f &= 1;
            f ^= 1;
            e->b2 = f;
            e->is_completed = a;
            e->is_locked = b;
            one = 1;
            if (id == one || id == 0x15) {
                s32 j;
                for (j = 0; j < 8; j++) {
                    Inf *p = challenge_def_get(challenge_id_get(id, j));
                    s32 g = ((ArenaChallenge *)((id - 1) % 20 * 0x304 + j * 12 + (u8 *)level_progress))->x8;
                    if (((g >> 1) & 1) && p->x14 == 0 && !((g >> 2) & 1)) {
                        arena_cup_menu_entries[i].b2 = 1;
                        break;
                    }
                }
            }
        } else {
            ArenaCupEntry *e;
            s32 t;
            off += (s32)arena_cup_menu_entries;
            e = (ArenaCupEntry *)off;
            e->is_locked = cup_is_locked_pal(id);
            e->is_completed = cup_is_completed_pal(id);
            if (*pid == 0 && (t = row(14)->x300, (t >> 3) & 1)) {
                e->b2 = 1;
            } else {
                arena_cup_menu_entries[i].b2 = cup_is_new_pal(id);
            }
        }
        if (((id != 0xE || (row(14)->x300 & 1)) && (id != 0x22 || (row(34)->x300 & 1)))
            || game_is_challenge_mode() != 0) {
            CupList *l = &screen->list;
            ArenaCupEntry *e = &arena_cup_menu_entries[i];
            Item *it;
            s32 k;

            ui_list_insert_row_pal(l, e, -1);
            k = l->count - 1;
            if (k < 0 && (k = l->selected) < 0) {
                it = 0;
            } else {
                it = &l->rows[k];
            }
            if (e->is_locked) goto on;
            if (e->is_completed) goto on;
            if (e->b2) {
                s32 h;
            on:
                h = star_map_row_icon_text(e, 0);
                if (h != 0) {
                    s32 *q = &it->x4;
                    s32 t;
                    gui_element_set_visible(ui_id_offset_pal(q, 2), 1);
                    gui_element_set_image_index_level_pal(ui_id_offset_pal(q, 2), h);
                    t = ui_id_offset_pal(q, 2);
                    gui_element_set_color_level_pal(t, menu_list_get_entry_color_for_cup_level(e, 0));
                } else {
                    gui_element_set_visible(ui_id_offset_pal(&it->x4, 2), 0);
                }
            } else {
                gui_element_set_visible(ui_id_offset_pal(&it->x4, 2), 0);
            }
        }
    }
    gui_text_box_set_options(ui_id_offset_pal(&arena_cup_menu_gui, 0x13), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset_pal(&arena_cup_menu_gui, 0x13), 1);
    gui_text_box_set_scroll_pal(ui_id_offset_pal(&arena_cup_menu_gui, 0x13), 0xB4, 10, 0.00031f);
    if (arena_cup_restore_pending_l41 != 0) {
        if (arena_cup_restore_saved_pending_l41 != 0) {
            arena_cup_restore_pending_l41 = 0;
            arena_cup_restore_saved_pending_l41 = 0;
            ui_list_set_selected(&screen->list, arena_cup_saved_row_l41);
        } else if (arena_cup_restore_default_pending_l41 != 0) {
            ui_list_set_selected(&screen->list, star_map_default_selection_pal());
            arena_cup_restore_default_pending_l41 = 0;
        }
    } else {
        s32 v = star_map_default_selection_pal();
        ui_list_set_selected(&screen->list, v);
    }
    if (arena_cup_reselect_row_pending_l41 != 0) {
        arena_cup_reselect_row_pending_l41 = 0;
        ui_list_set_selected(&screen->list, arena_cup_saved_row_l41);
    }
    setfl(screen);
}
