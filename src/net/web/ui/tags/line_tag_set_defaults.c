/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct LineTag {
    u8 pad0[0x18];
    f32 x;
    f32 y;
    u8 pad20[0xC];
    s32 line_color;
    u8 pad30[0x84];
    f32 end_x;
    f32 end_y;
    f32 thickness;
} LineTag;

void web_copy_string(void *, s32 *, s32);
extern s32 str_line_tag[];

/* Sets a widget's default name and copies two layout values, with a scale of 2 and a color of
   -1. */
void line_tag_set_defaults(LineTag *widget)
{
    web_copy_string((u8 *)widget + 0x38, str_line_tag, 0x40);
    widget->end_x = widget->x;
    widget->end_y = widget->y;
    widget->thickness = 2.0f;
    widget->line_color = -1;
}
