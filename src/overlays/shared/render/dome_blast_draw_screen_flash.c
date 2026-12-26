#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern void gs_set_register_cached(s32, s32, s32, s32);
extern void draw_screen_rect(int, int, int, int, u64);
typedef struct Display { u8 fields[0x150]; s16 width; s16 height; } Display;
extern Display display_settings;
extern s32 quad_corners;
/* Draws a gray rectangle over the whole screen with alpha blend register value 0x48. */
void dome_blast_draw_screen_flash(void) {
    gs_set_register_cached((s32)&quad_corners, 0x42, 0x48, 0);
    draw_screen_rect(0, display_settings.height, 0, display_settings.width, (s32)0x80808080);
}
