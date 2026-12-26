/* cflags: @divpad */
#include "common.h"
#include "names/game.h"

typedef struct UiListRow {
    u8 pad0[4];
    s32 element;
    u8 pad8[4];
    u8 is_dirty;
    u8 padD[3];
    f32 offset;
    u8 pad14[4];
} UiListRow;

typedef struct UiList UiList;
struct UiList {
    u8 pad0[0x2C];
    s32 element;
    u8 pad30[4];
    UiListRow *rows;
    void (*draw_row)(UiList *, UiListRow *, s32);
    u8 pad3C[4];
    f32 content_height;
    u8 pad44[0xC];
    s32 row_count;
    u8 pad54[4];
    s32 update_flags;
    f32 scroll_target;
    f32 scroll;
    s32 first_visible_row;
    s32 last_visible_row;
};

s32 ui_anim_update(UiList *p);
s32 gui_element_get_size(s32 handle, float *a, float *b);
s32 gui_element_set_rect_corners(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
void ui_list_layout_rows(UiList *p);
void ui_list_update_scroll_target(UiList *p);
f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
void ui_anim_get_rect(UiList *p, f32 *a, f32 *b, f32 *c, f32 *d, s32 mode);
s32 gui_element_set_position(s32 handle, f32 a, f32 b);
void ui_list_row_get_size(UiList *arg0, s32 arg1, f32 *arg2, f32 *arg3);

/* Updates a scrolling list for a frame: lays out and eases the scroll, places the scroll bar and
   visible rows, and redraws dirty ones. Returns nonzero when anything changed. */
s32 ui_list_update(UiList *p)
{
    f32 x;
    f32 y;
    f32 a;
    f32 b;
    f32 c;
    f32 size;
    f32 lo;
    f32 hi;
    f32 left;
    f32 pos;
    f32 top;
    s32 changed;
    s32 i;
    s32 j;

    if (ui_anim_update(p) != 0) {
        gui_element_get_size(p->element, &x, &y);
        gui_element_set_rect_corners(p->element + 2, 0.0f, 0.0f, x, y);
    }
    if (p->update_flags & 1) {
        ui_list_layout_rows(p);
    }
    if (p->update_flags & 2) {
        ui_list_update_scroll_target(p);
    }
    changed = p->update_flags != 0;
    p->update_flags = 0;
    if (math_approach_fraction(&p->scroll, p->scroll_target, 0.2f, 0.001f) != 0.0f || changed) {
        ui_anim_get_rect(p, &a, &a, &b, &c, 0);
        p->last_visible_row = -1;
        p->first_visible_row = p->row_count;
        hi = c;
        if (p->content_height <= hi) {
            lo = 0.0f;
        } else {
            lo = (-p->scroll / p->content_height) * hi;
            hi = hi - ((p->content_height - hi + p->scroll) / p->content_height) * hi;
        }
        left = b + 0.00390625f;
        gui_element_set_rect_corners(p->element + 1, left, lo, left + 0.01953125f, hi);
        b *= 0.5f;
        for (j = 0; j < p->row_count; j++) {
            pos = p->scroll;
            pos -= p->rows[j].offset;
            gui_element_set_position(p->rows[j].element, b, pos);
            ui_list_row_get_size(p, j, &a, &size);
            size *= 0.5f;
            top = pos - size;
            pos = pos + size;
            if ((0.0f <= pos && pos < c) || (0.0f < top && top <= c)) {
                p->first_visible_row = j < p->first_visible_row ? j : p->first_visible_row;
                p->last_visible_row = p->last_visible_row < j ? j : p->last_visible_row;
            }
            p->rows[j].is_dirty = 1;
        }
        changed = 1;
    }
    if (p->draw_row != NULL) {
        for (i = p->first_visible_row; i <= p->last_visible_row; i++) {
            if (p->rows[i].is_dirty) {
                changed = 1;
                p->draw_row(p, &p->rows[i], i);
                p->rows[i].is_dirty = 0;
            }
        }
    }
    return changed;
}
