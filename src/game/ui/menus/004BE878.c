#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct E12 {
    u8 pad0[8];
    u8 x8;
    u8 pad9[3];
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

extern Obj D_0030B358[];
extern Ent D_0030B5B0[];
extern Row level_progress[];
extern s32 star_map_page;
s32 D_0021F934 = 0;
u8 D_0021F938 = 0;
u8 D_0021F939 = 0;
u8 D_0021F93A = 0;
u8 D_0021F93B = 0;

static inline Row *row(s32 lv)
{
    return &level_progress[(lv - 1) % 20];
}

static inline void setfl(Obj *p)
{
    p->x4 = (p->x4 | 5) & ~2;
}

extern s32 gui_context_current(void);
extern void func_004A1170(void *);
extern s32 func_004BED98(void);
extern s32 func_0054AB08(s32, s32);
extern void *func_0054A998(s32);
extern s32 func_004BEF80(s32);
extern s32 func_004BF020(s32);
extern s32 func_004BEFD0(s32);
extern s32 func_0045CB50(void);
extern void ui_list_insert_row(void *, s32, s32);
extern s32 func_004C0FB8(u8 *, s32);
extern s32 func_004C0FF8(u8 *, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 gui_element_set_color(s32, s32);
extern void gui_text_box_set_options(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 func_00506408(u32, s32, s32, f32);
extern void ui_list_set_selected(List *, s32);
extern s32 func_004BF318(void);

// Adapted from the PAL implementation in src/pal/overlays/l01_dreadzone_station/ui/L01_00604E40.c.
// Rebuilds the per-entry flags of D_0030B5B0 (one 12-byte entry per arena slot, count = func_004BED98()),
// fills the list at D_0030B358[`gui_context_current`()].list, then refreshes widget 0x13 of `star_map_page`
// and restores the list selection from D_0021F934 / the pending flags D_0021F938..D_0021F93B.
void func_004BE878(void)
{
    Obj *menu;
    s32 count;
    s32 i;
    s32 f;

    i = 0;
    menu = &D_0030B358[gui_context_current()];
    func_004A1170(&menu->list);
    count = func_004BED98();
    for (; i < count; i++) {
        s32 off = i * 12;
        s32 is_cup = D_0030B5B0[i].done;
        s32 id;
        s32 *pid = &D_0030B5B0[i].id;

        id = *pid;

        if (is_cup == 0) {
            Ent *e = &D_0030B5B0[i];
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
            e->b1 = a;
            e->b0 = b;
            one = 1;
            if (id == one || id == 0x15) {
                s32 j;
                for (j = 0; j < 8; j++) {
                    Inf *p = func_0054A998(func_0054AB08(id, j));
                    s32 g = ((E12 *)((id - 1) % 20 * 0x304 + j * 12 + (u8 *)level_progress))->x8;
                    if (((g >> 1) & 1) && p->x14 == 0 && !((g >> 2) & 1)) {
                        D_0030B5B0[i].b2 = 1;
                        break;
                    }
                }
            }
        } else {
            Ent *e;
            s32 t;
            off += (s32)D_0030B5B0;
            e = (Ent *)off;
            e->b0 = func_004BEF80(id);
            e->b1 = func_004BF020(id);
            if (*pid == 0 && (t = row(14)->x300, (t >> 3) & 1)) {
                e->b2 = 1;
            } else {
                D_0030B5B0[i].b2 = func_004BEFD0(id);
            }
        }
        if (((id != 0xE || (row(14)->x300 & 1)) && (id != 0x22 || (row(34)->x300 & 1)))
            || func_0045CB50() != 0) {
            List *l = &menu->list;
            Ent *e = &D_0030B5B0[i];
            Item *it;
            s32 k;

            ui_list_insert_row(l, (s32)e, -1);
            k = l->count - 1;
            if (k < 0 && (k = l->selected) < 0) {
                it = 0;
            } else {
                it = &l->rows[k];
            }
            if (e->b0) goto on;
            if (e->b1) goto on;
            if (e->b2) {
                s32 h;
            on:
                h = func_004C0FB8((u8 *)e, 0);
                if (h != 0) {
                    s32 *q = &it->x4;
                    s32 t;
                    gui_element_set_visible(ui_id_offset(q, 2), 1);
                    gui_element_set_image_index(ui_id_offset(q, 2), h);
                    t = ui_id_offset(q, 2);
                    gui_element_set_color(t, func_004C0FF8((u8 *)e, 0));
                } else {
                    gui_element_set_visible(ui_id_offset(&it->x4, 2), 0);
                }
            } else {
                gui_element_set_visible(ui_id_offset(&it->x4, 2), 0);
            }
        }
    }
    gui_text_box_set_options(ui_id_offset(&star_map_page, 0x13), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&star_map_page, 0x13), 1);
    func_00506408(ui_id_offset(&star_map_page, 0x13), 0xB4, 10, 0.00031f);
    if (D_0021F938 != 0) {
        if (D_0021F939 != 0) {
            D_0021F938 = 0;
            D_0021F939 = 0;
            ui_list_set_selected(&menu->list, D_0021F934);
        } else if (D_0021F93A != 0) {
            ui_list_set_selected(&menu->list, func_004BF318());
            D_0021F93A = 0;
        }
    } else {
        s32 v = func_004BF318();
        ui_list_set_selected(&menu->list, v);
    }
    if (D_0021F93B != 0) {
        D_0021F93B = 0;
        ui_list_set_selected(&menu->list, D_0021F934);
    }
    setfl(menu);
}
