#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern char gui_manager_buffer[];
typedef struct GuiManager {
    int f0;
    char *state;
} GuiManager;
extern GuiManager gui_manager[];
extern void fill_words(void *, int, int);
/* Initialize the shared buffer and return its descriptor. */
void *gui_manager_init(void)
{
    GuiManager *p = gui_manager;
    p->state = gui_manager_buffer;
    fill_words(gui_manager_buffer + 0x18, 0, 0x14);
    fill_words(p->state, 0, 0x14);
    fill_words(p->state + 0x2C, 0, 0x30);
    fill_words(p->state + 0x5C, 0, 0x10);
    fill_words(p->state + 0x70, 0, 0x10);
    *(int *)(p->state + 0x6C) = 0;
    *(int *)(p->state + 0x80) = 0;
    *(int *)(p->state + 0x14) = 0;
    *(unsigned char *)(p->state + 0x84) = 0x3C;
    return p;
}
