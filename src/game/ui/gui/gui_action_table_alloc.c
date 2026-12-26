#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct Manager Manager;
typedef struct {
    void *pad[2];
    void *(*allocate)(Manager *, s32);
} VTable;
struct Manager {
    VTable *vtable;
    void *initialized;
};
extern Manager gui_manager[];
extern Manager *gui_manager_init(void);
extern Manager *gui_manager_get_heap(Manager *, s32);
extern void *placement_new(s32, void *);
/* Allocates from the manager's second pool and clears a table of 48 event list pointers; returns
   null on failure. */
s32 *gui_action_table_alloc(void)
{
    Manager *manager = gui_manager;
    s32 *p;
    if (!manager->initialized)
        manager = gui_manager_init();
    manager = gui_manager_get_heap(manager, 2);
    p = manager->vtable->allocate(manager, 192);
    if (p) {
        s32 i;
        s32 *q;
        p = placement_new(192, p);
        q = p + 47;
        for (i = 47; i >= 0; i--)
            *q-- = 0;
        return p;
    }
    return 0;
}
