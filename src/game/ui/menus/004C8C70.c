#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C;
} Data;
typedef struct {
    s32 a, b;
    Data *data;
    char tail[12];
} Item;
typedef struct {
    char pad[0x34];
    Item *items;
    char gap[0x18];
    s32 count, index;
} List;
typedef struct {
    s32 f0;
    s32 flags;
    char pad8[0x1304];
    List list;
    char pad1364[0x28];
    s32 image;
} State;
typedef struct {
    s32 a, b;
} Desc;
extern State vendor_menu;
extern s32 D_002218D8;
extern Desc D_001CDB50[];
extern Desc D_001CDC28[];
extern char D_0021FA18[];
extern s32 text_get(s32);
extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern void func_00499CE0(s32 arg0);
extern void func_0049BFC0(s32, s32, s32, f32, f32, f32, f32);
extern void func_004A13A0(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_visible(u32, s32), gui_element_set_text(u32, const char *);
extern s32 func_00506120(u32 id, u32 value);

static inline Item *selected(List *l)
{
    if (l->index < 0)
        return 0;
    return l->items + l->index;
}

/* Refreshes the selection panel widgets for the current list entry. */
void func_004C8C70(void)
{
    f32 x, y, z, w;
    List *list = &vendor_menu.list;
    if (list->count) {
        Data *data = selected(list)->data;
        if (data->fC) {
            gui_element_set_visible(ui_id_offset(&D_002218D8, 0x17), 1);
            gui_element_set_visible(ui_id_offset(&D_002218D8, 0x16), 1);
            gui_element_set_text(ui_id_offset(&D_002218D8, 0x17), (const char *)text_get(data->fC));
        } else {
            gui_element_set_visible(ui_id_offset(&D_002218D8, 0x17), 0);
            gui_element_set_visible(ui_id_offset(&D_002218D8, 0x16), 0);
        }
        gui_element_set_text(ui_id_offset(&D_002218D8, 0x12), (const char *)text_get(data->f14));
        func_004A13A0(&vendor_menu.list, &x, &y, &z, &w);
        func_0049BFC0(0, 0, 0, x, y, z, w);
        if (vendor_menu.image) {
            func_00499CE0(vendor_menu.image);
            vendor_menu.image = 0;
        }
        vendor_menu.image = func_00499CA0(&D_001CDB50[data->f1C], -1);
        func_00506120(ui_id_offset(&D_002218D8, 4), vendor_menu.image);
    } else {
        gui_element_set_text(ui_id_offset(&D_002218D8, 0x12), (const char *)text_get(0x2F29));
        gui_element_set_text(ui_id_offset(&D_002218D8, 0x17), D_0021FA18);
        if (vendor_menu.image) {
            func_00499CE0(vendor_menu.image);
            vendor_menu.image = 0;
        }
        vendor_menu.image = func_00499CA0(D_001CDC28, -1);
        func_00506120(ui_id_offset(&D_002218D8, 4), vendor_menu.image);
    }
    vendor_menu.flags &= ~2;
}
