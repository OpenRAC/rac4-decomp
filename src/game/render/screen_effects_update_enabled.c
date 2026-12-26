/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { char _p0[0x57]; u8 f57; char _p58[0x10]; u8 f68; } LevelRenderSettings;
LevelRenderSettings *level_render_settings = 0; u8 D_00222000 = 0;
extern s32 D_0021DED0;
/* Sets a flag when the screen effect is configured and its runtime enable is set. */
void screen_effects_update_enabled(void) {
    D_0021DED0 = 0;
    if ((level_render_settings->f57 != 0 || level_render_settings->f68 != 0) && D_00222000 != 0 && level_render_settings->f57 != 0) {
        D_0021DED0 = 1;
    }
}
