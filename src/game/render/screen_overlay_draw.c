#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 fields[0x150];
    s16 width;
    s16 height;
} Display;

extern Display display_settings;
extern s32 D_00221270;
extern void gs_set_register_cached(s32, s32, s32, s32);
extern void draw_screen_rect(s32, s32, s32, s32, u64);

/* Draws a full-screen rectangle in color 0x80808080 with its own blend setting. */
void screen_overlay_draw(void)
{
    gs_set_register_cached((s32)&D_00221270, 0x42, 0x48, 0);
    draw_screen_rect(0, display_settings.height, 0, display_settings.width, (s32)0x80808080);
}
