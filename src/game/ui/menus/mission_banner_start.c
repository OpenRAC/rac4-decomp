#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u32 asset_cache_request(void *descriptor, s32 sectorBase);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void mission_banner_create(void);
extern s32 gui_element_set_x(u32 id, f32 value);
extern s32 gui_element_set_y(u32 id, f32 value);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_image_set_source(u32 id, u32 value);
extern u8 widescreen_enabled[];
extern s32 mission_banner_image_descriptor[];
extern s32 mission_banner_gui;
extern s32 mission_banner_image_asset;

/* Creates the banner, loads its picture and places its two halves off screen to the left and
   right. */
void mission_banner_start(void) {
    mission_banner_create();
    mission_banner_image_asset = asset_cache_request(mission_banner_image_descriptor, -1);
    gui_element_set_image_index(ui_id_offset(&mission_banner_gui, 0x15), 1);
    gui_image_set_source(ui_id_offset(&mission_banner_gui, 0x15), mission_banner_image_asset);
    gui_element_set_x(ui_id_offset(&mission_banner_gui, 1), -0.5f);
    gui_element_set_x(ui_id_offset(&mission_banner_gui, 0xB), 1.5f);
    if (widescreen_enabled[0] != 0) {
        gui_element_set_y(ui_id_offset(&mission_banner_gui, 1), 0.405f);
        gui_element_set_y(ui_id_offset(&mission_banner_gui, 0xB), 0.61f);
    }
}
