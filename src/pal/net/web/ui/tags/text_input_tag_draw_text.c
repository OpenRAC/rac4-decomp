/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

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
    s32 x2C, x30;
    u8 pad34[0x4C];
    Draw **resource;
    u8 pad84[0x1C];
    s32 xA0;
    u8 padA4[0xC];
    EditorOps *ops;
    u8 padB4[0x210];
    s32 x2C4;
    u8 pad2C8[0x14];
    s32 start, end;
    u8 pad2E4[0x210];
    s32 blink, visible, x4FC, x500, x504, x508;
};

extern char D_0019D520[];
extern u32 D_0016E634;
extern s32 func_01EF3DF4(void *);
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

    if (!func_01EF3DF4(tag))
        return;
    drawer = *tag->resource;
    if (!drawer)
        assert_fail(D_0019D520, 0x11E);
    if (!tag->owner)
        assert_fail(D_0019D520, 0x11F);
    if (tag->ops->active(tag)) {
        b = tag->x500;
        a = tag->x504;
        c = tag->x508;
    } else {
        b = tag->x30;
        a = tag->x2C;
        c = tag->x4FC;
    }
    line = buffer;
    libc_memset(line, 0, sizeof(buffer));
    libc_memcpy(line, text + tag->start, tag->end - tag->start);
    drawer->ops->draw(drawer, tag->id, tag->x, tag->y, tag->z, tag->width, tag->height, a, b, c,
                    tag->enabled, line, libc_strlen(line), tag->x2C4, tag->xA0);
    if (tag->ops->focused(tag) && tag->enabled) {
        if (tag->blink) {
            if (D_0016E634 % 30 == 0)
                tag->visible = !tag->visible;
            D_0016E634++;
            text_input_tag_draw_cursor(tag, drawer, tag->visible);
        } else {
            text_input_tag_draw_cursor(tag, drawer, 1);
        }
    }
}
