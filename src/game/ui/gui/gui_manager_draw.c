/* cflags: -G0 */
/* C adapted from rac3-decomp func_003E6F70 (NTSC-U func_003E6E28, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

extern void gui_draw_begin();
extern void gui_page_draw(s32);
extern void gui_draw_end(void);
typedef struct { s32 a[5]; s32 idx; } GuiPageStack;
typedef struct { s32 pad; GuiPageStack *data; } GuiManager;
/* Draws the manager's current page, if any, between the GUI draw setup and teardown. */
void gui_manager_draw(GuiManager *manager) {
    s32 page; gui_draw_begin(manager); page = manager->data->a[manager->data->idx]; if (page) gui_page_draw(page); gui_draw_end();
}
