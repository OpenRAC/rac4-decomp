#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern void ui_list_get_selected_rect(void *, f32 *, f32 *, f32 *, f32 *);
extern void ui_box_set_rect(s32, s32, s32, f32, f32, f32, f32);
extern char picture_list_screens[];
/* Refresh the current entry rectangle and clear its pending bit. */
void picture_list_update_highlight(void)
{
    f32 a, b, c, d;
    s32 i = gui_context_current();
    char *p = picture_list_screens + i * 0x15c;
    ui_list_get_selected_rect(p + 0xf0, &a, &b, &c, &d);
    ui_box_set_rect(i, 0, 0, a, b, c, d);
    *(s32 *)(p + 8) &= ~4;
}
