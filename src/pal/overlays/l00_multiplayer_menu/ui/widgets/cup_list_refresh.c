#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct MissionProgress {
    u8 pad0[8];
    u8 flags;
    u8 pad9[3];
} MissionProgress;

typedef struct Row {
    MissionProgress e[64];
    u8 flags;
    u8 pad301[3];
} Row;

typedef struct Ent {
    u8 is_locked;
    u8 is_completed;
    u8 is_new;
    u8 pad3;
    s32 id;
    s32 done;
} Ent;

typedef struct Item {
    s32 x0;
    s32 x4;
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

typedef struct Obj {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x1E4];
    List list;
    u8 pad248[0x10];
} Obj;

typedef struct Inf {
    u8 pad0[0x14];
    s32 x14;
} Inf;

extern Obj D_L00_00311158[];
extern Ent cup_list_entries[];
extern Row level_progress[];
extern s32 cup_list_widget_id_base;
s32 cup_list_saved_selection = 0;
u8 cup_list_keep_selection = 0;
u8 cup_list_restore_saved_pending = 0;
u8 cup_list_restore_default_pending = 0;
u8 cup_list_force_saved_pending = 0;

static inline Row *row(s32 lv)
{
    return &level_progress[(lv - 1) % 20];
}

static inline void setfl(Obj *p)
{
    p->x4 = (p->x4 | 5) & ~2;
}

extern s32 gui_context_current(void);
extern void ui_list_clear_rows_ntsc(List *);
extern s32 star_map_init_destinations_ntsc(void);
extern s32 challenge_id_get_ntsc(s32, s32);
extern Inf *challenge_def_get(s32);
extern s32 cup_is_locked(s32);
extern s32 cup_is_completed(s32);
extern s32 cup_is_new(s32);
extern s32 game_is_challenge_mode_ntsc(void);
extern void ui_list_insert_row(List *, Ent *, s32);
extern s32 menu_list_get_entry_icon_level(Ent *, s32);
extern s32 menu_list_get_entry_color_for_cup_level(Ent *, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_visible_ntsc(s32, s32);
extern s32 gui_element_set_image_index_level(s32, s32);
extern s32 gui_element_set_color_level(s32, s32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 gui_text_box_set_scroll(u32, s32, s32, f32);
extern void ui_list_set_selected_ntsc(List *, s32);
extern s32 star_map_default_selection(void);

/* Refresh the arena list and restore the pending selection. */
void cup_list_refresh(void)
{
    Obj *o;
    s32 n;
    s32 i;
    s32 f;

    i = 0;
    o = &D_L00_00311158[gui_context_current()];
    ui_list_clear_rows_ntsc(&o->list);
    n = star_map_init_destinations_ntsc();
    for (; i < n; i++) {
        s32 off = i * 12;
        s32 done = cup_list_entries[i].done;
        s32 id;
        s32 *pid = &cup_list_entries[i].id;

        id = *pid;

        if (done == 0) {
            Ent *e = &cup_list_entries[i];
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
                    Inf *p = challenge_def_get(challenge_id_get_ntsc(id, j));
                    s32 g = ((MissionProgress *)((id - 1) % 20 * 0x304 + j * 12 + (u8 *)level_progress))->flags;
                    if (((g >> 1) & 1) && p->x14 == 0 && !((g >> 2) & 1)) {
                        cup_list_entries[i].is_new = 1;
                        break;
                    }
                }
            }
        } else {
            Ent *e;
            s32 t;
            off += (s32)cup_list_entries;
            e = (Ent *)off;
            e->is_locked = cup_is_locked(id);
            e->is_completed = cup_is_completed(id);
            if (*pid == 0 && (t = row(14)->flags, (t >> 3) & 1)) {
                e->is_new = 1;
            } else {
                cup_list_entries[i].is_new = cup_is_new(id);
            }
        }
        if (((id != 0xE || (row(14)->flags & 1)) && (id != 0x22 || (row(34)->flags & 1)))
            || game_is_challenge_mode_ntsc() != 0) {
            List *l = &o->list;
            Ent *e = &cup_list_entries[i];
            Item *it;
            s32 k;

            ui_list_insert_row(l, e, -1);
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
                h = menu_list_get_entry_icon_level(e, 0);
                if (h != 0) {
                    s32 *q = &it->x4;
                    s32 t;
                    gui_element_set_visible_ntsc(ui_id_offset(q, 2), 1);
                    gui_element_set_image_index_level(ui_id_offset(q, 2), h);
                    t = ui_id_offset(q, 2);
                    gui_element_set_color_level(t, menu_list_get_entry_color_for_cup_level(e, 0));
                } else {
                    gui_element_set_visible_ntsc(ui_id_offset(&it->x4, 2), 0);
                }
            } else {
                gui_element_set_visible_ntsc(ui_id_offset(&it->x4, 2), 0);
            }
        }
    }
    gui_text_box_set_options(ui_id_offset(&cup_list_widget_id_base, 0x13), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&cup_list_widget_id_base, 0x13), 1);
    gui_text_box_set_scroll(ui_id_offset(&cup_list_widget_id_base, 0x13), 0xB4, 10, 0.00031f);
    if (cup_list_keep_selection != 0) {
        if (cup_list_restore_saved_pending != 0) {
            cup_list_keep_selection = 0;
            cup_list_restore_saved_pending = 0;
            ui_list_set_selected_ntsc(&o->list, cup_list_saved_selection);
        } else if (cup_list_restore_default_pending != 0) {
            ui_list_set_selected_ntsc(&o->list, star_map_default_selection());
            cup_list_restore_default_pending = 0;
        }
    } else {
        s32 v = star_map_default_selection();
        ui_list_set_selected_ntsc(&o->list, v);
    }
    if (cup_list_force_saved_pending != 0) {
        cup_list_force_saved_pending = 0;
        ui_list_set_selected_ntsc(&o->list, cup_list_saved_selection);
    }
    setfl(o);
}
