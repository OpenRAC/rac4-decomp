#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 caption, icon, image;
} Row;
typedef struct {
    u8 unknown0[8];
    u32 icon;
    u32 color;
    s32 image;
    s32 label;
} Item;
typedef struct {
    u32 unknown0, sectorCount;
} Resource;
extern Row D_003D1C78[];
extern s32 D_00221748;
extern u8 results_screen_state[];
extern Resource D_001CE0D8[];
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_visible(u32, s32);
extern const char *text_get(s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_image_index(s32, u32);
extern void func_00499CE0(s32);
extern s32 func_00499CA0(Resource *, s32);
extern s32 func_00506120(u32, u32);

static inline u32 address(u32 base, u32 offset)
{
    return base + offset;
}

/* Fills one unlock slot of the results screen with the item's name, icon, color and picture. */
void results_screen_set_unlock_slot(s32 slot, Item *item)
{
    u32 offset = (u32)slot * 12;
    s32 *caption_element = (s32 *)address(offset, (u32)D_003D1C78);
    s32 *icon_element;
    s32 *image_element;
    s32 *loaded_image;
    u32 handle;

    gui_element_set_visible(ui_id_offset(&D_00221748, *caption_element), 1);
    icon_element = (s32 *)address(offset, address((u32)D_003D1C78, 4));
    gui_element_set_visible(ui_id_offset(&D_00221748, *icon_element), 1);
    handle = ui_id_offset(&D_00221748, *caption_element);
    gui_element_set_text(handle, text_get(item->label));
    gui_element_set_color(ui_id_offset(&D_00221748, *icon_element), item->color);
    gui_element_set_image_index(ui_id_offset(&D_00221748, *icon_element), item->icon);
    image_element = (s32 *)address(offset, address((u32)D_003D1C78, 8));
    gui_element_set_visible(ui_id_offset(&D_00221748, *image_element), 1);
    loaded_image = (s32 *)address((u32)slot << 2, address((u32)results_screen_state, 0x168));
    if (*loaded_image)
        func_00499CE0(*loaded_image);
    *loaded_image = func_00499CA0((Resource *)((u32)D_001CE0D8 + ((u32)item->image << 3)), -1);
    gui_element_set_image_index(ui_id_offset(&D_00221748, *image_element), 1);
    func_00506120(ui_id_offset(&D_00221748, *image_element), *loaded_image);
}
