#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern void ui_list_clear_rows(void *);
extern void ui_list_insert_row(void *, s32 *, s32);
extern s32 small_gallery_menu_rows[];
extern char small_gallery_menus[];
/* Rebuild seven indexed items and clear the pending initialization bit. */
void small_gallery_menu_fill_list(void)
{
    s32 i = 0;
    s32 *q;
    char *p = small_gallery_menus + gui_context_current() * 0x124;
    ui_list_clear_rows(p + 0xb4);
    q = small_gallery_menu_rows;
    do {
        ui_list_insert_row(p + 0xb4, q, -1);
        *q = i;
        i++;
        q++;
    } while (i < 7);
    *(s32 *)(p + 8) &= ~1;
}
