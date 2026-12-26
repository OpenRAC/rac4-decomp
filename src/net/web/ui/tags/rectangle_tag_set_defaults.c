/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -Wa,-G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct RectangleTag {
    u8 pad0[0xA0];
    s32 style_class;
    u8 padA4[0x10];
    f32 fB4;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
} RectangleTag;

void web_copy_string(void *, s32 *, s32);
extern s32 str_rectangle_tag[];

/* Sets a widget's default name and values, among them a limit of 100000 and a mode of 2. */
void rectangle_tag_set_defaults(RectangleTag *widget)
{
    web_copy_string((u8 *)widget + 0x38, str_rectangle_tag, 0x40);
    widget->fB4 = 100000.0f;
    widget->fB8 = 2;
    widget->fBC = 0;
    widget->style_class = 0;
    widget->fC0 = 0;
    widget->fC4 = 0;
    widget->fC8 = 0;
    widget->fCC = 0;
}
