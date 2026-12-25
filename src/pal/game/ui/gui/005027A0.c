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
extern s32 gui_context_current(void);
extern s32 gui_context_select(s32 a);
extern void *func_005010E0(void);
extern s32 func_004FF8E0(u8 **a0);
extern s32 func_00503EE0(void *context, u32 id, f32 time);

/* In context arg1 (the current one when negative), sets the animation of element *arg0 to frame
   arg2, then restores the context. Does nothing when the id is zero. */
void func_005027A0(s32 *slot, s32 player, f32 time)
{
    s32 previous;
    Manager *manager;
    u32 index;
    u8 **entry;

    if (*slot == 0)
        return;
    if (player < 0)
        player = gui_context_current();
    previous = gui_context_current();
    gui_context_select(player);
    if (gui_manager->table != 0)
        manager = gui_manager;
    else
        manager = func_005010E0();
    index = gui_context_current();
    if (manager->table != 0 && index < 8)
        entry = manager->table->entries[index];
    else
        entry = 0;
    func_00503EE0((void *)func_004FF8E0(entry), *slot, time);
    gui_context_select(previous);
}
