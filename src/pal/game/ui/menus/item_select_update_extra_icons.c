#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct State {
    u8 prefix[0x38];
    s32 resource;
    u8 rest[0x28];
} State;
typedef struct Resource {
    s32 type, id;
    u32 value;
    u32 rest[3];
} Resource;
typedef struct Player {
    u8 prefix[0x26E4];
    void *settings;
} Player;
typedef struct Item {
    u8 prefix[0x36];
    u16 value;
} Item;
extern u8 item_select_screens[];
extern s32 item_select_gui;
typedef struct Widgets {
    u8 prefix[0x20];
    s32 first, second, third, fourth;
} Widgets;
extern Widgets item_select_icon_widgets;
extern void mission_rewards_copy(Resource *);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_image_index(s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 item_select_get_level_icon(void);
extern Player *local_hero_get_pal(s32);
extern s32 weapon_is_owned(void *, s32);
extern Item *weapon_def_get_pal(s32, s32);

/* Updates the icons of the extra entries of the item screen: the chosen resource, the level
   icon, and the two entries the player's settings bits 17 and 18 enable. */
void item_select_update_extra_icons(s32 context)
{
    Resource descriptor;
    State *state = (State *)((u32)item_select_screens + (u32)context * 100);
    Widgets *items = &item_select_icon_widgets;
    Player *player;
    descriptor.type = 5;
    descriptor.id = state->resource;
    mission_rewards_copy(&descriptor);
    gui_element_set_color(ui_id_offset_pal(&item_select_gui, items->first), 0x80808080);
    gui_element_set_image_index(ui_id_offset_pal(&item_select_gui, items->first), descriptor.value);
    gui_element_set_visible(ui_id_offset_pal(&item_select_gui, items->first), 1);
    gui_element_set_color(ui_id_offset_pal(&item_select_gui, items->second), 0x80808080);
    {
        s32 handle = ui_id_offset_pal(&item_select_gui, items->second);
        gui_element_set_image_index(handle, item_select_get_level_icon());
    }
    gui_element_set_visible(ui_id_offset_pal(&item_select_gui, items->second), 1);
    player = local_hero_get_pal(context);
    if (weapon_is_owned(player->settings, 17)) {
        s32 handle;
        gui_element_set_color(ui_id_offset_pal(&item_select_gui, items->third), 0x80808080);
        handle = ui_id_offset_pal(&item_select_gui, items->third);
        gui_element_set_image_index(handle, weapon_def_get_pal(17, 0)->value);
        gui_element_set_visible(ui_id_offset_pal(&item_select_gui, items->third), 1);
    } else {
        gui_element_set_visible(ui_id_offset_pal(&item_select_gui, items->third), 0);
    }
    if (weapon_is_owned(player->settings, 18)) {
        s32 handle;
        gui_element_set_color(ui_id_offset_pal(&item_select_gui, 51), 0x80808080);
        handle = ui_id_offset_pal(&item_select_gui, 51);
        gui_element_set_image_index(handle, weapon_def_get_pal(18, 0)->value);
        gui_element_set_visible(ui_id_offset_pal(&item_select_gui, 51), 1);
    } else {
        gui_element_set_visible(ui_id_offset_pal(&item_select_gui, item_select_icon_widgets.fourth), 0);
    }
}
