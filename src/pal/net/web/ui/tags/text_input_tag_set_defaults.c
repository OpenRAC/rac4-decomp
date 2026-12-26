/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct TextInputTag {
    u8 pad0[0x10];
    s32 is_selectable;
    u8 pad14[0x24 - 0x14];
    f32 width;
    u8 pad28[0x2C - 0x28];
    s32 line_color;
    s32 fill_color;
    u8 pad34[0x38 - 0x34];
    char tag_name[0x40];
    u8 pad78[0x98 - 0x78];
    s32 f98;
    u8 pad9C[0x2B8 - 0x9C];
    s32 f2B8;
    s32 f2BC;
    u8 pad2C0[0x2C4 - 0x2C0];
    s32 font_size;
    s32 f2C8;
    s32 f2CC;
    s32 f2D0;
    s32 f2D4;
    s32 f2D8;
    u8 pad2DC[0x4E4 - 0x2DC];
    f32 max_text_width;
    f32 f4E8;
    s32 f4EC;
    s32 f4F0;
    s32 cursor_blinks;
    s32 is_cursor_visible;
    s32 text_color;
    s32 highlight_fill_color;
    s32 highlight_line_color;
    s32 highlight_text_color;
    s32 f50C;
    s32 f510;
} TextInputTag;

extern char *web_copy_string(char *dst, char *src, u32 size);
extern void text_input_tag_clear_text(u8 *p);
extern char str_text_input_tag[];

/* Sets a text input tag's defaults: tag name, empty value, colors and sizes. */
void text_input_tag_set_defaults(TextInputTag *p)
{
    web_copy_string(p->tag_name, str_text_input_tag, 0x40);
    text_input_tag_clear_text((u8 *)p);
    p->f2BC = 0;
    p->f4E8 = 1.0f;
    p->font_size = 14;
    p->f2D0 = 0;
    p->f2D4 = 0;
    p->f2D8 = 0;
    p->f2C8 = -1;
    p->f2CC = -1;
    p->f4EC = 0;
    p->f4F0 = 0;
    p->cursor_blinks = 1;
    p->is_cursor_visible = 1;
    p->fill_color = 0xFF000000;
    p->line_color = -1;
    p->highlight_line_color = 0xFFFFFF00;
    p->f98 = 0;
    p->f2B8 = 1;
    p->f50C = 0;
    p->text_color = -1;
    p->highlight_fill_color = 0xFF000000;
    p->highlight_text_color = -0x100;
    p->max_text_width = p->width - 10.0f;
    p->is_selectable = 1;
    p->f510 = 0;
}
