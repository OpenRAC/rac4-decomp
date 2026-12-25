/* cflags: */
/* Same code as func_L01_00435A70 (catalogue fingerprint), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Display {
    u8 fields[0x150];
    s16 width;
    s16 height;
} Display;
extern Display display_settings;
extern s32 D_00222250;
extern void gs_set_register_cached(s32, s32, s32, s32);
extern void draw_screen_rect(s32, s32, s32, s32, u64);

/* Draws a full-screen rectangle of color 0x80808080 with GS register 0x42 set to 0x48 (additive
   blending), which brightens the screen. */
void screen_brighten_draw_mp(void) {
    gs_set_register_cached((s32)&D_00222250, 0x42, 0x48, 0);
    draw_screen_rect(0, display_settings.height, 0, display_settings.width, (s32)0x80808080);
}
