#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 pad;
    void *table;
} Manager;
extern Manager gui_manager[];
extern s32 hud_hidden[];
extern s32 pending_game_state;
u8 gui_show_page_blocked = 0;
extern Manager *gui_manager_init(void);
extern s32 gui_manager_select_page(Manager *, s32);
extern void gui_manager_draw(Manager *);
static inline Manager *manager(void)
{
    Manager *p = gui_manager;
    if (p->table)
        return p;
    return gui_manager_init();
}
/* Selects GUI page index and draws the GUI manager, unless one of three global conditions blocks
   it. */
void gui_show_page(s32 page_index)
{
    if (!hud_hidden[0] && pending_game_state != 3 && !gui_show_page_blocked) {
        gui_manager_select_page(manager(), page_index);
        gui_manager_draw(manager());
    }
}
