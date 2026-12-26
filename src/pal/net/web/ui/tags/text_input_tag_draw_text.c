/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Draw Draw;
typedef struct Editor Editor;

typedef struct {
    u8 pad0[0x18];
    void (*draw)(Draw *, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, char *, s32, s32, s32);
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
    u8 padB4[0x210];
    s32 font_size;
    u8 pad2C8[0x14];
    s32 start, end;
    u8 pad2E4[0x210];
    s32 blink, visible, text_color, highlight_fill_color, highlight_line_color, highlight_text_color;
};

extern char str_text_input_tag_cpp[];
extern u32 text_input_blink_counter;
extern s32 ui_widget_is_visible(void *);
extern void assert_fail(char *, s32);
extern void libc_memset(void *, s32, s32);
extern void libc_memcpy(void *, const void *, s32);
extern s32 libc_strlen(char *);
extern void text_input_tag_draw_cursor(Editor *, Draw *, s32);

/* Draw the current slice of text and update the cursor blink. */
void text_input_tag_draw_text(Editor *tag, const char *text)
{
    char buffer[128];
    char *line;
    Draw *drawer;
    s32 a, b, c;

    if (!ui_widget_is_visible(tag))
        return;
    drawer = *tag->resource;
    if (!drawer)
        assert_fail(str_text_input_tag_cpp, 0x11E);
    if (!tag->owner)
        assert_fail(str_text_input_tag_cpp, 0x11F);
    if (tag->ops->active(tag)) {
        b = tag->highlight_fill_color;
        a = tag->highlight_line_color;
        c = tag->highlight_text_color;
    } else {
        b = tag->fill_color;
        a = tag->line_color;
        c = tag->text_color;
    }
    line = buffer;
    libc_memset(line, 0, sizeof(buffer));
    libc_memcpy(line, text + tag->start, tag->end - tag->start);
    drawer->ops->draw(drawer, tag->id, tag->x, tag->y, tag->z, tag->width, tag->height, a, b, c,
                    tag->enabled, line, libc_strlen(line), tag->font_size, tag->style_class);
    if (tag->ops->focused(tag) && tag->enabled) {
        if (tag->blink) {
            if (text_input_blink_counter % 30 == 0)
                tag->visible = !tag->visible;
            text_input_blink_counter++;
            text_input_tag_draw_cursor(tag, drawer, tag->visible);
        } else {
            text_input_tag_draw_cursor(tag, drawer, 1);
        }
    }
}
