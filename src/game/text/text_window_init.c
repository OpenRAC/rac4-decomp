#include "common.h"
#include "names/game.h"

extern void font_set_window(void *, int, int, int, int, int, int, int, int);
/* Forward the nine arguments. */
void text_window_init(void *window, int top, int bottom, int left, int right, int x, int y, int line_height, int flags)
{
    font_set_window(window, top, bottom, left, right, x, y, line_height, flags);
}
