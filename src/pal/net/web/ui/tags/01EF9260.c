/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "network_string.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern char str_text_area_tag_2[];
extern void text_area_tag_reset_cursor(u8 *layout);

typedef struct {
    u8 pad00[0x2C];
    s32 line_color;
    u32 fill_color;
    u8 pad34[0x4];
    char name[64];
    u8 pad78[0x20];
    s32 default_text;
    u8 pad9C[0x18];
    s32 text;
    s32 capacity;
    s32 max_lines;
    u8 padC0[0x40];
    s32 visible_lines;
    u8 pad104[0x20];
    s32 blink_cursor;
    s32 cursor_visible;
    s32 text_color;
    u32 highlight_fill_color;
    s32 highlight_line_color;
    s32 highlight_text_color;
    s32 editable;
    s32 href;
    s32 font_size;
    s32 f148;
    s32 f14C;
    s32 f150;
    s32 f154;
    f32 scroll_width;
    s32 scroll_height;
    s32 f160;
    f32 line_spacing;
    s32 f168;
    s32 left_padding;
    s32 top_padding;
    s32 f174;
    s32 f178;
    s32 form;
    s32 f180;
    s32 submit_as_encrypted;
    s32 required_for_post;
    s32 multi_color;
    s32 f190;
} TextPanel;

/* Initialize the panel name, dimensions, colors and cursor defaults. */
void func_01EF9260__pal(TextPanel *panel)
{
    web_copy_string(panel->name, str_text_area_tag_2, sizeof(panel->name));
    panel->capacity = 0x3000;
    panel->blink_cursor = 1;
    panel->cursor_visible = 1;
    panel->fill_color = 0xFF000000;
    panel->line_color = -1;
    panel->text_color = -1;
    panel->highlight_line_color = -256;
    panel->f148 = -1;
    panel->scroll_width = 15.0f;
    panel->max_lines = 300;
    panel->highlight_fill_color = 0xFF000000;
    panel->highlight_text_color = -256;
    panel->editable = 1;
    panel->font_size = 14;
    panel->f14C = -1;
    panel->line_spacing = 15.0f;
    panel->visible_lines = 2;
    panel->text = 0;
    panel->href = 0;
    panel->f150 = 0;
    panel->scroll_height = 0;
    panel->f154 = 0;
    panel->f160 = 0;
    panel->left_padding = 0;
    panel->top_padding = 0;
    panel->f168 = 0;
    panel->f174 = 0;
    panel->f178 = 0;
    panel->default_text = 0;
    panel->form = 0;
    panel->f180 = 0;
    panel->submit_as_encrypted = 0;
    panel->required_for_post = 0;
    panel->multi_color = 0;
    panel->f190 = 0;
    text_area_tag_reset_cursor((u8 *)panel);
}
