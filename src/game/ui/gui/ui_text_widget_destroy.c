#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Allocator Allocator;
typedef struct {
    void *unused[3];
    void (*release)(Allocator *, void *);
} AllocatorVtable;
struct Allocator {
    AllocatorVtable *vtable;
};
typedef struct {
    void *vtable;
    void *context;
} Manager;
typedef struct {
    char pad[8];
    void *vtable;
    char padC[0x34];
    void *block;
} Object;
extern Manager gui_manager[];
extern char ui_text_widget_vtable[], ui_widget_vtable[];
extern Manager *gui_manager_init(void);
extern Allocator *gui_manager_get_heap(Manager *, s32);
extern void func_0015DB88(void *);
static inline Manager *manager(void)
{
    Manager *p = gui_manager;
    if (p->context)
        return p;
    return gui_manager_init();
}
/* Text widget destructor: frees the settings block, restores the base vtable and frees the
   widget when bit 0 of flags is set. */
void ui_text_widget_destroy(Object *widget, u32 flags)
{
    Allocator *allocator;
    widget->vtable = ui_text_widget_vtable;
    allocator = gui_manager_get_heap(manager(), 1);
    if (allocator) {
        allocator->vtable->release(allocator, widget->block);
        widget->block = 0;
    }
    widget->vtable = ui_widget_vtable;
    if (flags & 1)
        func_0015DB88(widget);
}
