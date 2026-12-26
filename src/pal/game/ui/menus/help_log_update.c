#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 gui_context_current_pal(void);
extern void gui_id_base_clear(void *);
extern void help_log_handle_input(void);
extern void help_log_clear_dirty_bit1(void), help_log_show_message(void), help_log_update_highlight(void);
extern s32 ui_list_update(void *);
typedef struct Type1 {
    s32 f0, f4, f8;
    char pad[0x9D4];
} Type1;
extern Type1 help_log_screens[];

/* Process pending state changes and refresh the current slot's menu. */
void help_log_update(void *descriptor)
{
    Type1 *p = help_log_screens + gui_context_current_pal();
    switch (p->f0) {
    case 1:
        p->f0 = 0;
        break;
    case 2:
        gui_id_base_clear(descriptor);
        break;
    case 0:
        help_log_handle_input();
        break;
    }
    if (p->f8 & 1)
        help_log_clear_dirty_bit1();
    if (p->f8 & 2)
        help_log_show_message();
    ui_list_update((char *)p + 0x974);
    if (p->f8 & 4)
        help_log_update_highlight();
}
