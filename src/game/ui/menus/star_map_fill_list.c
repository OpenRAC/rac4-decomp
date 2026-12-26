#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct ChallengeProgress {
    u8 pad0[8];
    u8 status_flags;
    u8 pad9[3];
} ChallengeProgress;

typedef struct LevelProgress {
    ChallengeProgress e[64];
    u8 x300;
    u8 pad301[3];
} LevelProgress;

typedef struct ArenaListEntry {
    u8 locked;
    u8 completed;
    u8 is_new;
    u8 pad3;
    s32 id;
    s32 done;
} ArenaListEntry;

typedef struct ListRow {
    s32 x0;
    s32 element_root;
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

typedef struct StarMapMenu {
    u8 pad0[4];
    s32 redraw_flags;
    u8 pad8[0x1E4];
    List list;
    u8 pad248[0x10];
} StarMapMenu;

typedef struct ChallengeDef {
    u8 pad0[0x14];
    s32 x14;
} ChallengeDef;

extern StarMapMenu star_map_menus[];
extern ArenaListEntry star_map_arena_entries[];
extern LevelProgress level_progress[];
extern s32 star_map_page;
s32 star_map_saved_selection = 0;
u8 D_0021F938 = 0;
u8 D_0021F939 = 0;
u8 D_0021F93A = 0;
u8 D_0021F93B = 0;

static inline LevelProgress *row(s32 lv)
{
    return &level_progress[(lv - 1) % 20];
}

static inline void setfl(StarMapMenu *p)
{
    p->redraw_flags = (p->redraw_flags | 5) & ~2;
}

extern s32 gui_context_current(void);
extern void ui_list_clear_rows(void *);
extern s32 star_map_init_destinations(void);
extern s32 challenge_id_get(s32, s32);
extern void *challenge_def_get(s32);
extern s32 cup_is_locked(s32);
extern s32 cup_is_completed(s32);
extern s32 cup_is_new(s32);
extern s32 game_is_challenge_mode(void);
extern void ui_list_insert_row(void *, s32, s32);
extern s32 star_map_row_icon_text(u8 *, s32);
extern s32 star_map_row_color(u8 *, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 gui_element_set_color(s32, s32);
extern void gui_text_box_set_options(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 gui_text_box_set_scroll(u32, s32, s32, f32);
extern void ui_list_set_selected(List *, s32);
extern s32 star_map_default_selection(void);

// Adapted from the PAL implementation in src/pal/overlays/l01_dreadzone_station/ui/cup_list_build.c.
// Rebuilds the per-entry flags of `star_map_arena_entries` (one 12-byte entry per arena slot, count = `star_map_init_destinations`()),
// fills the list at `star_map_menus`[`gui_context_current`()].list, then refreshes widget 0x13 of `star_map_page`
// and restores the list selection from `star_map_saved_selection` / the pending flags D_0021F938..D_0021F93B.
void star_map_fill_list(void)
{
    StarMapMenu *menu;
    s32 count;
    s32 i;
    s32 f;

    i = 0;
    menu = &star_map_menus[gui_context_current()];
    ui_list_clear_rows(&menu->list);
    count = star_map_init_destinations();
    for (; i < count; i++) {
        s32 off = i * 12;
        s32 is_cup = star_map_arena_entries[i].done;
        s32 id;
        s32 *pid = &star_map_arena_entries[i].id;

        id = *pid;

        if (is_cup == 0) {
            ArenaListEntry *e = &star_map_arena_entries[i];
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
                    ChallengeDef *p = challenge_def_get(challenge_id_get(id, j));
                    s32 g = ((ChallengeProgress *)((id - 1) % 20 * 0x304 + j * 12 + (u8 *)level_progress))->status_flags;
                    if (((g >> 1) & 1) && p->x14 == 0 && !((g >> 2) & 1)) {
                        star_map_arena_entries[i].is_new = 1;
                        break;
                    }
                }
            }
        } else {
            ArenaListEntry *e;
            s32 t;
            off += (s32)star_map_arena_entries;
            e = (ArenaListEntry *)off;
            e->locked = cup_is_locked(id);
            e->completed = cup_is_completed(id);
            if (*pid == 0 && (t = row(14)->x300, (t >> 3) & 1)) {
                e->is_new = 1;
            } else {
                star_map_arena_entries[i].is_new = cup_is_new(id);
            }
        }
        if (((id != 0xE || (row(14)->x300 & 1)) && (id != 0x22 || (row(34)->x300 & 1)))
            || game_is_challenge_mode() != 0) {
            List *l = &menu->list;
            ArenaListEntry *e = &star_map_arena_entries[i];
            ListRow *it;
            s32 k;

            ui_list_insert_row(l, (s32)e, -1);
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
                h = star_map_row_icon_text((u8 *)e, 0);
                if (h != 0) {
                    s32 *q = &it->element_root;
                    s32 t;
                    gui_element_set_visible(ui_id_offset(q, 2), 1);
                    gui_element_set_image_index(ui_id_offset(q, 2), h);
                    t = ui_id_offset(q, 2);
                    gui_element_set_color(t, star_map_row_color((u8 *)e, 0));
                } else {
                    gui_element_set_visible(ui_id_offset(&it->element_root, 2), 0);
                }
            } else {
                gui_element_set_visible(ui_id_offset(&it->element_root, 2), 0);
            }
        }
    }
    gui_text_box_set_options(ui_id_offset(&star_map_page, 0x13), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&star_map_page, 0x13), 1);
    gui_text_box_set_scroll(ui_id_offset(&star_map_page, 0x13), 0xB4, 10, 0.00031f);
    if (D_0021F938 != 0) {
        if (D_0021F939 != 0) {
            D_0021F938 = 0;
            D_0021F939 = 0;
            ui_list_set_selected(&menu->list, star_map_saved_selection);
        } else if (D_0021F93A != 0) {
            ui_list_set_selected(&menu->list, star_map_default_selection());
            D_0021F93A = 0;
        }
    } else {
        s32 v = star_map_default_selection();
        ui_list_set_selected(&menu->list, v);
    }
    if (D_0021F93B != 0) {
        D_0021F93B = 0;
        ui_list_set_selected(&menu->list, star_map_saved_selection);
    }
    setfl(menu);
}
