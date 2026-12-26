#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_page_event_queue(s32 *arg0);
extern s32 gui_page_element_sweep(s32 arg0);
extern void gui_manager_update(void *manager);
extern void *gui_manager_init(void);
extern s32 gui_sweep_step(void *s, s32 n);
extern void gui_event_init(void *state, u32 value, u32 low, u32 high, u32 extra);
extern s32 gui_event_queue_push(void *p, void *entry);
extern s32 gui_context_select(s32 a);

typedef struct {
    s32 *pages[5];
    s32 current_page;
} GuiPageStack;

typedef struct {
    s32 f0;
    GuiPageStack *page_stack;
} GuiManager;

extern GuiManager gui_manager_short[];

u8 D_0021F54D = 0;
u8 gui_update_event_pending = 0;
u32 D_0021F550 = 0;

static inline GuiManager *get_mgr(void) {
    GuiManager *x = gui_manager_short;
    if (x->page_stack != NULL) {
        return x;
    }
    return (GuiManager *)gui_manager_init();
}

/* Submits a pending event when `gui_update_event_pending` is set, then updates manager state unless D_0021F54D is set. */
void gui_update(s32 context) {
    s32 local[4];
    GuiPageStack *p;

    if (D_0021F54D != 0) {
        return;
    }
    if (gui_update_event_pending != 0) {
        gui_update_event_pending = 0;
        gui_event_init(local, 0, 1, D_0021F550, 0);
        p = get_mgr()->page_stack;
        gui_event_queue_push((void *)gui_page_event_queue(p != NULL ? p->pages[p->current_page] : NULL), local);
    }
    gui_context_select(context);
    gui_manager_update(get_mgr());
    gui_sweep_step((void *)gui_page_element_sweep(0), 0x14);
}
