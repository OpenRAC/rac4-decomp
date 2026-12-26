/* cflags: -fno-gcse */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct ChallengeProgress {
    u8 pad0[8];
    u8 status_flags;
    u8 completed;
    u8 padA[2];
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
    s32 name;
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
    u8 pad5C[0x10];
} List;

typedef struct ArenaMenu {
    u8 pad0[4];
    s32 redraw_flags;
    u8 pad8[0x4C0];
    List list;
} ArenaMenu;

typedef struct LevelInfo {
    s32 x0;
    s32 name_text_id;
    s32 x8;
} LevelInfo;

typedef struct ChallengeDef {
    u8 pad0[0x14];
    s32 x14;
} ChallengeDef;

extern ArenaMenu arena_menus[];
extern ArenaListEntry arena_menu_list_rows[];
extern LevelProgress level_progress[];
extern char arena_menu_list_title_text[];
extern char D_0021F900[];
extern s32 arena_menu_page;
extern s32 challenge_menu_level;
extern u8 D_0021F939;
extern u8 D_0021F93A;

extern s32 gui_context_current(void);
extern s32 challenge_current_set_get(void);
extern LevelInfo *challenge_set_get(s32);
extern void ui_list_clear_rows(List *);
extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 challenge_set_level_get(s32);
extern s32 level_get_challenge_set(s32);
extern s32 challenge_set_count(s32);
extern s32 challenge_is_selectable(s32, s32);
extern void ui_list_insert_row(List *, ArenaListEntry *, s32);
extern s32 challenge_id_get(s32, s32);
extern ChallengeDef *challenge_def_get(s32);
extern s32 arena_menu_row_icon_text(ArenaListEntry *, s32);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 arena_menu_row_color(ArenaListEntry *, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 arena_menu_default_selection(void);
extern void ui_list_set_selected(List *, s32);

static inline u8 locked_new(ArenaListEntry *e, s32 locked)
{
    s64 is_new = 0;

    if (locked) {
        is_new = e->is_new != 0;
    }
    return is_new;
}

static inline void set_flags(ArenaMenu *p)
{
    p->redraw_flags = (p->redraw_flags | 1) & ~2;
}

/* Fills the current menu's list for the selected entry: sets the two heading widgets, adds a row for
 * each available item (with a separator before the first locked one) and selects a row. */
void arena_menu_fill_list(void)
{
    ArenaMenu *menu;
    List *list;
    LevelInfo *level_info;
    s32 id;
    s32 group;
    s32 n;
    s32 i;
    s32 row_count;
    s32 added_separator;

    menu = &arena_menus[gui_context_current()];
    if (D_0021F939 != 0) {
        id = challenge_menu_level;
    } else {
        id = challenge_current_set_get();
        challenge_menu_level = id;
        D_0021F93A = 1;
    }
    list = &menu->list;
    level_info = challenge_set_get(id);
    if (level_info != 0) {
        ui_list_clear_rows(list);
        row_count = 0;
        added_separator = 0;
        libc_sprintf(arena_menu_list_title_text, D_0021F900, text_get(0x3008), text_get(level_info->name_text_id));
        gui_element_set_text(ui_id_offset(&arena_menu_page, 0x2D), arena_menu_list_title_text);
        gui_element_set_text(ui_id_offset(&arena_menu_page, 0x1E), text_get(level_info->x8));
        group = challenge_set_level_get(id);
        n = challenge_set_count(level_get_challenge_set(group));
        for (i = 0; i < n; i++) {
            s32 last = group - 1;
            List *l = &menu->list;

            if (challenge_is_selectable(group, i) != 0) {
                ArenaListEntry *e = &arena_menu_list_rows[row_count];
                ListRow *it;
                ChallengeProgress *src;
                s32 k;
                s32 locked;
                s32 f;
                s32 v;
                s32 g;

                ui_list_insert_row(list, e, -1);
                row_count++;
                locked = challenge_def_get(challenge_id_get(group, i))->x14 != 0;
                if (locked && added_separator == 0) {
                    e->done = 1;
                    e->name = 0x3471;
                    e = &arena_menu_list_rows[row_count];
                    row_count++;
                    added_separator = 1;
                    ui_list_insert_row(list, e, -1);
                }
                k = l->count - 1;
                if (k < 0 && (k = list->selected) < 0) {
                    it = 0;
                } else {
                    it = &list->rows[k];
                }
                src = (ChallengeProgress *)(i * 12 + last % 20 * 0x304 + (u8 *)level_progress);
                e->completed = src->completed != 0;
                v = src->status_flags;
                e->id = i;
                f = ((v >> 2) & 1) ^ 1;
                e->is_new = f;
                v = src->status_flags;
                e->done = 0;
                g = ((v >> 1) & 1) ^ 1;
                e->locked = g;
                if (e->completed) {
                    goto on;
                }
                if (e->is_new) {
                    goto on;
                }
                if (e->locked || locked) {
                    s32 h;
                    s32 t;
                on:
                    h = arena_menu_row_icon_text(e, locked_new(e, locked));
                    if (h != 0) {
                        s32 *q = &it->element_root;

                        gui_element_set_visible(ui_id_offset(q, 2), 1);
                        gui_element_set_image_index(ui_id_offset(q, 2), h);
                        t = ui_id_offset(q, 2);
                        gui_element_set_color(t, arena_menu_row_color(e, 0));
                    } else {
                        gui_element_set_visible(ui_id_offset(&it->element_root, 2), 0);
                    }
                } else {
                    gui_element_set_visible(ui_id_offset(&it->element_root, 2), 0);
                }
            }
        }
    }
    ui_list_set_selected(list, arena_menu_default_selection());
    set_flags(menu);
}
