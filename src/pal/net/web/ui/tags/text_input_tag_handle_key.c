/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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

extern char str_text_input_tag_cpp[];
extern s32 libc_strlen(const char *);
extern Context *web_get_manager(void);
extern void web_manager_dispatch_event(Context *, s32, Editor *);
extern s32 utf8_delete_char(char *, s32);
extern s32 utf8_delete_prev_char(char *, s32);
extern s32 utf8_prev_char_offset(char *, s32);
extern s32 utf8_next_char_offset(char *, s32);
extern void text_input_tag_scroll_text_right_to_fill_window(Editor *);
extern void text_input_tag_scroll_window_to_fit(Editor *);
extern void assert_fail(char *, s32);
extern s32 ui_focus_move(void *, u8 *, void **, s32, s32);

/* Move the cursor and keep the visible substring within the editor width. */
void text_input_tag_handle_key(Editor *s, u8 key)
{
    char *text = s->text;
    s32 length = libc_strlen(text);
    u8 *input = s->resources->input;
    void **draw = s->resources->draw;
    Page *page;
    f32 width;

    switch (key) {
    case 0x88:
        web_manager_dispatch_event(web_get_manager(), 10, s);
        s->cursor = utf8_delete_char(text, s->cursor);
        page = web_get_manager()->page;
        if (!page->active)
            page = web_get_manager()->fallback;
        if (!draw)
            assert_fail(str_text_input_tag_cpp, 0x187);
        ui_focus_move(s, input, draw, s->id, (s32)page);
        break;
    case 0x89:
        s->cursor = utf8_delete_prev_char(text, s->cursor);
        text_input_tag_scroll_text_right_to_fill_window(s);
        break;
    case 0x87:
        s->cursor = utf8_delete_char(text, s->cursor);
        text_input_tag_scroll_window_to_fit(s);
        break;
    case 0x83:
        s->cursor = utf8_prev_char_offset(text, s->cursor);
        text_input_tag_scroll_text_right_to_fill_window(s);
        break;
    case 0x84:
        s->cursor = utf8_next_char_offset(text, s->cursor);
        text_input_tag_scroll_window_to_fit(s);
        break;
    case 0x81:
    case 0x82:
        page = web_get_manager()->page;
        if (!page->active)
            page = web_get_manager()->fallback;
        if (!draw)
            assert_fail(str_text_input_tag_cpp, 0x1C0);
        ui_focus_move(s, input, draw, s->id, (s32)page);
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
