/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct Editor Editor;
typedef struct {
    u8 pad0[0x7C];
    f32 (*measure)(Editor *, s32, s32);
} EditorOps;

typedef struct {
    void **draw;
    u8 *input;
} Resources;

struct Editor {
    s32 id;
    u8 pad4[0x7C];
    Resources *resources;
    u8 pad84[0x2C];
    EditorOps *ops;
    u8 padB4[4];
    char text[0x208];
    s32 cursor;
    u8 pad2C4[0x18];
    s32 start, end;
    u8 pad2E4[0x200];
    f32 width;
};

typedef struct {
    u8 pad00[0x3A30];
    s32 active;
} Page;

typedef struct {
    u8 pad00[0xA4];
    Page *page, *fallback;
} Context;

extern char D_0019D520[];
extern s32 libc_strlen(const char *);
extern Context *func_01EEE12C(void);
extern void func_01EEF814(Context *, s32, Editor *);
extern s32 utf8_delete_char(char *, s32);
extern s32 utf8_delete_prev_char(char *, s32);
extern s32 utf8_prev_char_offset(char *, s32);
extern s32 utf8_next_char_offset(char *, s32);
extern void text_input_tag_scroll_text_right_to_fill_window(Editor *);
extern void func_01EFC994(Editor *);
extern void assert_fail(char *, s32);
extern s32 func_01EF4188(void *, u8 *, void **, s32, s32);

/* Move the cursor and keep the visible substring within the editor width. */
void func_01EFC000__pal(Editor *s, u8 key)
{
    char *text = s->text;
    s32 length = libc_strlen(text);
    u8 *input = s->resources->input;
    void **draw = s->resources->draw;
    Page *page;
    f32 width;

    switch (key) {
    case 0x88:
        func_01EEF814(func_01EEE12C(), 10, s);
        s->cursor = utf8_delete_char(text, s->cursor);
        page = func_01EEE12C()->page;
        if (!page->active)
            page = func_01EEE12C()->fallback;
        if (!draw)
            assert_fail(D_0019D520, 0x187);
        func_01EF4188(s, input, draw, s->id, (s32)page);
        break;
    case 0x89:
        s->cursor = utf8_delete_prev_char(text, s->cursor);
        text_input_tag_scroll_text_right_to_fill_window(s);
        break;
    case 0x87:
        s->cursor = utf8_delete_char(text, s->cursor);
        func_01EFC994(s);
        break;
    case 0x83:
        s->cursor = utf8_prev_char_offset(text, s->cursor);
        text_input_tag_scroll_text_right_to_fill_window(s);
        break;
    case 0x84:
        s->cursor = utf8_next_char_offset(text, s->cursor);
        func_01EFC994(s);
        break;
    case 0x81:
    case 0x82:
        page = func_01EEE12C()->page;
        if (!page->active)
            page = func_01EEE12C()->fallback;
        if (!draw)
            assert_fail(D_0019D520, 0x1C0);
        func_01EF4188(s, input, draw, s->id, (s32)page);
        break;
    case 0x86:
        s->cursor = libc_strlen(text);
        s->start = s->cursor;
        s->end = s->cursor;
        do {
            s->start--;
            width = s->ops->measure(s, s->start, s->cursor);
        } while (width < s->width && s->start > 0);
        while (width > s->width) {
            s->start++;
            width = s->ops->measure(s, s->start, s->end);
        }
        break;
    case 0x85:
        s->cursor = 0;
        s->start = 0;
        s->end = 0;
        do {
            s->end++;
            width = s->ops->measure(s, 0, s->end);
        } while (width < s->width && s->end < length);
        while (width > s->width) {
            s->end--;
            width = s->ops->measure(s, 0, s->end);
        }
        break;
    }
    *input = 0;
}
