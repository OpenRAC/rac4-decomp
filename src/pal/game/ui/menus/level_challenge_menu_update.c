#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 gui_context_current_pal(void);
extern void gui_id_base_clear(void *);
extern void level_challenge_menu_handle_input(void);
extern void level_challenge_menu_clear_dirty_bit1(void), level_challenge_menu_show_details(void), level_challenge_menu_update_highlight(void);
extern s32 ui_list_update(void *);
typedef struct Type1 {
    s32 f0, f4, f8;
    char pad[0x1030];
} Type1;
extern Type1 challenge_menu_screens[];
/* Process pending state changes and refresh the current slot's menu. */
void level_challenge_menu_update(void *descriptor)
{
    Type1 *p = challenge_menu_screens + gui_context_current_pal();
    switch (p->f0) {
    case 1:
        p->f0 = 0;
        break;
    case 2:
        gui_id_base_clear(descriptor);
        break;
    case 0:
        level_challenge_menu_handle_input();
        break;
    }
    if (p->f8 & 1)
        level_challenge_menu_clear_dirty_bit1();
    if (p->f8 & 2)
        level_challenge_menu_show_details();
    ui_list_update((char *)p + 0xF90);
    if (p->f8 & 4)
        level_challenge_menu_update_highlight();
}
