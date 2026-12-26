#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 fields[0x150];
    s16 width;
    s16 height;
} Display;
extern Display display_settings;

typedef struct {
    s32 view_index, view_layout, oldWidth, oldHeight;
    f32 oldScaleX, oldScaleY;
    s32 width, height, logWidth, logHeight, widthBlocks;
    s32 screenWidth, screenHeight;
    s32 left, top, right, bottom;
    f32 scaleX, scaleY;
} DisplayState;

extern DisplayState screen_effects_config;
extern s32 screen_info[], D_00221244, D_00221248;
extern void viewport_get_rect(s32, s32 *, s32 *, s32 *, s32 *);
extern void viewport_get_scale(s32, f32 *, f32 *);
extern void screen_effects_build_setup_packet(void);
extern void screen_effects_build_downsample_lists(void);
extern void screen_region_effect_init(void);
extern void screen_blur_init(void);
extern void screen_effects_build_view_copy_lists(void);

/* Refresh the display description and rebuild its packets when it changes. */
void screen_effects_refresh_layout(void)
{
    s32 width, height;
    s32 logWidth, logHeight;

    screen_effects_config.width = display_settings.width;
    screen_effects_config.height = display_settings.height;
    width = screen_effects_config.width;
    logWidth = (width & (width - 1)) ?
        31 - plzcw_asm(width) : 30 - plzcw_asm(width);
    height = screen_effects_config.height;
    screen_effects_config.logWidth = logWidth;
    logHeight = (height & (height - 1)) ?
        31 - plzcw_asm(height) : 30 - plzcw_asm(height);
    screen_effects_config.widthBlocks = screen_effects_config.width >> 6;
    screen_effects_config.logHeight = logHeight;
    screen_effects_config.view_index = D_00221244;
    screen_effects_config.screenWidth = screen_info[0];
    screen_effects_config.screenHeight = screen_info[1];
    screen_effects_config.view_layout = D_00221248;
    viewport_get_rect(screen_effects_config.view_layout, &screen_effects_config.left, &screen_effects_config.top, &screen_effects_config.right, &screen_effects_config.bottom);
    viewport_get_scale(screen_effects_config.view_layout, &screen_effects_config.scaleX, &screen_effects_config.scaleY);

    if (screen_effects_config.oldWidth != screen_effects_config.width || screen_effects_config.oldHeight != screen_effects_config.height ||
        screen_effects_config.oldScaleX != screen_effects_config.scaleX || screen_effects_config.oldScaleY != screen_effects_config.scaleY) {
        screen_effects_build_setup_packet();
        screen_effects_build_downsample_lists();
        screen_region_effect_init();
        screen_blur_init();
        screen_effects_build_view_copy_lists();
        screen_effects_config.oldWidth = screen_effects_config.width;
        screen_effects_config.oldHeight = screen_effects_config.height;
        screen_effects_config.oldScaleX = screen_effects_config.scaleX;
        screen_effects_config.oldScaleY = screen_effects_config.scaleY;
    }
}
