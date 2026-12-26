/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Editor Editor;
typedef struct Draw Draw;

typedef struct {
    u8 pad0[0x48];
    void (*draw)(Draw *, s32, s32, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, f32, s32, s32, s32);
} DrawOps;

struct Draw {
    DrawOps *ops;
};

typedef struct {
    u8 pad0[0x20];
    s32 (*active)(Editor *);
    u8 pad24[8];
    s32 (*focused)(Editor *);
} EditorOps;

struct Editor {
    void *owner;
    s32 id, enabled;
    u8 padC[0xC];
    f32 x, y, z, width, height;
    s32 line_color, fill_color;
    u8 pad34[0x4C];
    Draw **resource;
    u8 pad84[0x1C];
    s32 style_class;
    u8 padA4[0xC];
    EditorOps *ops;
    s32 text;
    u8 padB8[0x64];
    s32 x11C, x120, cursor_blinks, is_cursor_visible, text_color, highlight_fill_color, highlight_line_color, highlight_text_color;
    u8 pad13C[0x1C];
    f32 x158, x15C, x160;
};

extern char str_text_area_tag_cpp[];
extern u32 text_area_blink_counter;
extern s32 ui_widget_is_visible(void *);
extern void assert_fail(char *, s32);
extern void text_area_tag_draw_lines(Editor *, Draw *);
extern void text_area_tag_draw_cursor(Editor *, Draw *, s32);
extern void text_area_tag_update_scroll_info(Editor *);

/* Draw the text box and blink its cursor. */
void text_area_tag_draw(Editor *tag)
{
    Draw *drawer;
    char text[16]; /* never used, but the disc keeps room for it in the frame */
    s32 a, b, c;

    if (ui_widget_is_visible(tag)) {
        drawer = *tag->resource;
        if (!drawer)
            assert_fail(str_text_area_tag_cpp, 0x182);
        if (!tag->owner || !tag->text)
            assert_fail(str_text_area_tag_cpp, 0x183);
        if (tag->ops->active(tag)) {
            a = tag->highlight_fill_color;
            b = tag->highlight_line_color;
            c = tag->highlight_text_color;
        } else {
            a = tag->fill_color;
            b = tag->line_color;
            c = tag->text_color;
        }
        drawer->ops->draw(drawer, tag->id, b, a, c, tag->x, tag->y, tag->z, tag->width, tag->height, tag->enabled,
                        tag->x158, tag->x15C, tag->x160, tag->style_class, tag->x11C, tag->x120);
        text_area_tag_draw_lines(tag, drawer);
        if (tag->ops->focused(tag)) {
            if (tag->cursor_blinks) {
                if (text_area_blink_counter % 30 == 0)
                    tag->is_cursor_visible = !tag->is_cursor_visible;
                text_area_blink_counter++;
                if (tag->enabled)
                    text_area_tag_draw_cursor(tag, drawer, tag->is_cursor_visible);
            } else if (tag->enabled) {
                text_area_tag_draw_cursor(tag, drawer, 1);
            }
        }
        text_area_tag_update_scroll_info(tag);
    }
    if (*(s32 *)((u8 *)tag + 0xD4) < 0)
        assert_fail(str_text_area_tag_cpp, 0x1C8);
}
