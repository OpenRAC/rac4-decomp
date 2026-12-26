/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"

typedef struct UiListRow {
    u8 pad0[0x10];
    f32 f10;
    u8 pad14[4];
} UiListRow;

typedef struct UiList {
    u8 pad0[0x34];
    UiListRow *rows;
    u8 pad38[8];
    f32 f40;
    u8 pad44[0xC];
    s32 row_count;
    s32 selected_row;
    s32 f58;
    f32 scroll_target;
} UiList;

void ui_list_set_items(UiList *p, f32 *a, f32 *b, f32 *c, f32 *d, s32 mode);

/* Calls `ui_list_set_items` for its fourth output h, then sets p->f5C to the larger of min(-(p->f40 - h), 0)
 * and min(h * 0.5 + the f10 of row p->f54, 0); 0 when p has no rows. */
void ui_list_update_scroll_target(UiList *p)
{
    f32 a;
    f32 b;
    f32 lo;
    f32 h;

    if (p->row_count != 0) {
        ui_list_set_items(p, &a, &a, &a, &b, 0);
        h = b;
        lo = p->f40 - h;
        h *= 0.5f;
        h += p->rows[p->selected_row].f10;
        lo = -lo;
        lo = (lo < 0.0f) ? lo : 0.0f;
        h = (h < 0.0f) ? h : 0.0f;
        p->scroll_target = (lo > h) ? lo : h;
    } else {
        p->scroll_target = 0.0f;
    }
}
