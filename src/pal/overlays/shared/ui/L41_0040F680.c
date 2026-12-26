/* cflags: -O2 -G8 -Wuninitialized */
#include "names/pal/game.h"
#include "names/pal/levels.h"
void command_menu_entry_is_empty(int, int);
void gui_context_select(int);
int gui_context_current_pal(void);

void func_L41_0040F680(int a)
{
    int i;
    int saved;

    i = 0;
    saved = gui_context_current_pal();
    gui_context_select(a);
    do {
        command_menu_entry_is_empty(a, i);
        i++;
    } while (i < 4);
    gui_context_select(saved);
}
