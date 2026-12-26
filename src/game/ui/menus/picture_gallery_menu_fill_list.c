#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern void ui_list_clear_rows(void *);
extern void ui_list_insert_row(void *, s32 *, s32);
extern s32 picture_gallery_menu_rows[];
extern char picture_gallery_menus[];
/* Rebuild 34 indexed items and clear the pending initialization bit. */
void picture_gallery_menu_fill_list(void)
{
    s32 i = 0;
    s32 *q;
    char *p = picture_gallery_menus + gui_context_current() * 0x3AC;
    ui_list_clear_rows(p + 0x340);
    q = picture_gallery_menu_rows;
    do {
        ui_list_insert_row(p + 0x340, q, -1);
        *q = i;
        i++;
        q++;
    } while (i < 34);
    *(s32 *)(p + 8) &= ~1;
}
