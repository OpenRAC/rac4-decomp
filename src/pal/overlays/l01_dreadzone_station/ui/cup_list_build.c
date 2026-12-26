#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct ArenaSlot {
    u8 pad0[8];
    u8 x8;
    u8 pad9[3];
} ArenaSlot;

typedef struct Row {
    ArenaSlot e[64];
    u8 x300;
    u8 pad301[3];
} Row;

typedef struct Ent {
    u8 locked;
    u8 completed;
    u8 is_new;
    u8 pad3;
    s32 id;
    s32 is_cup;
} Ent;

typedef struct CupListItem {
    s32 x0;
    s32 x4;
    u8 pad8[0x10];
} CupListItem;

typedef struct List {
    u8 pad0[0x34];
    CupListItem *rows;
    u8 pad38[0x18];
    s32 count;
    s32 selected;
    u32 flags;
} List;

typedef struct CupListScreen {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x1E4];
    List list;
    u8 pad248[0x10];
} CupListScreen;

typedef struct CupInfo {
    u8 pad0[0x14];
    s32 x14;
} CupInfo;

extern CupListScreen cup_list_menus[];
extern Ent cup_menu_entries[];
extern Row level_progress[];
extern s32 cup_list_gui;
s32 cup_list_saved_selection_l01 = 0;
u8 cup_list_keep_selection_l01 = 0;
u8 cup_list_restore_saved_pending_l01 = 0;
u8 cup_list_restore_default_pending_l01 = 0;
u8 cup_list_force_saved_pending_l01 = 0;

static inline Row *row(s32 lv)
{
    return &level_progress[(lv - 1) % 20];
}

static inline void setfl(CupListScreen *p)
{
    p->x4 = (p->x4 | 5) & ~2;
}

extern s32 gui_context_current_pal(void);
extern void ui_list_clear_rows(List *);
extern s32 star_map_init_destinations(void);
extern s32 challenge_id_get(s32, s32);
extern CupInfo *challenge_def_get(s32);
extern s32 cup_is_locked_pal(s32);
extern s32 cup_is_completed_pal(s32);
extern s32 cup_is_new_pal(s32);
extern s32 game_is_challenge_mode(void);
extern void ui_list_insert_row_pal(List *, Ent *, s32);
extern s32 star_map_row_icon_text(Ent *, s32);
extern s32 menu_list_get_entry_color_for_cup_level(Ent *, s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index_level_pal(s32, s32);
extern s32 gui_element_set_color_level_pal(s32, s32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 gui_text_box_set_scroll_pal(u32, s32, s32, f32);
extern void ui_list_set_selected(List *, s32);
extern s32 star_map_default_selection_pal(void);

// Rebuilds the per-entry flags of `cup_menu_entries` (one 12-byte entry per arena slot, entry_count = `star_map_init_destinations`()),
// fills the list at `cup_list_menus`[`gui_context_current_pal`()].list, then refreshes widget 0x13 of `cup_list_gui`
// and restores the list selection from `cup_list_saved_selection_l01` / the pending flags `cup_list_keep_selection_l01`..`cup_list_force_saved_pending_l01`.
void cup_list_build(void)
{
    CupListScreen *menu;
    s32 entry_count;
    s32 i;
    s32 f;

    i = 0;
    menu = &cup_list_menus[gui_context_current_pal()];
    ui_list_clear_rows(&menu->list);
    entry_count = star_map_init_destinations();
    for (; i < entry_count; i++) {
        s32 off = i * 12;
        s32 done = cup_menu_entries[i].is_cup;
        s32 id;
        s32 *pid = &cup_menu_entries[i].id;

        id = *pid;

        if (done == 0) {
            Ent *e = &cup_menu_entries[i];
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
            e->is_new = f;
            e->completed = a;
            e->locked = b;
            one = 1;
            if (id == one || id == 0x15) {
                s32 j;
                for (j = 0; j < 8; j++) {
                    CupInfo *p = challenge_def_get(challenge_id_get(id, j));
                    s32 g = ((ArenaSlot *)((id - 1) % 20 * 0x304 + j * 12 + (u8 *)level_progress))->x8;
                    if (((g >> 1) & 1) && p->x14 == 0 && !((g >> 2) & 1)) {
                        cup_menu_entries[i].is_new = 1;
                        break;
                    }
                }
            }
        } else {
            Ent *e;
            s32 t;
            off += (s32)cup_menu_entries;
            e = (Ent *)off;
            e->locked = cup_is_locked_pal(id);
            e->completed = cup_is_completed_pal(id);
            if (*pid == 0 && (t = row(14)->x300, (t >> 3) & 1)) {
                e->is_new = 1;
            } else {
                cup_menu_entries[i].is_new = cup_is_new_pal(id);
            }
        }
        if (((id != 0xE || (row(14)->x300 & 1)) && (id != 0x22 || (row(34)->x300 & 1)))
            || game_is_challenge_mode() != 0) {
            List *l = &menu->list;
            Ent *e = &cup_menu_entries[i];
            CupListItem *it;
            s32 k;

            ui_list_insert_row_pal(l, e, -1);
            k = l->count - 1;
            if (k < 0 && (k = l->selected) < 0) {
                it = 0;
            } else {
                it = &l->rows[k];
            }
            if (e->locked) goto on;
            if (e->completed) goto on;
            if (e->is_new) {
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
    gui_text_box_set_options(ui_id_offset_pal(&cup_list_gui, 0x13), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset_pal(&cup_list_gui, 0x13), 1);
    gui_text_box_set_scroll_pal(ui_id_offset_pal(&cup_list_gui, 0x13), 0xB4, 10, 0.00031f);
    if (cup_list_keep_selection_l01 != 0) {
        if (cup_list_restore_saved_pending_l01 != 0) {
            cup_list_keep_selection_l01 = 0;
            cup_list_restore_saved_pending_l01 = 0;
            ui_list_set_selected(&menu->list, cup_list_saved_selection_l01);
        } else if (cup_list_restore_default_pending_l01 != 0) {
            ui_list_set_selected(&menu->list, star_map_default_selection_pal());
            cup_list_restore_default_pending_l01 = 0;
        }
    } else {
        s32 v = star_map_default_selection_pal();
        ui_list_set_selected(&menu->list, v);
    }
    if (cup_list_force_saved_pending_l01 != 0) {
        cup_list_force_saved_pending_l01 = 0;
        ui_list_set_selected(&menu->list, cup_list_saved_selection_l01);
    }
    setfl(menu);
}
