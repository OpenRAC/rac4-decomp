/* cflags: @ee296 -Os -G0 -fno-gcse -falign-jumps=1 -falign-loops=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s16 start;
    s16 end;
    s32 f4;
    s32 f8;
} TextAreaLine;

typedef struct WebRenderer WebRenderer;
struct WebRenderer {
    struct {
        u8 pad0[0x10];
        void (*draw)(WebRenderer *, s32, s32, char *, s32, s32, s32, s32, f32, f32);
    } *vt;
};

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x10];
    f32 x;
    f32 y;
    u8 pad20[0x94];
    char *text;
    u8 padB8[0x38];
    s32 first_visible_line;
    u8 padF4[8];
    s32 visible_line_count;
    u8 pad100[0x18];
    TextAreaLine *lines;
    u8 pad11C[0x28];
    s32 f144;
    u8 pad148[0x1C];
    f32 line_height;
    u8 pad168[4];
    f32 text_offset_x;
    f32 text_offset_y;
} TextAreaTag;

extern char str_text_area_tag_cpp[];

extern void assert_fail(char *, s32);
extern void *libc_memset(void *, s32, s32);
extern void *libc_memcpy(void *, void *, s32);

/* Draws the visible lines of a text area, stopping at the first unused line. */
void text_area_tag_draw_lines(TextAreaTag *tag, WebRenderer *drawer) {
    char buf[0x80];
    s32 i;
    u32 len;
    s32 base;
    s32 sentinel;
    TextAreaLine *spans;

    i = 0;
    if (i >= tag->visible_line_count) return;
    base = tag->first_visible_line;
    sentinel = -1;
    spans = tag->lines;
    goto check;
    do {
        len = tag->lines[tag->first_visible_line + i].end - tag->lines[tag->first_visible_line + i].start;
        if (len >= 0x80) {
            assert_fail(str_text_area_tag_cpp, 0x55B);
        }
        if ((s32)len > 0) {
            libc_memset(buf, 0, 0x80);
            libc_memcpy(buf, tag->text + tag->lines[tag->first_visible_line + i].start, len);
            buf[len] = 0;
            {
                f32 y = tag->y + i * tag->line_height + tag->text_offset_y;
                f32 x = tag->x + tag->text_offset_x;
                drawer->vt->draw(drawer, tag->f4, tag->lines[tag->first_visible_line + i].f8, buf, len, tag->f144, 0, 0,
                              x, y);
            }
        }
        i++;
        if (i >= tag->visible_line_count) break;
        base = tag->first_visible_line;
        sentinel = -1;
        spans = tag->lines;
        base += i;
check:
        ;
    } while (spans[base].start != sentinel);
}
