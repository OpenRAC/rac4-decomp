#include "common.h"
#include "pal/display_00206AC0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    char pad[0x8];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} ScreenEffectsConfig;

extern s32 screen_effect_height;
extern s32 screen_effect_width;
extern ScreenEffectsConfig screen_effects_config;
extern void screen_effects_refresh_layout(void);

/* Takes the display size for the screen effects, clears four effect settings and continues the
   effect setup. */
void screen_effects_init(void)
{
    screen_effect_width = display_settings.width;
    screen_effect_height = display_settings.height;
    screen_effects_config.f8 = 0;
    screen_effects_config.fC = 0;
    screen_effects_config.f10 = 0;
    screen_effects_config.f14 = 0;
    screen_effects_refresh_layout();
}
