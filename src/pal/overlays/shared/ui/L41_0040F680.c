/* cflags: -O2 -G8 -Wuninitialized */
#include "names/pal/game.h"
void func_L41_0040F008(int, int);
void gui_context_select(int);
int func_00506BB8(void);

void func_L41_0040F680(int a)
{
    int i;
    int saved;

    i = 0;
    saved = func_00506BB8();
    gui_context_select(a);
    do {
        func_L41_0040F008(a, i);
        i++;
    } while (i < 4);
    gui_context_select(saved);
}
