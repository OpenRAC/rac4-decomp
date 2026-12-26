#include "pal/menu_scroll.h"
#include "names/pal/game.h"

void ui_text_widget_advance_scroll(ScrollOwner *owner, f32 *position, f32 start, f32 threshold)
{
    menu_scroll(owner, position, start, threshold);
}
