#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Display {
    u8 fields[0x150];
    s16 width;
    s16 height;
} Display;
extern Display display_settings;
extern s32 quad_corners;
extern void gs_set_register_cached(s32, s32, s32, s32);
extern void draw_screen_rect(s32, s32, s32, s32, u64);

/* Adds mid gray over the whole screen with additive blending. */
void screen_brighten_draw_duplicate(void) {
    gs_set_register_cached((s32)&quad_corners, 0x42, 0x48, 0);
    draw_screen_rect(0, display_settings.height, 0, display_settings.width, (s32)0x80808080);
}
