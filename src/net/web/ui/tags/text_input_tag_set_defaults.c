/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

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
void text_input_tag_set_defaults(TextInputTag *tag)
{
    web_copy_string(tag->tag_name, str_text_input_tag, 0x40);
    text_input_tag_clear_text((u8 *)tag);
    tag->f2BC = 0;
    tag->f4E8 = 1.0f;
    tag->font_size = 0xE;
    tag->f2D0 = 0;
    tag->f2D4 = 0;
    tag->f2D8 = 0;
    tag->f2C8 = -1;
    tag->f2CC = -1;
    tag->f4EC = 0;
    tag->f4F0 = 0;
    tag->cursor_blinks = 1;
    tag->is_cursor_visible = 1;
    tag->fill_color = 0xFF000000;
    tag->line_color = -1;
    tag->highlight_line_color = 0xFFFFFF00;
    tag->f98 = 0;
    tag->f2B8 = 1;
    tag->f50C = 0;
    tag->text_color = -1;
    tag->highlight_fill_color = 0xFF000000;
    tag->highlight_text_color = 0xFFFFFF00;
    tag->max_text_width = tag->width - 10.0f;
    tag->is_selectable = 1;
    tag->f510 = 0;
}
