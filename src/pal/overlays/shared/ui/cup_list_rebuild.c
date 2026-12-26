#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_06.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct E12 {
    u8 pad0[8];
    u8 flags;
    u8 pad9[3];
} E12;

typedef struct LevelProgressRecord {
    E12 e[64];
    u8 flags;
    u8 pad301[3];
} LevelProgressRecord;

typedef struct CupListEntry {
    u8 is_locked;
    u8 is_completed;
    u8 is_new;
    u8 pad3;
    s32 id;
    s32 done;
} CupListEntry;

typedef struct Item {
    s32 x0;
    s32 element_id;
    u8 pad8[0x10];
} Item;

typedef struct List {
    u8 pad0[0x34];
    Item *rows;
    u8 pad38[0x18];
    s32 count;
    s32 selected;
    u32 flags;
} List;

typedef struct CupListMenu {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x1E4];
    List list;
    u8 pad248[0x10];
} CupListMenu;

typedef struct Inf {
    u8 pad0[0x14];
    s32 x14;
} Inf;

extern CupListMenu cup_list_screens_l06[];
extern CupListEntry cup_list_entries_l06[];
extern LevelProgressRecord level_progress[];
extern s32 cup_list_gui_l06;
s32 cup_list_saved_selection_l06 = 0;
u8 cup_list_keep_selection_l06 = 0;
u8 cup_list_restore_saved_pending_l06 = 0;
u8 cup_list_restore_default_pending_l06 = 0;
u8 cup_list_force_saved_pending_l06 = 0;

static inline LevelProgressRecord *row(s32 lv)
{
    return &level_progress[(lv - 1) % 20];
}

static inline void setfl(CupListMenu *p)
{
    p->flags = (p->flags | 5) & ~2;
}

extern s32 gui_context_current_pal(void);
extern void ui_list_clear_rows(List *);
extern s32 star_map_init_destinations(void);
extern s32 challenge_id_get(s32, s32);
extern Inf *challenge_def_get(s32);
extern s32 cup_is_locked_pal(s32);
extern s32 cup_is_completed_pal(s32);
extern s32 cup_is_new_pal(s32);
extern s32 game_is_challenge_mode(void);
extern void ui_list_insert_row_pal(List *, CupListEntry *, s32);
extern s32 star_map_row_icon_text(CupListEntry *, s32);
extern s32 menu_list_get_entry_color_for_cup_level(CupListEntry *, s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index_level_pal(s32, s32);
extern s32 gui_element_set_color_level_pal(s32, s32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 gui_text_box_set_scroll_pal(u32, s32, s32, f32);
extern void ui_list_set_selected(List *, s32);
extern s32 star_map_default_selection_pal(void);

/* Rebuilds the flags of each cup entry, fills the list of the current menu with the available
   ones, updates the description box and restores the selection. */
void cup_list_rebuild(void)
{
    CupListMenu *menu;
    s32 count;
    s32 i;
    s32 f;

    i = 0;
    menu = &cup_list_screens_l06[gui_context_current_pal()];
    ui_list_clear_rows(&menu->list);
    count = star_map_init_destinations();
    for (; i < count; i++) {
        s32 off = i * 12;
        s32 done = cup_list_entries_l06[i].done;
        s32 id;
        s32 *pid = &cup_list_entries_l06[i].id;

        id = *pid;

        if (done == 0) {
            CupListEntry *e = &cup_list_entries_l06[i];
            s32 a, b;
            s32 one;

            one = 0;

            b = row(id)->flags;
            b = ((b >> 1) & 1) ^ 1;
            a = row(id)->flags;
            a >>= 3;
            a &= 1;
            f = row(id)->flags;
            f >>= 2;
            f &= 1;
            f ^= 1;
            e->is_new = f;
            e->is_completed = a;
            e->is_locked = b;
            one = 1;
            if (id == one || id == 0x15) {
                s32 j;
                for (j = 0; j < 8; j++) {
                    Inf *p = challenge_def_get(challenge_id_get(id, j));
                    s32 g = ((E12 *)((id - 1) % 20 * 0x304 + j * 12 + (u8 *)level_progress))->flags;
                    if (((g >> 1) & 1) && p->x14 == 0 && !((g >> 2) & 1)) {
                        cup_list_entries_l06[i].is_new = 1;
                        break;
                    }
                }
            }
        } else {
            CupListEntry *e;
            s32 t;
            off += (s32)cup_list_entries_l06;
            e = (CupListEntry *)off;
            e->is_locked = cup_is_locked_pal(id);
            e->is_completed = cup_is_completed_pal(id);
            if (*pid == 0 && (t = row(14)->flags, (t >> 3) & 1)) {
                e->is_new = 1;
            } else {
                cup_list_entries_l06[i].is_new = cup_is_new_pal(id);
            }
        }
        if (((id != 0xE || (row(14)->flags & 1)) && (id != 0x22 || (row(34)->flags & 1)))
            || game_is_challenge_mode() != 0) {
            List *l = &menu->list;
            CupListEntry *e = &cup_list_entries_l06[i];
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
            if (e->is_new) {
                s32 h;
            on:
                h = star_map_row_icon_text(e, 0);
                if (h != 0) {
                    s32 *q = &it->element_id;
                    s32 t;
                    gui_element_set_visible(ui_id_offset_pal(q, 2), 1);
                    gui_element_set_image_index_level_pal(ui_id_offset_pal(q, 2), h);
                    t = ui_id_offset_pal(q, 2);
                    gui_element_set_color_level_pal(t, menu_list_get_entry_color_for_cup_level(e, 0));
                } else {
                    gui_element_set_visible(ui_id_offset_pal(&it->element_id, 2), 0);
                }
            } else {
                gui_element_set_visible(ui_id_offset_pal(&it->element_id, 2), 0);
            }
        }
    }
    gui_text_box_set_options(ui_id_offset_pal(&cup_list_gui_l06, 0x13), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset_pal(&cup_list_gui_l06, 0x13), 1);
    gui_text_box_set_scroll_pal(ui_id_offset_pal(&cup_list_gui_l06, 0x13), 0xB4, 10, 0.00031f);
    if (cup_list_keep_selection_l06 != 0) {
        if (cup_list_restore_saved_pending_l06 != 0) {
            cup_list_keep_selection_l06 = 0;
            cup_list_restore_saved_pending_l06 = 0;
            ui_list_set_selected(&menu->list, cup_list_saved_selection_l06);
        } else if (cup_list_restore_default_pending_l06 != 0) {
            ui_list_set_selected(&menu->list, star_map_default_selection_pal());
            cup_list_restore_default_pending_l06 = 0;
        }
    } else {
        s32 v = star_map_default_selection_pal();
        ui_list_set_selected(&menu->list, v);
    }
    if (cup_list_force_saved_pending_l06 != 0) {
        cup_list_force_saved_pending_l06 = 0;
        ui_list_set_selected(&menu->list, cup_list_saved_selection_l06);
    }
    setfl(menu);
}
