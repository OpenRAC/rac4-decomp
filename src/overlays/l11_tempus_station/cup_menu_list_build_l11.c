#include "common.h"
#include "names/game.h"
#include "names/level_11.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct ChallengeProgress {
    u8 pad0[8];
    u8 flags;
    u8 pad9[3];
} ChallengeProgress;

typedef struct LevelProgress {
    ChallengeProgress e[64];
    u8 flags;
    u8 pad301[3];
} LevelProgress;

typedef struct Ent {
    u8 locked;
    u8 completed;
    u8 is_new;
    u8 pad3;
    s32 id;
    s32 done;
} Ent;

typedef struct ListRow {
    s32 x0;
    s32 widget_id;
    u8 pad8[0x10];
} ListRow;

typedef struct List {
    u8 pad0[0x34];
    ListRow *rows;
    u8 pad38[0x18];
    s32 count;
    s32 selected;
    u32 flags;
} List;

typedef struct ListMenu {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x1E4];
    List list;
    u8 pad248[0x10];
} ListMenu;

typedef struct ChallengeInfo {
    u8 pad0[0x14];
    s32 x14;
} ChallengeInfo;

extern ListMenu cup_list_menus[];
extern Ent cup_list_entries[];
extern LevelProgress level_progress[];
extern s32 cup_list_widgets;
s32 cup_list_saved_selection = 0;
u8 D_0021F208 = 0;
u8 D_0021F209 = 0;
u8 D_0021F20A = 0;
u8 D_0021F20B = 0;

/* Returns the data row of an arena entry id, which wraps every 20 ids. */
static inline LevelProgress *row(s32 lv)
{
    return &level_progress[(lv - 1) % 20];
}

/* Sets flag bits 0 and 2 of the context and clears bit 1. */
static inline void setfl(ListMenu *p)
{
    p->flags = (p->flags | 5) & ~2;
}

extern s32 gui_context_current(void);
extern void ui_list_clear_rows(List *);
extern s32 star_map_init_destinations(void);
extern s32 challenge_id_get(s32, s32);
extern ChallengeInfo *challenge_def_get(s32);
extern s32 cup_is_locked(s32);
extern s32 cup_is_completed(s32);
extern s32 cup_is_new(s32);
extern s32 game_is_challenge_mode(void);
extern void ui_list_insert_row(List *, Ent *, s32);
extern s32 menu_list_get_entry_icon_level(Ent *, s32);
extern s32 menu_list_get_entry_color_for_cup_level(Ent *, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index_level(s32, s32);
extern s32 gui_element_set_color_level(s32, s32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 gui_text_box_set_scroll(u32, s32, s32, f32);
extern void ui_list_set_selected(List *, s32);
extern s32 star_map_default_selection(void);

// Rebuilds the per-entry flags of `cup_list_entries` (one 12-byte entry per arena slot, cup_count = `star_map_init_destinations`()),
// fills the list at `cup_list_menus`[`gui_context_current`()].list, then refreshes widget 0x13 of `cup_list_widgets`
// and restores the list selection from `cup_list_saved_selection` / the pending flags D_0021F208..D_0021F20B.
void cup_menu_list_build_l11(void)
{
    ListMenu *context;
    s32 cup_count;
    s32 i;
    s32 f;

    i = 0;
    context = &cup_list_menus[gui_context_current()];
    ui_list_clear_rows(&context->list);
    cup_count = star_map_init_destinations();
    for (; i < cup_count; i++) {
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
            e->completed = a;
            e->locked = b;
            one = 1;
            if (id == one || id == 0x15) {
                s32 j;
                for (j = 0; j < 8; j++) {
                    ChallengeInfo *p = challenge_def_get(challenge_id_get(id, j));
                    s32 g = ((ChallengeProgress *)((id - 1) % 20 * 0x304 + j * 12 + (u8 *)level_progress))->flags;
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
            e->locked = cup_is_locked(id);
            e->completed = cup_is_completed(id);
            if (*pid == 0 && (t = row(14)->flags, (t >> 3) & 1)) {
                e->is_new = 1;
            } else {
                cup_list_entries[i].is_new = cup_is_new(id);
            }
        }
        if (((id != 0xE || (row(14)->flags & 1)) && (id != 0x22 || (row(34)->flags & 1)))
            || game_is_challenge_mode() != 0) {
            List *l = &context->list;
            Ent *e = &cup_list_entries[i];
            ListRow *it;
            s32 k;

            ui_list_insert_row(l, e, -1);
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
                h = menu_list_get_entry_icon_level(e, 0);
                if (h != 0) {
                    s32 *q = &it->widget_id;
                    s32 t;
                    gui_element_set_visible(ui_id_offset(q, 2), 1);
                    gui_element_set_image_index_level(ui_id_offset(q, 2), h);
                    t = ui_id_offset(q, 2);
                    gui_element_set_color_level(t, menu_list_get_entry_color_for_cup_level(e, 0));
                } else {
                    gui_element_set_visible(ui_id_offset(&it->widget_id, 2), 0);
                }
            } else {
                gui_element_set_visible(ui_id_offset(&it->widget_id, 2), 0);
            }
        }
    }
    gui_text_box_set_options(ui_id_offset(&cup_list_widgets, 0x13), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&cup_list_widgets, 0x13), 1);
    gui_text_box_set_scroll(ui_id_offset(&cup_list_widgets, 0x13), 0xB4, 10, 0.00031f);
    if (D_0021F208 != 0) {
        if (D_0021F209 != 0) {
            D_0021F208 = 0;
            D_0021F209 = 0;
            ui_list_set_selected(&context->list, cup_list_saved_selection);
        } else if (D_0021F20A != 0) {
            ui_list_set_selected(&context->list, star_map_default_selection());
            D_0021F20A = 0;
        }
    } else {
        s32 v = star_map_default_selection();
        ui_list_set_selected(&context->list, v);
    }
    if (D_0021F20B != 0) {
        D_0021F20B = 0;
        ui_list_set_selected(&context->list, cup_list_saved_selection);
    }
    setfl(context);
}
