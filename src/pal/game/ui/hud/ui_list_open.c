#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 f0;
    char p1[11];
} Entry;

typedef struct {
    char p0[0x24];
    u8 f24;
    char p25[7];
    s32 f2C;
    s32 f30;
    char p34[8];
    Entry *f3C;
    s32 f40;
    char p44[0x1BC];
} Record;

extern Record ui_lists[];
extern void ui_list_layout(s32);
extern void ui_window_attach_pal(s32, s32, s32);
extern void ui_box_attach_before(s32, s32, s32, s32, s32);
extern void ui_list_highlight_selection(void);
extern void ui_list_get_rect(s32, f32 *, f32 *, f32 *, f32 *);
extern void ui_window_set_rect(s32, s32, f32, f32, f32, f32);
extern void ui_windows_set_count(s32, s32);
extern void ui_boxes_set_count(s32, s32);

/* Opens the list widget of a player if closed: picks a selectable row, lays the list out and
   attaches a window and box to it. */
void ui_list_open(s32 index, s32 value)
{
    Record *p;
    s32 id;
    s32 i;
    f32 values[4];

    p = &ui_lists[index];
    if (p->f24 != 0) {
        return;
    }
    p->f24 = 1;
    p->f40 = value;
    if (p->f3C[p->f2C].f0 == 0) {
        for (i = 0; i < p->f30; i++) {
            if (p->f3C[i].f0 != 0) {
                p->f2C = i;
                break;
            }
        }
    }
    ui_list_layout(index);
    id = (index << 6) + 0x140002;
    ui_window_attach_pal(index, 0, id);
    ui_box_attach_before(index, 0, id, (index << 6) + 0x140003, 0);
    ui_list_highlight_selection();
    ui_list_get_rect(index, &values[0], &values[1], &values[2], &values[3]);
    ui_window_set_rect(index, 0, values[0], values[1], values[2], values[3]);
    ui_windows_set_count(index, 1);
    ui_boxes_set_count(index, 1);
}
