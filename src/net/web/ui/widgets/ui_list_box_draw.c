/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBox ListBox;
typedef struct UiRenderer UiRenderer;
typedef struct {
    u8 pad0[0x5C];
    void (*draw_list_box)(UiRenderer *, s32, s32, s32, f32, f32, f32, f32, s32, s32, f32);
    void (*draw_list_row)(UiRenderer *, s32, s32, s32, s32, s32, s32, s32, s32);
} UiRendererVtable;
struct UiRenderer { UiRendererVtable *vtable; };
typedef struct { u8 pad0[0x60]; s32 (*get_top_row)(ListBox *); u8 pad64[0x10]; s32 (*get_selected)(ListBox *); } ListBoxVtable;
struct ListBox {
    s32 f0, widget_id, focused;
    u8 padC[0xC];
    f32 x, y, f20, width, height;
    s32 line_color, fill_color, f34;
    u8 pad38[0x48];
    UiRenderer **context;
    u8 pad84[0x1C];
    s32 style_class;
    u8 padA4[0xC];
    ListBoxVtable *vtable;
    s32 focused_fill_color, focused_line_color, fBC;
    s32 *items;
    s32 max_items, max_visible_rows, item_count;
    u8 padD0[0x10];
    s32 *row_ids;
};

extern char ui_list_box_file_name[];
extern void assert_fail(char *, s32);

static inline s32 first(ListBox *s) { return s->vtable->get_top_row(s); }
static inline s32 current(ListBox *s) { return s->vtable->get_selected(s); }

/* Draws the list box: first the box with its scroll share, then each visible row, flagging the
   selected one. */
void ui_list_box_draw(ListBox *list)
{
    UiRenderer *renderer = *list->context;
    s32 a;
    s32 b;
    f32 scroll_share;
    s32 count;
    s32 i;

    if (renderer == NULL) {
        assert_fail(ui_list_box_file_name, 0xB0);
    }
    a = list->line_color;
    b = list->fill_color;
    if (list->focused != 0) {
        a = list->focused_line_color;
        b = list->focused_fill_color;
    }
    scroll_share = 0.0f;
    if (list->item_count > 0) {
        f32 done = current(list) + 1.0f;
        f32 most = list->max_items;
        f32 have = list->item_count;
        most = most <= have ? most : have;
        scroll_share = done / most;
    }
    renderer->vtable->draw_list_box(renderer, list->widget_id, a, b, list->x, list->y, list->width, list->height, list->max_visible_rows, list->style_class, scroll_share);
    if (list->item_count > 0) {
        count = list->max_visible_rows < list->item_count ? list->max_visible_rows : list->item_count;
        for (i = 0; i < count; i++) {
            s32 last = i + first(list) == current(list);

            renderer->vtable->draw_list_row(renderer, list->row_ids[i + first(list)], list->f34, list->items[i + first(list)], i, last, list->line_color, list->fill_color, list->style_class);
        }
    }
}
