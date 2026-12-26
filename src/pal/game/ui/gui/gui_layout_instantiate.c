#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 **entries[8];
} Slots;

typedef struct Manager {
    void *unknown0;
    Slots *table;
} Manager;

extern Manager gui_manager[];
extern s32 gui_id_base_next(void);
extern s32 gui_context_current(void);
extern s32 gui_context_select(s32 a);
extern void *gui_manager_init_ntsc(void);
extern s32 gui_page_get_resource(u8 **a0);
extern s32 gui_layout_build_screen(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/* Builds layout screen a1 from the current page of context a2 (the current context when
   negative), with element ids offset from *a0, which gets a new id base when zero; the previous
   context is restored. */
void gui_layout_instantiate(s32 *slot, s32 arg1, s32 player)
{
    s32 previous;
    Manager *manager;
    u32 index;
    u8 **entry;

    if (*slot == 0)
        *slot = gui_id_base_next();
    if (player < 0)
        player = gui_context_current();
    previous = gui_context_current();
    gui_context_select(player);
    if (gui_manager->table != 0)
        manager = gui_manager;
    else
        manager = gui_manager_init_ntsc();
    index = gui_context_current();
    if (manager->table != 0 && index < 8)
        entry = manager->table->entries[index];
    else
        entry = 0;
    gui_layout_build_screen(gui_page_get_resource(entry), 0, arg1, 0, 0, *slot);
    gui_context_select(previous);
}
