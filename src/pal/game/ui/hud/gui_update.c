#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u32 field00;
    u32 field04;
    u32 field08;
} State;

typedef struct Manager {
    void *unknown0;
    u8 *table;
} Manager;

extern Manager gui_manager[];
extern void gui_event_init(State *state, u32 value, u32 low, u32 high, u32 extra);
extern void *gui_manager_init_ntsc(void);
extern s32 gui_page_event_queue(s32 *arg0);
extern s32 gui_event_queue_push(void *p, State *entry);
extern s32 gui_context_select(s32 a);
extern void gui_manager_update(Manager *manager);
extern s32 gui_page_element_sweep_ntsc(s32 arg0);
extern s32 gui_sweep_step(void *s, s32 n);

u8 D_0021F5CD = 0;
u8 gui_update_event_pending = 0;
u32 D_0021F5D0 = 0;

static inline Manager *get_manager(void)
{
    Manager *manager = gui_manager;
    if (manager->table) {
        return manager;
    }
    return gui_manager_init_ntsc();
}

/* Unless D_0021F5CD is set: posts the pending `gui_update_event_pending` state to the current ring, then updates the manager. */
void gui_update(s32 context)
{
    State state;
    Manager *manager;
    u8 *table;

    if (D_0021F5CD == 0) {
        if (gui_update_event_pending != 0) {
            gui_update_event_pending = 0;
            gui_event_init(&state, 0, 1, D_0021F5D0, 0);
            manager = get_manager();
            table = manager->table;
            gui_event_queue_push((void *)gui_page_event_queue(table != NULL ? *(s32 **)(table + (*(s32 *)(table + 0x14) << 2)) : NULL), &state);
        }
        gui_context_select(context);
        gui_manager_update(get_manager());
        gui_sweep_step((void *)gui_page_element_sweep_ntsc(0), 0x14);
    }
}
