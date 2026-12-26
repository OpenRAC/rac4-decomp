#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct Display {
    u8 fields[0x150];
    s16 width;
    s16 height;
} Display;

extern Display display_settings;
extern char *viewport_get_record(s32 index);

/* Writes the pixel rectangle of a viewport: its four fractions of the display width and height. */
void viewport_get_rect(s32 view, s32 *left, s32 *top, s32 *right, s32 *bottom)
{
    f32 *rectangle = (f32 *)viewport_get_record(view);

    *left = (s32)((f32)display_settings.width * rectangle[0]);
    *top = (s32)((f32)display_settings.height * rectangle[2]);
    *right = (s32)((f32)display_settings.width * rectangle[1]);
    *bottom = (s32)((f32)display_settings.height * rectangle[3]);
}
