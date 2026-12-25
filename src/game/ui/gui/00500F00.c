#include "common.h"
#include "names/game.h"
typedef struct {
    s32 a, b, c;
} GuiEvent;
typedef struct {
    s32 pad;
    char *table;
} Manager;
extern char *D_0021DDCC;
extern void gui_event_init(GuiEvent *, s32, s32, s32, s32);
extern void *gui_page_event_queue(void *);
extern s32 gui_event_queue_push(void *, const GuiEvent *);
extern void gui_page_update(void *);
/* Updates the current page. A nonzero word at +0x1C4 of D_0021DDCC (probably button presses) is
   first posted to the page as a broadcast event. */
void func_00500F00(Manager *manager)
{
    char *state = manager->table;
    void *p = *(void **)(state + (*(s32 *)(state + 0x14) << 2));
    if (p) {
        s32 buttons = *(s32 *)(D_0021DDCC + 0x1C4);
        if (buttons) {
            GuiEvent event;
            gui_event_init(&event, 0, 1, 0x10000, buttons);
            gui_event_queue_push(gui_page_event_queue(p), &event);
        }
        gui_page_update(p);
    }
}
