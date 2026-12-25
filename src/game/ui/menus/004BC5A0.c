/* cflags: -fno-gcse */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct E12 {
    u8 pad0[8];
    u8 x8;
    u8 x9;
    u8 padA[2];
} E12;

typedef struct Row {
    E12 e[64];
    u8 x300;
    u8 pad301[3];
} Row;

typedef struct Ent {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad3;
    s32 id;
    s32 done;
    s32 name;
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
    u8 pad5C[0x10];
} List;

typedef struct Obj {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x4C0];
    List list;
} Obj;

typedef struct Info {
    s32 x0;
    s32 x4;
    s32 x8;
} Info;

typedef struct Inf {
    u8 pad0[0x14];
    s32 x14;
} Inf;

extern Obj D_0030A6F0[];
extern Ent D_0030AC28[];
extern Row level_progress[];
extern char D_0030A660[];
extern char D_0021F900[];
extern s32 arena_menu_page;
extern s32 challenge_menu_level;
extern u8 D_0021F939;
extern u8 D_0021F93A;

extern s32 gui_context_current(void);
extern s32 func_0054A9D0(void);
extern Info *func_0054A980(s32);
extern void func_004A1170(List *);
extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 func_0054AB78(s32);
extern s32 func_0054AAD8(s32);
extern s32 func_0054AA58(s32);
extern s32 func_0046AAC0(s32, s32);
extern void ui_list_insert_row(List *, Ent *, s32);
extern s32 func_0054AB08(s32, s32);
extern Inf *func_0054A998(s32);
extern s32 func_004BD078(Ent *, s32);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 func_004BD0B8(Ent *, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 func_004BC970(void);
extern void ui_list_set_selected(List *, s32);

static inline u8 locked_new(Ent *e, s32 locked)
{
    s64 is_new = 0;

    if (locked) {
        is_new = e->b2 != 0;
    }
    return is_new;
}

static inline void set_flags(Obj *p)
{
    p->x4 = (p->x4 | 1) & ~2;
}

/* Fills the current menu's list for the selected entry: sets the two heading widgets, adds a row for
 * each available item (with a separator before the first locked one) and selects a row. */
void func_004BC5A0(void)
{
    Obj *menu;
    List *list;
    Info *level_info;
    s32 id;
    s32 group;
    s32 n;
    s32 i;
    s32 row_count;
    s32 added_separator;

    menu = &D_0030A6F0[gui_context_current()];
    if (D_0021F939 != 0) {
        id = challenge_menu_level;
    } else {
        id = func_0054A9D0();
        challenge_menu_level = id;
        D_0021F93A = 1;
    }
    list = &menu->list;
    level_info = func_0054A980(id);
    if (level_info != 0) {
        func_004A1170(list);
        row_count = 0;
        added_separator = 0;
        libc_sprintf(D_0030A660, D_0021F900, text_get(0x3008), text_get(level_info->x4));
        gui_element_set_text(ui_id_offset(&arena_menu_page, 0x2D), D_0030A660);
        gui_element_set_text(ui_id_offset(&arena_menu_page, 0x1E), text_get(level_info->x8));
        group = func_0054AB78(id);
        n = func_0054AA58(func_0054AAD8(group));
        for (i = 0; i < n; i++) {
            s32 last = group - 1;
            List *l = &menu->list;

            if (func_0046AAC0(group, i) != 0) {
                Ent *e = &D_0030AC28[row_count];
                Item *it;
                E12 *src;
                s32 k;
                s32 locked;
                s32 f;
                s32 v;
                s32 g;

                ui_list_insert_row(list, e, -1);
                row_count++;
                locked = func_0054A998(func_0054AB08(group, i))->x14 != 0;
                if (locked && added_separator == 0) {
                    e->done = 1;
                    e->name = 0x3471;
                    e = &D_0030AC28[row_count];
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
                src = (E12 *)(i * 12 + last % 20 * 0x304 + (u8 *)level_progress);
                e->b1 = src->x9 != 0;
                v = src->x8;
                e->id = i;
                f = ((v >> 2) & 1) ^ 1;
                e->b2 = f;
                v = src->x8;
                e->done = 0;
                g = ((v >> 1) & 1) ^ 1;
                e->b0 = g;
                if (e->b1) {
                    goto on;
                }
                if (e->b2) {
                    goto on;
                }
                if (e->b0 || locked) {
                    s32 h;
                    s32 t;
                on:
                    h = func_004BD078(e, locked_new(e, locked));
                    if (h != 0) {
                        s32 *q = &it->x4;

                        gui_element_set_visible(ui_id_offset(q, 2), 1);
                        gui_element_set_image_index(ui_id_offset(q, 2), h);
                        t = ui_id_offset(q, 2);
                        gui_element_set_color(t, func_004BD0B8(e, 0));
                    } else {
                        gui_element_set_visible(ui_id_offset(&it->x4, 2), 0);
                    }
                } else {
                    gui_element_set_visible(ui_id_offset(&it->x4, 2), 0);
                }
            }
        }
    }
    ui_list_set_selected(list, func_004BC970());
    set_flags(menu);
}
