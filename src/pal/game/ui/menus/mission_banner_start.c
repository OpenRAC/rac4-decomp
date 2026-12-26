#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern u8 mission_banner_image_descriptor[];
extern s32 mission_banner_gui;
extern s32 mission_banner_image_asset;
extern u8 widescreen_enabled[];
extern void mission_banner_create(void);
extern s32 asset_cache_request_pal(const void *, s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 gui_image_set_source_pal(s32, s32);
extern s32 gui_element_set_x(s32, f32);
extern s32 gui_element_set_y(s32, f32);

/* Creates the banner, loads its picture and places its two halves off screen to the left and
   right. */
void mission_banner_start(void)
{
    mission_banner_create();
    mission_banner_image_asset = asset_cache_request_pal(mission_banner_image_descriptor, -1);
    gui_element_set_image_index(ui_id_offset_pal(&mission_banner_gui, 0x15), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&mission_banner_gui, 0x15), mission_banner_image_asset);
    gui_element_set_x(ui_id_offset_pal(&mission_banner_gui, 1), -0.5f);
    gui_element_set_x(ui_id_offset_pal(&mission_banner_gui, 0xB), 1.5f);
    if (widescreen_enabled[0]) {
        gui_element_set_y(ui_id_offset_pal(&mission_banner_gui, 1), 0.405f);
        gui_element_set_y(ui_id_offset_pal(&mission_banner_gui, 0xB), 0.61f);
    }
}
