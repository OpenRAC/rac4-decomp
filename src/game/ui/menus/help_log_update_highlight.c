#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 gui_context_current(void);
extern void ui_list_get_selected_rect(void *, f32 *, f32 *, f32 *, f32 *);
extern void ui_box_set_rect(s32, s32, s32, f32, f32, f32, f32);
extern char help_log_screens[];

/* Applies four values from the active record and clears flag four. */
void help_log_update_highlight(void)
{
    s32 i = gui_context_current();
    char *p = help_log_screens + i * 2528;
    f32 x0, x1, x2, x3;
    ui_list_get_selected_rect(p + 2420, &x0, &x1, &x2, &x3);
    ui_box_set_rect(i, 0, 0, x0, x1, x2, x3);
    *(s32 *)(p + 8) &= ~4;
}
