#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 pad;
    void *table;
} Manager;
extern Manager gui_manager[];
extern s32 D_0023F450[];
extern s32 pending_game_state;
u8 D_0021F554 = 0;
extern Manager *func_005010E0(void);
extern s32 gui_manager_select_page(Manager *, s32);
extern void gui_manager_draw(Manager *);
static inline Manager *manager(void)
{
    Manager *p = gui_manager;
    if (p->table)
        return p;
    return func_005010E0();
}
/* Selects GUI page index and draws the GUI manager, unless one of three global conditions blocks
   it. */
void func_00496A78(s32 page_index)
{
    if (!D_0023F450[0] && pending_game_state != 3 && !D_0021F554) {
        gui_manager_select_page(manager(), page_index);
        gui_manager_draw(manager());
    }
}
